# discord.cpp-self v0.2.3

This patch adds optional browser TLS/HTTP profiles, carries them into native media
transports, and lets a running voice session switch live inputs without
reconnecting. Package version: **0.2.3**.

## Changes

- Add `ClientOptions::browser_profile` and `ClientOptions::ca_bundle`, plus
  `discord::supports_browser_impersonation()`. Profiles are applied to every REST
  request, including after an easy-handle or HTTP session reset, and to each
  Gateway connect/reconnect. Peer and hostname verification stay enabled, and a
  rejected build or unknown target fails before any network access.
- Build profiles only with `DISCORD_SELF_CURL_IMPERSONATE=ON` and a libcurl that
  exports `curl_easy_impersonate`; CMake verifies the symbol with a compile/link
  check. Stock libcurl builds keep ordinary defaults. No profile is enabled by
  default.
- Compile against the impersonation provider's headers even when another
  dependency exposes a shared include directory, and decode compressed REST
  responses under a profile.
- Add `MediaOptions::transport` so the independent media Gateway and every
  voice, camera/Go Live and watched-stream WebSocket inherit the same profile and
  CA bundle, while keeping HTTP/1.1 Upgrade and certificate verification.
- Add `MediaSession::set_inputs(video, audio, camera, go_live)`. Only the supplied
  inputs change; an empty `MediaInput` stops that input and `std::nullopt` keeps
  it unchanged. A replacement must deliver frames before it takes over, so a
  failed capture leaves the voice session and current inputs connected.
- Emit `sources_changed` after a replacement becomes active and `command_error`
  when preparation fails.

## Validation and limits

The offline unit, HTTP/Gateway loopback and HTTP/1.1 session suites pass on the
release commit. Builds without curl-impersonate keep the previous behavior; a
profile build requires a compatible provider library and is not bundled with the
release. Tests use localhost servers and fake credentials: no live account,
browser-fingerprint or device-capture session is claimed for this patch.

Profiles reproduce the selected transport library's TLS/HTTP behavior; they are
not a promise of complete browser equivalence, cookie import, identity forgery,
CAPTCHA bypass or rate-limit override. Because `ClientOptions`, `MediaOptions`
and `MediaSession` gained members, rebuild consumers against matching headers and
libraries. Runtime remains C++ with optional native FFmpeg; no Node/Python/Rust
runtime dependency is added. Personal interfaces, credentials, account journals
and recordings are excluded.

## Downloads

- [Source ZIP](https://github.com/Cavanshirpro/discord.cpp-self/releases/download/v0.2.3/discord.cpp-self-v0.2.3.zip)
- [Source TAR.GZ](https://github.com/Cavanshirpro/discord.cpp-self/releases/download/v0.2.3/discord.cpp-self-v0.2.3.tar.gz)
- [vcpkg overlay](https://github.com/Cavanshirpro/discord.cpp-self/releases/download/v0.2.3/discord.cpp-self-v0.2.3-vcpkg-overlay.zip)
- [MSYS2 MINGW64 package](https://github.com/Cavanshirpro/discord.cpp-self/releases/download/v0.2.3/mingw-w64-x86_64-discord-cpp-self-0.2.3-1-any.pkg.tar.zst)
- [MSYS2 UCRT64 package](https://github.com/Cavanshirpro/discord.cpp-self/releases/download/v0.2.3/mingw-w64-ucrt-x86_64-discord-cpp-self-0.2.3-1-any.pkg.tar.zst)
- [MSYS2 recipe](https://github.com/Cavanshirpro/discord.cpp-self/releases/download/v0.2.3/discord.cpp-self-v0.2.3-msys2-recipe.zip)
- [Release notes](https://github.com/Cavanshirpro/discord.cpp-self/releases/download/v0.2.3/release.md)
- [SHA256SUMS](https://github.com/Cavanshirpro/discord.cpp-self/releases/download/v0.2.3/SHA256SUMS)

Prebuilt MSYS2 packages contain the REST/Gateway core. Build optional native media
from source using the [media guide](https://github.com/Cavanshirpro/discord.cpp-self/blob/v0.2.3/docs/MEDIA_NATIVE.md).

Copyright (C) 2026 Cavanshirpro. **LGPL-3.0-or-later**.
