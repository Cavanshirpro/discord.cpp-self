# Changelog

## Unreleased

- Add `Message::pin()`, `Message::unpin()`, `Message::acknowledge()` and
  `Channel::pins()` for pin and read-state operations.
- Add `Client::set_presence()` for Gateway status updates (`online`, `idle`,
  `dnd`, `invisible`), queued until the session is established.
- Parse `Message::reference` (reply target) and `Message::flags` from
  `MESSAGE_CREATE` payloads instead of dropping them.
- Add polls: `Poll`/`PollAnswer`/`PollResult` parsing, `PollOptions`,
  `MessageOptions::poll`, `Channel`-free `Message::poll_voters()` and
  `Message::end_poll()`; create/voter/end endpoints covered by fixtures.
  Poll voting is not exposed (Discord blocks app-side voting).
- `HttpError` now retains the parsed response body as `details`, preserving
  unknown Discord fields without leaking secrets into exception text.
- Add guild message search: `Client::search_messages(guild_id, content, channel_id,
  limit=25, offset=0)` returning `MessageSearchResult` (total + flattened matches);
  offline fixture covers the happy path.
- Add `Message::forward(target_channel, content = {})` for forwarding a message;
  offline fixture covers the route and reference.
- Add `Channel::delete_messages(ids)` for 2..100 message bulk deletion.

## v0.2.3 (package 0.2.3) - 2026-11-30

- Change file and live capture inputs independently during a voice session,
  with optional camera and Go Live changes in the same command.
- Verify replacement capture readiness and keep the voice session connected
  when a selected capture stops.

- Decode compressed REST responses with browser profiles, including after session resets.

- Propagate MediaOptions transport profiles/trust bundles to the independent media Gateway and all voice/stream WebSockets.

- Add optional browser TLS/HTTP profiles for REST and Gateway using curl-impersonate.
- Expose build capability detection and a custom CA bundle path; reject unavailable profiles before connecting.
- Reapply profiles after HTTP session resets while preserving certificate and hostname verification.

## v0.2.2 (package 0.2.2) - 2026-11-01

- Add in-place camera/Go Live controls that preserve voice, receiving and recording.
- Reject stale outgoing stream transports after stop/start races and retain current source preferences.
- Add default message nonce/enforce_nonce support for resolving duplicate sends.
- Avoid retrying verification/account restrictions as ordinary HTTP 429 responses; preserve rate-limit error codes.
- Stop REST requests after a rejected credential until a different token is supplied.
- Reuse HTTP connections and in-memory cookies per credential, with request-option and account isolation.
- Release temporary DAVE resources when voice construction fails and fix native test linking in shared builds.
- Add offline stream-lifecycle, message/restriction, and HTTP-session regression checks.
- Give synthetic Gateway heartbeat tests CI scheduling headroom while explicitly checking heartbeat progress during REST waits.

These reliability changes do not claim to prevent account enforcement or clear
an account-security restriction. Consumers must rebuild with matching headers
and libraries.

## v0.2.1 (package 0.2.1) - 2026-10-29

- Apply deaf state to remote stream audio and local playback, clearing queued PCM/waveOut buffers.
- Add independent local playback and outgoing mute controls and snapshot states.
- Send file audio to voice only by default; make Go Live audio a separate explicit destination.
- Cover default output routing, mute and deafened stream rejection in offline media tests.

## v0.2.0 (package 0.2.0) - 2026-10-28

- Add an optional C++ RTP/DAVE media backend using official libdave, OpenSSL, Opus and native FFmpeg; remove Node/Python/Rust runtime experiments.
- Cache H264/Opus file encodes for independent low-cost loops; send camera/audio/Go Live, receive H264/H265/Opus, and support explicit native device capture.
- Keep personal C++ TUI controls, account configuration and recordings external to the library distribution.
- Expose participant/viewer snapshots, optional encoded frame callbacks, RTP/RTX repair, RTCP feedback and sender pacing statistics.
- Add private recording manifests, bounded native capture queues, process-tree cleanup and offline codec/transport/recording tests.
- Preserve received conversation audio when video subscriptions use `any: 0` by explicitly requesting Opus streams; cover audio-only and disabled-audio subscriptions.

- Define user-client API scope and a researched roadmap covering settings, commerce, quests and developer-presented verification.

## v0.1.1 (package 0.1.1) — 2026-10-20

- Add English explanations to all example programs.
- Add a continuous, channel-scoped auto-responder with editable trigger/reply rules.
- Add owner controls, Ctrl+C shutdown, cooldowns and bounded replay suppression.
- Cover the responder policy with fake HTTP/Gateway fixtures.
- Add an examples guide and direct GitHub Release download links.
- Publish release.md as both repository documentation and a checksummed release asset.
- Document public APIs for editor hover, add VS Code/clangd setup and verify real LSP hovers.
- Add source-building MSYS2 recipes and native MINGW64/UCRT64 package publication.

## v0.1 (package 0.1.0) — 2026-10-20

Initial early release under LGPL-3.0-or-later.

- C++20 client with synchronous REST and a separate Gateway thread.
- User-account messaging, history, DMs, profiles, guilds, channels and memberships.
- Relationship listing/request APIs and typed verification failures.
- Gateway reconnect/resume, heartbeat ACK checks and zlib-stream transport.
- Shared-bucket/global rate limits, bounded queues/cache and cancellation.
- Own-message prefix commands, examples and offline HTTP/WebSocket fixtures.
- Installed CMake package, static/shared build support and source release tooling.
- Conan 2 recipe, commit-pinned vcpkg overlay and pkg-config metadata.
- Linux/Windows CI, package checks and automated GitHub/Conan publishing workflows.

Live two-account messaging, DM receipt, profiles and memberships were checked.
Friend-request completion was blocked by CAPTCHA; later account/token failures
are recorded without claiming a cause. Live edit/delete, voice, uploads, coroutine
REST and complete Python-library parity are not part of this release's validation.
