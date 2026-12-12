# discord.cpp-self · architecture

Inspected [212040dc46](https://github.com/Cavanshirpro/discord.cpp-self/commit/212040dc46be525676a75ed2bb595bface19f5d9) on main. Read [agent rules](AGENTS.md) before editing. Use the IDs in the [roadmap](ROADMAP.md#verification-plan) to select the relevant section.

## System boundary

A C++20 user-client library separates REST and Gateway state from media transport. Applications choose what to display and when to use devices. Eligibility follows the documented public user scope.

**Local references** — [docs/USER_API_SCOPE.md](docs/USER_API_SCOPE.md), [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), [ROADMAP.md](ROADMAP.md).

**Verification entry point** — Run unit and loopback tests using the validation guide. Keep live account behavior outside offline claims.

Each section identifies the implementation or distribution surface and the behavior to preserve. The two checks are acceptance criteria. They do not certify the baseline.

## 1. Protocol models

[src/models.cpp](src/models.cpp) · [tests/unit.cpp](tests/unit.cpp)

Models translate incoming fields into reusable application state. Missing optional fields must remain distinguishable from values.

### 1.1 Baseline

Decode a recorded synthetic resource and compare identifiers and optional fields.

### 1.2 Boundary case

Remove optional fields and verify unknown data cannot overwrite an existing value.

## 2. Session consistency

[src/gateway.cpp](src/gateway.cpp) · [tests/loopback.py](tests/loopback.py)

Gateway delivery and HTTP responses can describe the same change at different times.

### 2.1 Baseline

Replay a synthetic update and compare resulting client state.

### 2.2 Boundary case

Replay the same update after reconnect and check no duplicate visible item appears.

## 3. Media ownership

[src/media.cpp](src/media.cpp) · [tests/native_media.cpp](tests/native_media.cpp)

Transport state belongs to the library while capture and presentation decisions belong to the host.

### 3.1 Baseline

Exercise a local synthetic media lifecycle and verify cleanup.

### 3.2 Boundary case

Cancel initialization and check no device action or lingering callback occurs.
