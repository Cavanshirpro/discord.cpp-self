// SPDX-License-Identifier: LGPL-3.0-or-later
// Copyright (C) 2026 Cavanshirpro
// Licensed under LGPL-3.0-or-later; see NOTICE, LICENSE and COPYING.
#include <discord/discord.hpp>
#include "../examples/auto_reply_handler.hpp"
#include <atomic>
#include <iostream>
#include <thread>

void check(bool condition, const char* text) { if (!condition) throw std::runtime_error(text); }
int main(int argc, char** argv) {
    try {
        check(argc == 4, "Expected API URL, Gateway URL and mode");
        const std::string mode = argv[3];
        discord::ClientOptions options;
        options.api_url = argv[1]; options.gateway_url = argv[2];
        options.request_timeout = std::chrono::seconds{3};
        const bool timeout_mode = mode == "missing_ack" || mode == "no_ready" || mode == "no_hello";
        options.max_reconnect_attempts = timeout_mode ? 0 : 2;
        if (mode == "no_ready" || mode == "no_hello") options.request_timeout = std::chrono::milliseconds{250};
        if (mode == "overflow") options.event_queue_size = 2;
        discord::Client client(options);
        if (mode == "http_session") {
            client.login("fixture-account-a");
            (void)client.request("POST", "/session/start", {{"fixture", true}});
            client.login("fixture-account-a");
            (void)client.request("GET", "/session/continue");
            client.login("fixture-account-b");
            (void)client.request("GET", "/session/new-account");
            discord::Client independent(options);
            independent.login("fixture-account-a");
            (void)independent.request("GET", "/session/independent");
            std::cout << "http_session passed\n";
            return 0;
        }
        if (mode == "auto_reply") {
            // Exercise the example's real policy through HTTP and Gateway fixtures.
            examples::AutoReplyHandler responder(client, 200);
            client.on_message([&](const discord::Message& message) { responder(message); });
            client.run("offline-token"); // The owner's !autoreply quit must stop this.
            check(!client.is_running(), "Auto-reply owner shutdown failed");
            check(client.latency().count() >= 0, "Auto-reply blocked Gateway heartbeats");
            std::cout << "auto_reply passed\n";
            return 0;
        }
        if (mode == "cancel") {
            client.login("offline-token");
            std::jthread closer([&] { std::this_thread::sleep_for(std::chrono::milliseconds{150}); client.close(); });
            const auto start = std::chrono::steady_clock::now();
            try { (void)client.request("GET", "/cancel"); throw std::runtime_error("Expected cancellation"); }
            catch (const discord::Cancelled&) {}
            check(std::chrono::steady_clock::now() - start < std::chrono::seconds{2}, "Cancellation was not prompt");
            std::cout << "cancel passed\n";
            return 0;
        }
        int ready = 0, messages = 0, edits = 0, deletes = 0, resumed = 0, commands = 0, errors = 0;
        discord::Commands router(client);
        router.add("echo", [&](const discord::Context& ctx) {
            check(ctx.args == std::vector<std::string>{"two words", "three"}, "Quoted arguments failed"); ++commands;
        });
        client.on_ready([&](const discord::Ready& value) {
            ++ready; check(value.user.id == discord::Snowflake{100}, "Incorrect account");
            if (mode == "overflow") std::this_thread::sleep_for(std::chrono::milliseconds{300});
            if (mode == "callback") throw std::runtime_error("callback failure");
            if (mode != "basic") return;
            check(client.fetch_me().name == "cavan", "REST failed");
            const auto sent = client.send(200, "hello");
            check(sent.id == discord::Snowflake{900}, "Send failed");
            check(sent.reply("reply").id == discord::Snowflake{900}, "Reply failed");
            check(sent.edit("edited").content == "edited", "Edit failed");
            sent.react("a:b"); sent.unreact("a:b");
            sent.pin(); sent.unpin(); sent.acknowledge(); sent.acknowledge(true);
            check(client.channel(200).pins().size() == 1, "Pin listing failed");
            check(client.channel(200).history(1).size() == 1, "History failed");
            const auto search = client.search_messages(400, "hello");
            check(search.total_results == 1 && search.messages.size() == 1, "Message search failed");
            check(client.search_members(400, "cav").size() == 1, "Member search failed");
            check(client.channel(200).fetch_message(900).id == discord::Snowflake{900}, "User message lookup failed");
            for (const auto missing : {901, 902}) {
                bool not_found = false;
                try { (void)client.channel(200).fetch_message(missing); }
                catch (const discord::HttpError& error) { not_found = error.status == 404 && error.code == 10008; }
                check(not_found, "A nearby or missing message must not be returned");
            }
            check(client.fetch_guilds().size() == 1, "User guild lookup failed");
            check(client.fetch_guild(400).approximate_member_count == 2, "Guild details failed");
            check(client.fetch_member(400, 100).user.id == discord::Snowflake{100}, "Member lookup failed");
            check(client.fetch_profile(100, 400).bio == "fixture", "Profile lookup failed");
            check(client.fetch_user(101).id == discord::Snowflake{101}, "Profile fallback for a denied bare user route failed");
            check(client.fetch_relationships().front().type == discord::RelationshipType::implicit, "Relationship lookup failed");
            client.send_friend_request(100);
            client.block_user(100);
            client.unblock_user(100);
            client.remove_relationship(100);
            check(client.fetch_channel(200).id == discord::Snowflake{200}, "Fetch channel failed");
            check(client.create_dm(100).id == discord::Snowflake{200}, "DM failed");
            client.channel(200).typing();
            client.set_presence({.status = "dnd"});
            const auto forwarded = sent.forward(201);
            check(forwarded.id == discord::Snowflake{901}, "Forward failed");
            check(forwarded.reference == std::optional<discord::Snowflake>{900}, "Forwarded message lost its reference");
            client.channel(200).delete_messages({discord::Snowflake{900}, discord::Snowflake{901}});
            check(true, "Bulk delete completed");
            const auto thread = sent.start_thread("discussion");
            check(thread.id == discord::Snowflake{300} && thread.name == "discussion", "Thread start failed");
            discord::MessageOptions poll_options;
            poll_options.poll = discord::PollOptions{.question = "Pick one", .answers = {"First", "Second"}};
            const auto poll_message = client.channel(200).send(poll_options);
            check(poll_message.poll && poll_message.poll->answers.size() == 2, "Poll send lost the poll payload");
            check(poll_message.poll_voters(1).size() == 1, "Poll voter listing failed");
            check(poll_message.poll_voters(3).empty(), "Unknown poll answer returned voters");
            check(poll_message.end_poll().content == "poll ended", "End poll failed");
            sent.remove();
        });
        client.on_message([&](const discord::Message& message) {
            ++messages; (void)router.process(message);
            if (message.id == discord::Snowflake{301}) {
                check(message.reference == std::optional<discord::Snowflake>{900} && message.flags == 2,
                      "Reply reference or flags were not parsed");
                throw std::runtime_error("handled callback error");
            }
            if (message.reference || message.flags)
                throw std::runtime_error("Unreferenced message gained a reference");
        });
        client.on_error([&](const std::exception& error) {
            if (std::string(error.what()) != "handled callback error") throw;
            ++errors;
        });
        client.on_message_edit([&](const discord::MessageUpdate& event) {
            ++edits;
            check(event.before && event.before->content == "!echo \"two words\" three", "Missing before message");
            check(event.after && event.after->content == "changed", "Partial update failed");
            check(event.after->author.id == discord::Snowflake{100}, "Partial update lost author");
        });
        client.on_message_delete([&](const discord::MessageDelete& event) {
            ++deletes; check(event.cached.has_value(), "Delete lost cached message");
        });
        client.on_resumed([&] { ++resumed; });
        client.on_raw_event([&](const discord::RawEvent& event) { if (event.name == "FINISH") client.close(); });
        client.on_raw_event([&](const discord::RawEvent& event) {
            if (event.name == "USER_UPDATE") {
                const auto user = client.user();
                check(user && user->name == "cavan" && user->display_name == "updated", "Partial user update lost fields");
            }
        });
        bool failed = false;
        try { client.run("offline-token"); }
        catch (const discord::GatewayError& error) { check(mode == "fatal" && error.code == 4004, "Unexpected Gateway error"); failed = true; }
        catch (const discord::TransportError&) { check(timeout_mode, "Unexpected transport error"); failed = true; }
        catch (const discord::Error& error) { check(mode == "overflow" && std::string(error.what()).find("queue") != std::string::npos, "Unexpected library error"); failed = true; }
        catch (const std::runtime_error& error) { check(mode == "callback" && std::string(error.what()) == "callback failure", "Unexpected callback error"); failed = true; }
        check(!client.is_running(), "run() did not reset state");
        if (mode == "rerun") {
            client.run("offline-token");
            check(ready == 2 && !client.is_running(), "Client could not run twice");
        }
        if (mode == "basic") {
            check(ready == 1 && resumed == 1, "Resume flow failed");
            check(messages == 2 && commands == 1 && edits == 1 && deletes == 2 && errors == 1, "Event dispatch failed");
            check(!client.cached_message(300) && !client.cached_message(301), "Deleted messages remained cached");
        } else if (mode == "invalid") check(ready == 2, "Invalid session did not identify again");
        else if (mode == "rerun") check(!failed, "Unexpected rerun error");
        else check(failed, "Expected terminal error");
        std::cout << mode << " passed\n";
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
