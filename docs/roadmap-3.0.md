# HoverNet 3.0 Roadmap

*Draft for review, 2 October 2026. Revised after HoverNet 2.0 shipped.*

HoverNet 3.0 replaces the 1990s-era technical constraints that 2.0 deliberately left
alone, with a deterministic, server-authoritative racing platform, while keeping what
players love: fast handling, compact tracks, weapons, and the visual identity. It also
turns the community track library and the tooling built in 2.0 into a proper creator
ecosystem.

3.0 starts only after 2.0 has run in production without incident and its release
criteria still hold. Durations below are relative to kickoff and are estimates, not
commitments: about 16 to 22 months for a small team. The 2.0 foundations (a single
cross-platform client, a hardened server, release engineering, and a lot of automated
checking) remove several stages of work the first draft of this roadmap assumed.

## Progress

*Updated 17 October 2026 (rules version 6). The work below was done on the 2.0 line ahead of the 3.0 kickoff; "done" means built, tested in CI-style
runs on Linux (plain and under ASan/UBSan), Windows x64 and Win32 where applicable, and WebAssembly where applicable.*

| Stage | State |
| --- | --- |
| 0: Experiments and decisions | Determinism experiment done on Linux, Windows x64 and Win32, WebAssembly (identical on 7 tracks, 18 physics scenarios, snapshots and 1,012 community tracks); golden physics suite; netcode prototype; **ADR 0001 proposed (evolve the existing simulation)**; Win32 inventory with three decisions open; replay, simulation-state and protocol specs written. Open: confirm the ADR and the latency targets, the three Win32 decisions, the versioned track container (Stage 4). |
| 1: Shared deterministic simulation core | Simulation and presentation separated (`HoverNetSim` links no video, audio or resources, enforced by a link and an include check); one state hash and versioned snapshots from one field list; fixed-step entry proven frame-rate independent (client opt-in); divergence reports, property tests, fuzzing, a 100,000-tick replay; golden files and snapshot digests identical on every platform. Open: make fixed-step the client default (needs render interpolation), numeric rules for the `double` speeds, the legacy plug-in goes with the legacy client. |
| 2: Authoritative networking and dedicated server | Authoritative race, protocol 3.0 framing and messages, race host and lobby (many races), dedicated TCP server and scripted players, predicting client, the game client playing on the server (reconnect, resync), delayed spectating, eight players on every bundled track, tampering, bandwidth and abuse tests, a network-condition harness (delay, jitter, bandwidth, freezes, disconnects), a load and soak harness, health and metrics endpoint, crash reports, operator guide. The desktop client has a "HoverNet Servers" screen (connect, browse, host, join by number and code, watch, time trial). The browser client also plays on these servers over a WebSocket (checked on a local server in headless Chrome). Community tracks are hosted online (`--community-dir`) and downloaded by every client. Open: desktop client sign-in, browser checks beyond that (wss through the web server, several players, phones), the multi-day real-time soak (a one-hour run, 69 eight-player races, found no failure and no memory growth), regional pools, the 2.0 fallback. |
| 4: Content pipeline | Track package v1 (versioned wrapper with author, licence and hashes), importer and packager, all 1,012 community tracks import and verify, free-play races. Ed25519 signing tool built and cross-checked ([signing.md](signing.md)), not yet used: no project key exists. Open: native level format, visual editor, a signed catalogue the client verifies. |
| 5: Replays, spectating | Replay format v1, official replays from the server, playback with the real renderer and seeking, delayed spectating. Track leaderboards from verified replays (`HoverNetReplay leaderboard`, tested with real finishers found by `HoverNetDriver`). Lap and finish events (`HoverNetReplay events`) and solo time-trial races on the server exist. Races you took part in are saved on your device and replayed from a Watch a Replay screen (desktop and browser). Also shipped since: a Leaderboards screen (per craft, Records broken, Recent winners, Monthly league; see [leaderboards.md](leaderboards.md)), replays and records showing display names, and a local best-run ghost with a gap readout on the HUD ([ghosts.md](ghosts.md)). Open: a free camera, spectator menus, a time-trial menu, ghosts from other players' runs. |
| 6a: Online services basics | Chat, block, report with context, authenticated moderator console, mutes, kicks, bans, tamper-evident audit log, retention and privacy policy. Private races with a code exist (join by number and code); optional Outiva sign-in exists for the web client (server-side OpenID Connect, [outiva-console-integration.md](outiva-console-integration.md)), and the server can post lobby joins, race starts and results to a Discord webhook ([operators.md](operators.md)). Open: sign-in in the desktop client, parties, regions. |
| 3: Modern client and presentation | Started with the foundations for changing the renderer safely: render golden frames ([render-golden.md](render-golden.md): 28 frames of the real race view, identical on native and WebAssembly, in ctest and the web CI job), frame-time measurements (a 1920x1080 frame in about 6 ms), and a player-facing **Race view** setting (classic 4:3, widescreen 16:9, or match the window). The golden frames also run on Windows x64 with the same 28 hashes (after two real fixes found by that run, see render-golden.md). The GitHub Actions Windows job now runs it too (added, not yet seen green). **Graphics improvements, first part (8 November 2026): an optional Modern look** (Settings > Graphics: Modern, Modern high quality, Modern light): soft craft shadows, richer colour and a vignette, de-banded colour ramps, a trail, engine glow, impact sparks and exhaust, dust, light from the craft and depth haze, and at high quality edge smoothing and bloom; presentation only, with no Classic look any more (removed at the owner's request; the golden frames remain as the rasteriser's regression test), "Reduced motion" turns off the moving effects (see [Graphics improvements](#graphics-improvements) below and [render-golden.md](render-golden.md#the-modern-look)). Open: a capture of the original 2.0 build to compare with, live resolution changes without a restart, a free camera, the new GPU renderer itself, and the items listed under Graphics improvements. |
| 6b, 7, 8 | Not started, apart from the pieces named above (operator guide, observability). |

Where to look: [determinism.md](determinism.md), [netcode-prototype.md](netcode-prototype.md), [authoritative-race.md](authoritative-race.md),
[replays.md](replays.md), [win32-client-inventory.md](win32-client-inventory.md), [adr/0001-simulation-core.md](adr/0001-simulation-core.md),
[specs/](specs/).

## Where 2.0 leaves us

### What 2.0 delivered, and 3.0 builds on

| Area | State at the end of 2.0 |
| --- | --- |
| Client | One shared SDL2/ImGui client for Windows x64 and Linux: menus, settings, remapping, controllers, display and audio options, accessibility options, onboarding. The legacy Win32/MFC client still ships as a compatibility fallback. |
| Network | Versioned protocol 2.0 with explicit field encoding (no native struct layouts), negotiation, rate limits, input validation, fuzzing, lifecycle tests, and cross-platform races verified Windows to Linux in both directions. The server is a relay; clients run physics locally. |
| Content | Seven validated bundled tracks, about 1,000 community tracks played unmodified, a command-line compiler and validator, a manifest with sizes and SHA-256 hashes, and a verified on-demand downloader. |
| Web client | The shared client also runs in browsers (WebAssembly) at hovernet.outiva.com: desktop, phone and tablet touch play, and a Meta Quest stereo "big screen" VR mode; online play goes through a WebSocket gateway to the same RaceServer. See [web-client-roadmap.md](web-client-roadmap.md). Screen-by-screen parity is still being accepted. |
| Quality gates | Sanitizer builds (ASan, UBSan), a headless screenshot-test pattern for UI, Windows acceptance in CI, a compile-time guard that stops platform-dependent types in file formats, an x64 audit, and a runtime-dependency check. |
| Release engineering | Reproducible packages, `SHA256SUMS`, pre-release handling, changelog, third-party notices, and written upgrade and rollback procedures. |

### What 2.0 deliberately left, and 3.0 must address

- **Simulation is client-side and relayed.** Nothing is authoritative; the server
  cannot verify a result. The server-side simulation scaffolding in the repository is
  unfinished and unused.
- **Determinism is unproven.** The physics is fixed-point integer maths, which helps,
  but 2.0's sanitizer work found real signed-overflow and undefined behaviour that only
  worked by accident (the software rasterizer's last overflow exemption was removed
  in 2.0.x; its wraparound is now explicit). Whether two platforms stay bit-identical over a long race has never
  been measured.
- **Rendering and gameplay are entangled,** and the renderer is a 1990s software
  rasterizer with 4096-scaled coordinates.
- **File formats are unversioned.** Tracks and resources are serialized archives with no
  version number, plus a plug-in model (`ObjFac1`) built on dynamically loaded C++ classes.
- **No replays, spectating, accounts or ratings,** and HoverCad is a legacy tool.
- **Open operational items from 2.0:** the 24-hour server soak (started 2 October 2026,
  still running), the production-server migration rehearsal, Windows reproducibility and
  dependency checks, and a line-by-line review of the MSVC narrowing warnings.
- **The Win32 client is retained,** which means two clients exist until a retirement
  decision is made with evidence.

## Product goals

HoverNet 3.0 should deliver:

- deterministic, server-authoritative online racing, on desktop and in the browser alike;
- a modern renderer and UI on the shared client, with no legacy client at runtime, and the web client at full parity with it (same build, same simulation, same protocol);
- real head-tracked VR on the web client, once the renderer can support it;
- first-class replays, spectating, and time trials;
- a supported visual track editor and a versioned content pipeline, with every classic
  track converted or explained;
- safe, minimal social features at launch (names, private lobbies, mute and report),
  with ratings and tournaments following once the foundations are proven;
- sustainable automated testing, observability, and live operations;
- a first-class browser/WebAssembly client that races on the same servers as native clients and maintains continuous feature and user-experience parity with the shared SDL2 client.

It should not become a generic game engine. Every investment must serve racing, content
creation, multiplayer integrity, or maintainability.

## Principles carried over from 2.0

These are what made 2.0 work; keep them.

1. **Measure before claiming.** Every "it works" has a test or a captured result. Exit
   gates below are numbers and commands, not intentions.
2. **Sanitizers and fuzzing are part of the definition of done,** and exemptions (like
   the rasterizer's, now gone) are tracked and removed, not forgotten.
3. **Verify UI changes visually.** Headless screenshot tests catch what reasoning misses.
4. **Real machines in the loop.** Cross-platform behaviour is tested on real Windows and
   Linux, and that rehearsal is automated wherever possible.
5. **Release hygiene is not optional:** reproducible builds, checksums, a changelog, and
   rehearsed rollback for every release.
6. **Honest scope.** Unproven foundations are never hidden behind features.
7. **Browser parity is mandatory.** The web client is another target of the shared client,
   not a reduced edition. Every player-facing feature added to the SDL2 client must ship
   in the browser in the same release unless an explicit, documented browser-platform
   limitation makes it impossible. Conversely, browser-only gameplay features are avoided.
   A release with unexplained SDL2/web feature drift fails its release gate.
8. **SDL2 is the UI reference.** The web UI must look and behave as close to the shared
   SDL2/ImGui client as practical: same information architecture, screens, controls,
   terminology, ordering, HUD, menus, dialogs, states and interaction flows. Browser-native
   differences are limited to things the platform requires, such as permission prompts,
   fullscreen behaviour, downloads, storage and connection errors.

## Stage 0: Prove the foundations

**Months 0 to 3**

Run the experiments that decide the architecture before building on it.

- **Cross-platform determinism experiment (first task).** *Status: started, see [determinism.md](determinism.md): Linux, Debug/Release and WebAssembly now replay identically on all seven bundled tracks after one real divergence was fixed; weapons and two-craft runs are done, and the whole 1,012-track community library runs UBSan-clean with identical results in plain and sanitizer builds (two more bugs fixed); Windows x64 and Win32 (MSVC) now match the golden hashes too, run by hand on the runner and not yet in CI.* Record the inputs of full races
  (all seven bundled tracks plus a sample of community tracks), hash the whole game state
  every frame, and replay the same inputs on Linux, Windows x64, and Win32. Report the
  first frame where any hash differs. Audit the likely causes: platform maths-library
  results in table construction, floating-point use in the simulation, uninitialised
  state, and signed overflow.
- **Keep the simulation free of undefined behaviour under UBSan** across the whole corpus
  of 1,009 community tracks (the rasterizer's exemption is already removed).
- **Golden physics suite.** *Status: first version done, see [determinism.md](determinism.md): nine isolated scenarios on two tracks with expected hashes, in ctest and web CI; pickups, collisions between craft and Windows reference runs still to add.* Capture reference behaviour from 2.0: acceleration, steering,
  jumps, collisions, weapons, pickups, and full races, as inputs plus expected hashes.
- **Netcode prototype.** *Status: first version done, see [netcode-prototype.md](netcode-prototype.md): prediction and rollback converge bit-exactly at both latency targets; weapon lag compensation and eight players still to do.* Under artificial latency, loss, jitter and reordering:
  prediction, reconciliation, interpolation, and lag compensation for weapons.
- **Architecture decision (an ADR).** *Status: proposed, see [adr/0001-simulation-core.md](adr/0001-simulation-core.md): evolve the existing simulation behind a clean boundary; confirm at the Stage 0 review.* Based on the data above: evolve the existing C++
  code behind a clean simulation boundary, or build a new simulation core. Decide how the
  renderer is handled separately.
- **Win32 inventory.** *Status: done, see [win32-client-inventory.md](win32-client-inventory.md); open decisions are split screen, a settings importer and private rooms.* List every feature only the Win32 client has, and assign each to
  migrate, replace, or retire, so its retirement is a dated decision.
- **Format and protocol specifications** for the simulation state, replay, track, and
  network protocol 3.0 (versioned, explicit, portable). *Status: [replay format v1](specs/replay-format.md) is implemented and tested (a Linux recording verifies on Windows); [simulation state](specs/simulation-state.md) and [protocol 3.0](specs/protocol-3.0-draft.md) are drafts; the versioned track container is still to write (Stage 4 owns the new format; today's is [track-format.md](track-format.md)).*
- **Web determinism and parity baseline.** WebAssembly is already in the determinism comparison; keep it in every gate below, and use the web parity matrix ([web-parity-matrix.md](web-parity-matrix.md)) as the Stage 3 starting point.
- **Browser transport proof.** Prove browser -> secure WebSocket -> RaceServer using the
  existing protocol framing. The proof must negotiate protocol 2, enter the lobby, list,
  host and join races, while native clients continue using the same server.
- **WebAssembly compile and determinism proof.** Build the portable C++ simulation with
  Emscripten, inventory browser-incompatible dependencies, and add WASM to recorded-input
  state-hash comparisons. Do not reimplement physics or race rules in JavaScript.
- **UI parity baseline.** Capture the SDL2 client screen inventory and reference screenshots
  for every player-facing state. Create a parity matrix covering navigation, lobby, race
  setup, loading, HUD, pause/settings, results, chat, errors, controls, accessibility and
  content flows. This matrix becomes a maintained test/release artifact.
- **Agree the targets** that later gates use. Proposal to confirm: playable at 120 ms round
  trip with 2% loss, and stable at 250 ms with 5%; eight players per race.

**Exit gate:** a two-player prototype produces identical state hashes across all supported
platforms for the recorded races, or the divergences are fully explained with a fix plan;
the architecture decision is written down; the simulation is clean under UBSan; browser protocol/WASM feasibility is demonstrated; and the SDL2/web parity baseline exists.

## Stage 1: Shared deterministic simulation core

**Months 3 to 7**

- Separate gameplay state from rendering, audio, UI, input, and networking. The 2.0 library
  split (model, main character, video, resources) is the starting seam.
- Fixed-step simulation with explicit numeric and randomness rules, and no platform maths
  in the simulation path (integer or fixed-point tables generated once and committed).
- Port movement, collisions, checkpoints, laps, weapons, pickups, and race rules into the
  shared core, with versioned state snapshots and deterministic input streams.
- Golden tests against 2.0 behaviour; every difference is fixed or recorded as a design
  decision.
- Divergence reports, property tests, fuzz tests, and long-replay tests in CI on every
  supported platform. *Status (16 October 2026): done for Linux and Windows x64, see [determinism.md](determinism.md): `HoverNetReplay trace|dump` divergence reports; snapshot, frame-rate and golden property tests; replay and snapshot decoder fuzzing (which found and fixed a crash); a 100,000-tick replay; all in ctest and the Windows CI job. The WebAssembly job still runs only the determinism and physics suites.*
- The same core runs in the SDL2 client, browser/WASM client, dedicated server, replay
  viewer, and headless test runner.
- Shared presentation/view-model code supplies UI state and commands to both SDL2 and web
  targets wherever practical, preventing business rules and screen behaviour from drifting.
  Platform adapters handle only genuinely platform-specific input, networking, storage,
  audio, rendering and lifecycle behaviour.

**Exit gate:** representative races, including every bundled track and a fixed sample of
community tracks, replay bit-identically on all supported platforms in CI (WebAssembly included), and remaining
differences from 2.0 are documented design decisions.

## Stage 2: Authoritative networking and dedicated server

**Months 6 to 11**

- The browser client speaks the same protocol 3.0 through the WebSocket gateway (secure session establishment must work over `wss://`), with the gateway in the load, soak, and abuse tests.
- A versioned protocol 3.0 independent of native memory layouts, building on 2.0's explicit
  encoding, with authenticated encryption and secure session establishment.
- The server is authoritative for starts, movement, collisions, weapons, pickups, laps,
  finishes, and results. *Status (16 October 2026), see [authoritative-race.md](authoritative-race.md): the authoritative race, protocol 3.0 framing and messages, a transport-free race host (negotiation, slots, rate limits, snapshot service, results, reconnect with resume tokens, metrics), a dedicated TCP server and scripted players, and a predicting client are built and tested at eight players on all seven bundled tracks on Linux and Windows x64 (also under ASan/UBSan), including a tampering test, a bandwidth budget and the prediction error at the Stage 0 latency targets. The lobby, encryption, a WebSocket transport (server side, tested with a scripted client) and private races have since been built. Not built: accounts, the browser client for protocol 3.0, regional pools, and the multi-day soak.* Prediction, reconciliation, interpolation, reconnect, and
  spectator snapshots on the client.
- Bandwidth budgets, packet prioritisation, compression, rate limiting, and abuse
  protection (extending 2.0's limits and fuzzing).
- Regional server pools and private dedicated servers; **server observability** (health,
  metrics, tracing, crash reports) and rolling deployment. *Status: health and metrics endpoint, crash reports, a load and soak harness, a graceful drain for rolling restarts (Linux, `HoverNetDrain`) and a JSON event log exist; distributed tracing and regional pools do not.*
- A network-condition test harness (latency, loss, duplication, reordering, disconnects)
  in CI, plus **automated soak and load tests** replacing 2.0's manual 24-hour run.
- Protocol compatibility policy and a negotiated fallback path (*policy written in [protocol-compatibility.md](specs/protocol-compatibility.md); the client fallback is not built*): 3.0 clients can still talk
  to a 2.0 relay for a defined period, and the reverse is refused with a clear message.
- **WebSocket transport** is a first-class RaceServer transport. Secure WebSocket frames
  terminate in a thin adapter feeding the same validated protocol/session layer as native
  clients. There is no browser-specific race protocol.
- Mixed SDL2/browser tests cover lobby, host/join, race start, gameplay, reconnect,
  malformed traffic, slow clients, protocol mismatch and race completion.

- **Server updates players do not notice (zero-downtime restarts).** Today an update drains: races under way finish, nothing new can start, and the
  server then restarts (players in the lobby are dropped and reconnect). The aim is an update that keeps the lobby and the races: the old process
  saves each race's state (the simulation snapshot and input history the replay and resync code already produce), the lobby's races and resume tokens,
  and the new process restores them and carries on from the same tick, with clients reconnecting through their resume tokens (and the WebSocket gateway
  holding browser connections open across the swap). *Status: not built; discussed 2026-10-18.* Needs: a versioned server-state file, restoring a race
  from a snapshot, the gateway reconnecting upstream by itself, and a test that restarts a server under a running eight-player race and requires every
  client's state hash to stay exact.

**Exit gate:** eight-player races stay stable and fair at the Stage 0 latency and loss
targets over a multi-day soak, no client can alter a result, and a game-state tampering
suite fails to change any official outcome. Mixed SDL2/browser races must pass the same gate.

## Stage 3: Modern client and presentation

**Months 7 to 13**

2.0 already converged on one shared client; this stage modernises it and removes the legacy
one.

- A maintainable renderer for widescreen and high-DPI, with modern lighting, particles and quality tiers (a "classic" preset that
  matched 2.0 output was dropped on 8 November 2026 at the owner's request: it constrained what the renderer could do). Replace the software rasterizer behind the
  simulation boundary, so rendering can change without touching gameplay.
- A unified UI toolkit for menus, HUD, lobby, replays, and editor, using the visual test
  pattern from 2.0, and full controller navigation and glyphs.
- Accessibility carried forward and extended: colour-safe indicators, reduced flashing,
  camera controls, configurable assists, scalable text.
- Performance budgets with automated frame-time and frame-capture regression tests.
- **Web client on the new renderer.** The browser build moves to the same renderer and UI as native, keeps phone/tablet touch layouts, and meets its own frame-time budget on reference phones and a Quest. The Quest VR mode, today a stereo virtual screen, becomes head-tracked VR with a look-around view (head-pose camera first, then a wide or cubemap render) once the new renderer can afford it.
- **Win32 client retirement,** per the Stage 0 inventory: migrate or retire each exclusive
  feature, run a deprecation period with a visible notice, and remove it from 3.0
  packages. The final 2.x release stays downloadable as the legacy build.

### Graphics improvements

*Added 8 November 2026, after a review of the renderer. The renderer draws an 8-bit palette picture (a 1080p frame costs about 6 ms of one
CPU thread), and every change to it shows up as a changed hash in the render golden frames, so the improvements are layered from the cheapest and
safest outwards. All of them are presentation only: none touches the simulation or bumps the rules version, and none changes the rasteriser's own output (the committed golden frames).*

| # | Improvement | State |
| --- | --- | --- |
| 1 | **Post-processing of the finished picture**: de-banding with dither, edge smoothing, bloom, tone curve and a vignette, behind a quality setting. | **Done** (`NetTarget/VideoServices/ModernGraphics.*`). De-banding (SSE2, with a portable fallback that gives the same bytes), tone curve and colour (applied to the palette), vignette: in Modern. Edge smoothing and bloom: Modern high quality only, because they cost milliseconds on one thread. Open: SIMD for the smoothing and bloom passes (so they can leave the "high quality" tier), a choice of integer scaling or sharper filtering when the window is not a multiple of the picture. |
| 2 | **Effects on the existing scene**: soft craft shadows, engine glow, a trail, impact sparks, exhaust, dust, and (added 8 November, second part) **lighting from the depth buffer**: coloured light pools from the craft and a headlight on the floor and walls, engine light on other craft and the ghost, an orange flash on impact, and depth haze. | **Done**: shadows under the viewing craft (looked at on screen) and, by the same code, under other craft and the ghost (not looked at separately). Shadows are drawn in the scene (before the craft, with the depth buffer, so a wall in front is not darkened); the others are drawn over the finished picture, so a trail or glow can overlap something nearer than the craft. Removed again at the owner's request: the speed blur. Open: weapon and explosion effects (they need the simulation's events passed to the presentation), shadows for missiles and mines, per-craft trails and glow for opponents. |
| 3 | **Better colour and lighting through the 8-bit path**: dither or interpolate the palette's colour ramps; a 32-bit path with coloured light; upscaled or redrawn textures. | **Mostly done**: de-banding and dither, the graded palette, and true-colour lighting and haze worked out per pixel from the renderer's depth buffer (so light is not limited to palette colours). Also done (third part, 8 November): lights on missiles, mines (pulsing) and power-ups, and contact shading (depth-based ambient occlusion, up to 27% darker where a surface has something nearer a little in front of it). Not done: lights for explosions and weapon impacts (they need the simulation's events passed to the presentation), light that is blocked by walls (a light spills through a thin wall), and new textures (a content job, not a code one). |
| 4 | **A GPU renderer** (OpenGL, Vulkan, WebGL2 or WebGPU) behind the simulation boundary, with real lighting, MSAA, higher-resolution textures, and head-tracked VR on the web build. | **Not started.** This is the Stage 3 renderer replacement above, months of work. The Classic preset and the golden frames are its safety net; the Modern look is built so that its settings, hints from the observer (where the craft is, how fast, a collision) and tests carry over to it. |
| 5 | **Screen-level polish**: HUD scaling for high-DPI, colour-safe indicators, reduced flashing. | **Partly done**: "Reduced motion" now also switches off every moving graphics effect (sparks, exhaust, dust, smoke, the impact flash, the engine flicker). Large HUD text and a UI scale already exist; the fuel meter already has a text warning besides its colour. Not done: a real high-DPI audit of the in-race HUD, and a colour-blind-safe palette for the meters. |

**Fifth part (8 November): thirty further improvements, true colour with filtered textures, and a thread-safe rasteriser**, listed in [render-golden.md](render-golden.md#the-second-round-30-improvements-8-november-2026); the plain-colour 8-bit output, the static rasteriser state and the nearest-texel textures are no longer limits (the fixed-point maths and 8-bit stored textures remain). The honest cost: the medium and high looks are too slow on one CPU thread at 720p and above, so an adaptive quality steps them down; a GPU path is where this has to go.

**The engine behind this (fourth part, 8 November):** the picture passes are now an ordered, extensible pipeline over a shared geometry buffer (the renderer's depth, camera, lights, surface normals recovered from the depth, the HUD mask) with per-pass timing, so a new technique is one class and one test; it is written up, with what each further technique needs and the plan for a GPU backend, in [graphics-engine.md](graphics-engine.md). Light now follows surface orientation (diffuse) and adds a glint on surfaces facing the eye.

Limits to keep in mind: the web build gets the same code, but its picture passes run without SIMD (measured numbers in
[render-golden.md](render-golden.md#the-modern-look)); the Quest and any headset keep the plain picture (the frame is drawn twice per eye
frame); and the floating-point parts of the look (sparks, glow) are only promised to repeat on the same machine, so they are checked by property
(`scripts/test-modern-graphics.sh`, `HoverNetModernGraphics`), not by committed hashes.

### Menu flow: modern and classic

*Added 17 November 2026, after a review of how a player gets from the main menu to a race and back (see [menu-flow.md](menu-flow.md)).*

| # | Item | State |
| --- | --- | --- |
| 1 | **A switch**: Modern menus (default) or Classic, in Settings and with `HOVERNET_MENU_STYLE`. | **Done.** |
| 2 | **Continue card** on the main menu: the last race, one click. | **Done, then removed on 20 November 2026** when online came first (see [online-push.md](online-push.md)): the offline door is PRACTICE OFFLINE and opens the race screen. |
| 3 | **One race screen**: slim cards at the sides (the track's briefing and your best; your craft turning, laps and weapons), the middle left open for the track, one RACE button. | **Done** (`racehub.rml`, `RunRaceScreen`). Open: a mode tab (practice, online, time trial) and bots. |
| 4 | **Race again** and **Choose another track** on the results screen (offline). | **Done.** (The results card already says when a time beat your best and by how much.) Open: the gap to your ghost; "Next track". |
| 5 | **Pause menu**: shorter (Controls and Watch a replay are one step away in Settings); a one-key restart. | **Done**: the modern pause menu is shorter and **F5** restarts a local race at once. |
| 6 | **Online "Race now"** (join the best open race or start one that begins by itself), a **waiting-room lobby** (track card, player cards with ready ticks, chat drawer, countdown), **rematch**. | **Race now done** (20 November 2026, [online-push.md](online-push.md)); the waiting-room restyle and rematch are **not started**. The lobby is the most complex screen (queues, spectators, private codes) and needs a server to test; the classic lobby is unchanged in both styles. |
| 7 | **One look and one navigation** across every screen: a top bar (name, level, craft), a controls-hint bar for keyboard and gamepad, screens that slide, the lobby, Garage and Settings restyled like the new screens. | **Partly done**: the main menu, race screen, results, track browser and download dialog share the new look. Open: the rest. |
| 8 | **Settings**: Performance, Balanced and Quality presets, changes that apply at once with a "keep these?" revert, a search box. | **Not started.** |

### Menu and track-selection ideas from HoverRace Neo

*Added 17 November 2026, after a review of the HoverRace Neo browser game (game.hoverraceneo.com). Ideas only: nothing is copied from it (its code, art and wording are its own). All of it is presentation: no rules-version change.*

| # | Idea | State |
| --- | --- | --- |
| 1 | **Zone-coloured track plans**: draw each track from its real level (floor shapes, higher floors lighter so bridges show, a bright edge) with the pads in colour: fuel red, boost orange, finish line gold, power-ups cyan. | **Done** (`NetTarget/LinuxClient/TrackPlan.*`, `HoverNetTrackPlanTest`). Used by the race setup screen and the track browser. Open: use it for the in-race minimap too. |
| 2 | **A picture on every track.** | **Partly done**: every track that is on this computer has a plan in the track browser. Open: plans for community tracks that are not downloaded yet (needs thumbnails built once into the track pack manifest, with length and difficulty), and a plan on the online lobby's track list. |
| 3 | **A track browser panel**: cards with a plan, difficulty and style, your best lap, filter tabs, sorting, a search box, pages, keyboard and controller navigation. | **Done** (`assets/ui/tracks.rml`, opened from "Browse all tracks with pictures" on the race setup screen). Open: track length in km (needs measuring the route), favourites, the online host screen. |
| 4 | **The track, big and clear, behind the menus.** | **Done** (17 November 2026). The race screen's centre is a stylised 3D scene of the chosen track, drawn with the graphics card (`TrackScene.*`): a dusk sky with a sun and a glowing grid, and in the middle a small zoomed-out model of the real track with the game's own floor and wall textures, a thin neon edge, glowing pads and a beam on the finish line, orbiting slowly (Reduced motion holds it still). It is built from the level's real floors, walls and pads on another thread when the track changes, so it costs next to nothing on the main thread. The earlier textured view (the game's own renderer, drawn once as a ring of pictures) is `HOVERNET_BACKDROP=textured`. The same neon look is on the track browser's plans. A free camera for menus only: [camera.md](camera.md#the-menu-flyover-not-the-race-camera). Open: the online lobby; your craft cruising the track; finer texture detail. |
| 5 | **Craft stat bars** (speed, acceleration, jump, fuel, weight) when choosing a craft. | **Not started.** |
| 6 | **A stronger start button** (a slanted, glowing RACE slab as the one obvious action). | **Not started.** |
| 7 | **A controls legend on the race setup screen** (keys as key caps). | **Not started.** |
| 8 | **A better opening splash screen using the game's own art** (the hovercraft pictures in `assets/`). | **Not started.** The only splash in the code is the browser's sign-in gate (`RunSignInGate`), which cannot be run natively here. |

### Browser client and SDL2 parity

The browser client is a supported target of the shared HoverNet client. It must never
become a cut-down "web edition".

- Compile the shared deterministic C++ simulation and reusable resource/content code to
  WebAssembly with Emscripten. JavaScript/TypeScript is browser integration glue, not a
  second implementation of HoverNet.
- Add browser adapters for secure WebSocket networking, keyboard, Gamepad API, pointer,
  Web Audio, persistent settings, timers, focus/visibility, fullscreen, high-DPI,
  downloads/content cache and lifecycle/error handling.
- Bootstrap rendering may present the existing indexed/paletted framebuffer through
  Canvas/WebGL to get a playable client early. The eventual renderer remains shared in
  visual intent with SDL2 and must preserve the same race presentation.
- **SDL2 visual fidelity is the default.** For every screen, maintain reference SDL2
  screenshots and compare browser captures at agreed viewport sizes. Fonts, spacing,
  panels, button order, labels, icons, colours/palette, HUD placement, dialogs, loading
  states and results presentation should match within defined tolerances. Responsive
  adaptation may rearrange only where viewport constraints require it.
- **Interaction parity is equally important.** Keyboard/controller navigation order,
  default focus, escape/back behaviour, confirmations, validation, disabled states,
  tooltips/help, settings semantics and error flows must correspond between SDL2 and web.
- Maintain a machine-readable or reviewable **feature-parity matrix**. Each player-facing
  feature has SDL2 and Web status plus automated/manual parity tests. New features are not
  considered complete until both targets are complete.
- PRs that alter SDL2 UI or player-facing behaviour must update the web target in the same
  change or carry an explicitly approved temporary parity exception with an owner, reason
  and expiry release. CI reports outstanding exceptions. Stable releases require zero
  unexplained exceptions.
- Add automated browser screenshot tests corresponding to the SDL2 screenshot suite and
  behavioural tests that drive equivalent user journeys on both targets. CI flags visual
  and functional drift.
- Test the complete equivalent flow: launch, identity/onboarding, settings, lobby,
  host/join, track/options, content acquisition, loading, race HUD/gameplay, pause,
  chat/social controls, results, reconnect, replay/spectating and accessibility as those
  features become available.
- Native-only concepts such as filesystem pickers are represented with the closest browser
  equivalent without changing the surrounding HoverNet workflow. Required differences are
  documented in the parity matrix.
- Browser suspension/background throttling, refresh, lost focus and network interruption
  must fail/reconnect cleanly without leaving ghost race sessions.
- Establish budgets for WASM download/startup, track load, memory, frame time, input
  latency and network processing. Test cold and warm caches.
- CI builds and serves the web client, runs supported browser engines, executes golden
  deterministic replays, runs mixed native/web races and captures parity screenshots.
- Web content is data only; the browser never downloads and executes community native
  plug-ins. Apply CSP, origin controls, bounded parsers, dependency auditing and normal
  web supply-chain protections.

**Parity rule:** if a player can do it in the current supported SDL2 client, they can do
it in the supported web client, with substantially the same UI and flow. If a feature
cannot meet that rule because of a genuine browser restriction, it must be documented,
tested and explicitly accepted rather than silently omitted.

**Exit gate:** every supported flow works on every supported platform (desktop and web) with no legacy UI
dependency, the web parity matrix is fully accepted, (the classic preset that matched 2.0 captures was dropped, see Stage 3) and
frame-time budgets hold on the reference hardware list. A clean browser profile can open HoverNet, use the SDL2-equivalent
UI, join the same server, race native players and complete the same post-race flow. The feature-parity matrix has no unexplained gaps and
the SDL2/web visual regression suite passes.

### Longer term: one web-based UI for every platform (an idea, not decided)

*Recorded 8 November 2026. Nothing is built and nothing is decided. It is not needed to meet the Stage 3 exit gate; it is the direction to weigh when the interim steps
(a restyle of the existing SDL2 and Dear ImGui screens, and possibly a move to an HTML and CSS-style C++ toolkit such as RmlUi) have shown how far they go.*

**Why.** The menus and tools look like developer tools because Dear ImGui is a developer-tool toolkit, and the browser build is already a web page. A UI written in HTML, CSS and
JavaScript has by far the best text, layout, animation, icons and designer tooling, and the same pages could run in the browser and on the desktop, so the parity rule below would
hold by construction instead of by checking two UIs against each other.

**The idea.** Menus, settings, lobby, the Community tracks list and the Track Market, replays, results, and the track editor's panels are web pages. The race itself (the
renderer and the in-race HUD, which must be fast and sit on the game view) stays in C++. The pages and the game talk through a small, versioned message interface (commands such as
"start a local race", "host", "join", "download a track", "save settings", and events such as "race finished"); the session, networking and simulation code stays where it is.
In the browser the pages are the page. On Windows and Linux the same pages are shown by the system web view (WebView2 on Windows, WebKitGTK on Linux) next to the game view, or
an in-process alternative if one proves better.

**What it must meet before it replaces anything**
- **Controller and keyboard first:** every screen fully usable with a gamepad (spatial focus navigation, glyphs) and with touch, as today; a mouse is optional.
- **Offline desktop:** every page shipped in the installer and loaded from disk; no remote content or scripts, a strict content security policy, no navigation away, and a bridge that
  accepts only the known commands. No third-party trackers (the same rule as the web client).
- **Accessibility:** real text that scales and can be read by a screen reader, high contrast, reduced motion, colour-safe indicators.
- **Cost:** startup time, memory, and frame time with the web view open, measured on the reference hardware list; the in-race frame budget must not move.
- **No new install burden:** a machine without a usable web view still works, so the existing SDL2 UI stays as the fallback until the parity matrix says otherwise.
- **Licences recorded** before use (the web view runtime's redistribution terms, WebKitGTK's LGPL, any front-end framework, fonts and icon sets) in `THIRD_PARTY_NOTICES.md`.

**How to decide.** Build one slice (the main menu and the Community tracks list) as web pages, run it in the browser build and in a desktop web view, and measure the points
above, including a play-through with only a gamepad. Move screens one at a time behind a switch, keep the SDL2 screens as the fallback, and retire them only when the web
parity matrix is fully accepted for that screen. The track editor, which is already a browser program, is the natural first user.

**Risks.** Two UI worlds inside one game (mitigated by moving whole screens, never half of one); web view differences between platforms and versions; gamepad focus handling in the
DOM is work; a larger attack surface than a native toolkit (mitigated by local-only pages, the content policy and a narrow bridge); the Windows runtime must be present or installed.

**Exit gate (for this idea only):** the first slice runs in the browser and in a desktop web view with measured numbers inside the budgets above and is fully usable with a gamepad,
and the owner decides to proceed or to stay with the improved SDL2 UI.

### Making it feel like a modern, big-budget game (added 2026-11-09)

Rules for all of this: **no change to physics or the race camera** (CLAUDE.md rule 7; physics frozen as of Friday 2026-11-06), nothing that blurs the HUD, and everything works on desktop and in the browser.

| # | Item | Status | How, and what is open |
| --- | --- | --- | --- |
| 1 | Music | **Done** | Two OpenGameArt tracks under free licences (*Hard Left* in menus and results, *Asphalt* in races; `NetTarget/Music/CREDITS.md`), streamed as Ogg Vorbis (stb_vorbis) by the sound server, crossfaded, ducked under the pause menu, own volume setting, credited on screen. Open: a track per mood (final lap, results), more tracks to rotate, and a licensing review of the GPL track (see CREDITS.md). |
| 2 | Interface sounds | **Done** | Hover, click and back tones on every button, a click when another tab is chosen and a soft tick while a slider moves (`NoteTabSound`, `SliderTick`), all made in code (no files). |
| 3 | Race sounds | **Partly** | Countdown beeps, GO, lap chime, finish fanfare, new-best sting (code-made). The engine already follows speed. Wind and a low air rumble made in code that follow the craft's speed in volume and pitch (`UpdateSpeedSounds`; `HOVERNET_NO_SPEED_SOUNDS=1` turns them off). Other craft and missiles are panned by their bearing and given a Doppler pitch (10 November). Open: surface-specific sounds; a voice announcer (needs recorded or licensed voice: not started). |
| 4 | Start sequence | **Done** | 3-2-1-GO numbers that pop and fade, with the beeps and a controller rumble. |
| 5 | Feedback in the HUD | **Partly** | Edge flashes for impacts (red), fuel (green) and pickups (gold); controller rumble on impacts. A lap banner (lap done, its time, "BEST LAP" in gold when it beats the race's earlier laps). Live HUD numbers: the speed eases, and a place gained or lost flashes the position chip. Open: more animated HUD elements. |
| 6 | Menus | **Partly** | Main menu without scrollbars, Settings in tabs, a loading screen with tips, the results screen with XP. Screens fade in from black over a quarter of a second (`ScreenFadeFrame`; off with `HOVERNET_NO_FADE` and for the screenshot hooks). The main menu shows the player's own craft (the active Garage slot) turning slowly, drawn by the Garage's preview code on a clear background (`HOVERNET_NO_MENU_CRAFT=1` restores the old picture; still when reduced motion is on). Screens also ease up into place by a few pixels while they fade in (`ScreenFadeFrame`; not with Reduced motion). Open: transitions that slide one screen out as the next slides in. |
| 7 | Progression | **Done (local)** | XP and levels, nine achievements, a level bar on the main menu and the results screen, kept in `<config>/profile` (`Profile.cpp`, test `HoverNetProfile`). Garage unlocks done (patterns, colour sets, shape range by level; decals by achievement; level titles). Open: engine glow and finishes (need a design format change); daily or weekly challenges; seasons; an account-synced profile and a profile page listing achievements. |
| 8 | Garage | **Done (paint and shape)** | Open: free-form shape editing, more hulls. |
| 9 | Visual fidelity | **Started (stages 1-4 built; see what is not done)** | **Stage 1, done: the picture passes run on the graphics card** (`VideoServices/GpuFinisher.cpp`: OpenGL 3.3 core or OpenGL ES 3.0 through SDL, GLSL shaders for de-banding with dither, edge smoothing, sharpening, bloom at three sizes with Gaussian blurs, the highlight roll-off, the HUD edge and the vignette; the HUD's own pixels pass through exactly). It makes its own hidden context, so the renderer and ImGui are untouched; with no context (no display, the dummy driver, a browser) the CPU passes run as before. Each pass matches the CPU version within 0.6 levels; on the development machine's Intel Iris Xe the passes take 7 ms against 12 ms on the processor at 640x480 (the gap grows with resolution). **Stage 2, done: the depth-based passes** (edge smoothing, haze and ambient light, contact shading, lights, craft rim, reflection, halos) are one scene shader that reads the depth, tag and colour layers as textures. **Stage 3, done: the finished picture stays on the card.** The window's renderer is OpenGL when there is a card (`HOVERNET_RENDERER=software` keeps the old one); the finisher shares its context and writes straight into the texture SDL shows, so there is no read-back. **Stage 4, done for walls, floors and craft:** the viewport hands its surfaces to a scene sink as triangles (same transforms as the software path, so the camera is untouched), and the card draws them with the textures, a depth buffer and the tag layer (`VideoServices/3DViewportScene.cpp`, `GpuFinisher.cpp`; `HOVERNET_GPU_SCENE=0` keeps the software rasteriser with the card doing only the picture passes). The sky and the HUD are still drawn by the processor and composed under/over the card's scene. Not done: particles and weapon effects (processor), the alternate-wall second bitmap and the plain-colour patch call (not drawn by the card; I did not check how often the bundled tracks use them), the browser (keeps the processor path), the Windows build (not run), skyboxes, environment reflections and new models. Checked on Mesa llvmpipe and an Intel Iris Xe: `HoverNetGpuScene` draws six views of walls and craft within ~4 colour levels and 99-100% coverage of the software rasteriser's. The render golden frames and the camera rule guard every stage. |
| 10 | Production quality | **Open** | A steady frame rate (the GPU path), full gamepad navigation audit, localisation, crash reporting, automatic updates, first-run setup. |

## Stage 4: Content pipeline and the HoverCad successor

**Months 4 to 14, in parallel with the networking stages**

Content is HoverNet's strength: there are already about a thousand community tracks. This
stage makes them durable and makes new ones easy.

- **Versioned, portable formats** for tracks, materials, meshes, sounds, spawn points,
  checkpoints, and gameplay objects, replacing the unversioned archive, *(status: the track package v1 wraps the classic archive with a version, manifest, author, licence and hashes without altering it, see [specs/track-package.md](specs/track-package.md); a native level format is not started)* with a documented
  migration path and a compile-time guard against platform-dependent fields (carried over
  from 2.0).
- **Deterministic importers** for classic `.trk` files. The 1,009-track library is the
  conversion test corpus: every track converts, or is listed with the exact reason it
  cannot. *Status: done: `HoverNetTrackPack corpus` imports and verifies all 1,012 tracks, none failed.*
- A supported **visual editor** (detailed plan: [roadmap-track-editor.md](roadmap-track-editor.md); native Windows and Linux plus a web version, always at parity with the game client): validation as you work, undo and redo, preview, object
  placement, checkpoint tooling, and one-click playtesting. Free-play tracks (no finish
  line) become a first-class mode, not an accident of missing objects.
- Automated checks for topology, collision, checkpoint order, spawn safety, missing assets,
  and performance, building on 2.0's validator and its strict and community levels.
- **Browser-safe content parity.** Native and web clients consume the same logical tracks,
  meshes, gameplay objects and metadata and verify the same hashes/validation rules.
  Legacy native-code plug-ins are converted to safe data-driven equivalents or explicitly
  handled by the compatibility plan; they are never silently missing from web races.
- **Content distribution on 2.0's foundations:** packages with metadata, licence, author,
  dependencies, hashes, and format version; the verified downloader and manifest become a
  signed catalogue with review, reporting, revocation, and server allowlists. Record
  authorship and licence for every new track (the 2.0 library has none).
- Authoring documentation and example content under clear licences.

**Exit gate:** a creator can build, validate, package, share, and play a new track without
touching the source tree; all bundled tracks and at least 95% of the community library
convert, with every failure explained.

## Stage 5: Replays, spectating, and time trials

**Months 10 to 16**

Depends on Stage 1's determinism.

- Compact deterministic replays (versioned inputs, events, periodic snapshots) that
  re-verify against the server's recorded result. *Status (16 October 2026): replay format v1 (inputs and periodic hashes), the server's official replay, verification, and in-game playback with the real renderer are done and tested on Linux and Windows, see [replays.md](replays.md); events and embedded snapshots are not.*
- Seeking, camera controls, timeline markers, and export-friendly playback. *Status: seeking (Left/Right/Home, from snapshots) and switching the camera between craft (`[` and `]`; Left/Right for a spectator) are done in the game; a timeline bar with lap and finish markers, click-to-seek and lap jumps are done; chase-camera distance (`C`) too; a free camera and export are not (`HoverNetReplay events` lists the laps and finishes for tools).*
- Delayed live spectating (protects competitive integrity) using the server's spectator
  snapshots. *Status: done in the server, the protocol, the bot and the game client (`--spectate`), see [authoritative-race.md](authoritative-race.md); the HoverNet Servers screen lists running races to watch (desktop and browser).*
- Ghosts, time trials, personal bests, track leaderboards, and shareable replay identifiers. *Status: personal bests are done on the player's own machine (best finish per track and lap count, best lap per track; the results screen says "new personal best"; desktop and browser share the code, the browser keeps the file in IndexedDB with the other settings), see `PersonalBests.h`; nothing is sent to a server. Server-side time-trial leaderboards from verified replays exist as a tool; your own best run is kept and drawn as a ghost beside you in later races ([ghosts.md](ghosts.md); local, desktop and browser); ghosts from a friend's or a server replay and shareable replay identifiers are not built.*

- **Shared replays.** The server keeps the newest official replays of the races it ran (`--replay-keep`, default 200) and offers them to every
  player in the lobby, whether or not they took part: a "Server replays" list in Watch a Replay (newest first, by track), downloaded in pieces,
  checked against the file's own number and played by the normal replay viewer. Alongside it, **My races**: the player's own saved races on their
  device (done, see [replays.md](replays.md)). *Status: built and tested (server store with pruning, lobby messages, client tabs, a real-server test and an end-to-end game test); not yet run against the production server or in a browser.*
- **Leaderboards and track records everyone can see.** From the same replays: for each track and craft, the best five fastest laps and fastest races, each
  with the player's name and a "watch this run" link to the replay it came from (official because the server simulated it, and verifiable by anyone with
  `HoverNetReplay verify`). Shown in the game (desktop and browser) in its own **Leaderboards** screen ([leaderboards.md](leaderboards.md)), per craft (a record
  in one craft never replaces another's). Names are the display names players typed (unverified until Stage 6a accounts). *Status: built and tested like the shared replays; records last as long as their replays (no all-time board, no filters by date).*

- **Recent winners and the monthly league.** Two more Leaderboards tabs: the latest races won with two or more players, and a league (3 points for the
  winner of a race that counts, reset on the 1st of each month, winner of every past month and every finished year). Anti-cheat without IP addresses: a
  per-installation device id, distinct devices and names per race, a daily cap on the same pair ([leaderboards.md](leaderboards.md)); real identity needs
  Stage 6a accounts. *Status: built and tested natively against a real server; not yet run in a browser or against the production server.*

**Exit gate:** a race can be saved, shared, replayed, and independently verified from the
stored data, on every supported platform.

## Stage 6: Online services, in two steps

**Months 11 to 18 (6a), after the foundations are proven (6b)**

2.0 intentionally has no accounts, rankings or moderation, and these carry the heaviest
operational and legal load. They are split so the launch is not held up by them.

**6a, in 3.0:** safe basics.
- Display names, optional sign-in, privacy controls, and a guest path. *Status: display names and the guest path exist (a session name); sign-in is not built. The privacy and deletion policy the owner asked for is drafted in [account-privacy-policy-draft.md](account-privacy-policy-draft.md); it needs legal review and the owner's minimum-age decision before accounts launch.*
- Parties, invitations, private and public lobbies, and region selection. *Status: the public lobby (host, join, watch) exists, and private races (an unlisted race joined by id and a shared code) work in the protocol and server, tested over TCP; the desktop client's "HoverNet Servers" screen offers them (host, join, join a private race by number and code, watch, time trial); the browser build has the same screen over a WebSocket (single time trial checked in headless Chrome). Parties and invitations, and regions are not built (parties and invitations need accounts).*
- Mute, block, and report with a minimal moderator workflow and an audit log. *Status: done on the authoritative server, see [online-services.md](online-services.md): chat, block, report with chat context, an authenticated moderator console (HMAC challenge-response), mutes, kicks, address bans and a tamper-evident audit log.*
- Retention and deletion policy for personal data, chat, and telemetry. *Status: written and enforced by the server's hourly purge, see [online-services.md](online-services.md).*

**6b, 3.1 unless staffing and a business case justify pulling it in:**
skill-aware matchmaking, seasonal and permanent ratings with auditable result ingestion,
sanctions and appeals, tournaments (brackets, heats, seeded grids, race administration),
and administrative tooling with least privilege.

**Exit gate (6a):** a player can find and join an appropriate race, and every moderation
action is authenticated and auditable. **6b** has its own review.

## Stage 7: Migration, compatibility, and ecosystem beta

**Months 16 to 20**

- Conversion tools and reports for every bundled and community track (Stage 4).
- Preserve 2.x as an installable legacy release; keep its servers visibly separate.
- Web deployment as a release artifact: versioned, rollback-able, and checked after deploy (extends the existing post-deploy check).
- Dedicated-server images, configuration schemas, and upgrade guidance, using the packaging
  and rollback process already proven in 2.0. *Status: a configuration file with every option documented, a hardened systemd unit and operator documentation exist, see [operators.md](operators.md); a Debian package for the new server exists (reproducible, not yet in the release pipelines); signed packages do not.*
- Public beta cycles for creators, server operators, competitive players, and accessibility,
  run with 2.0's beta plan (entry and exit criteria, severity triage) as the template.
- Test rollback, regional failover, protocol-version retirement, and account migration.
- Freeze formats and public interfaces before release candidates.
- Run a browser deployment/rollback rehearsal covering HTTPS, WebSocket routing, caching,
  old open tabs, bundle versioning and rollback without disrupting native clients.
- Beta triage treats SDL2/web visual or functional parity regressions as product defects,
  not optional browser polish.

**Exit gate:** bundled and community content is migrated, creator and operator workflows are
documented, and beta participants operate without developer help.

## Stage 8: Launch readiness

**Months 19 to 22**

- Large-scale load, soak, security, recovery, and abuse-response exercises (automated, and
  repeated for every release candidate).
- An independent security review of the native client, web client/WebSocket endpoint, services, updater, content ingestion, and administrative tools.
- Restore, failover, key-rotation, rollback, and emergency protocol-shutdown drills.
- Signed packages and a signed auto-updater (2.0 has checksums but no signatures), crash
  reporting, support documentation, and release notes.
- Service-level objectives and on-call procedures; staged cohort release before general
  availability.

**Exit gate:** launch, rollback, recovery, and incident response have all been exercised
successfully, and the soak and load results are published.

## HoverNet 3.0 release criteria

Ship 3.0 only when:

- the simulation is bit-identical on every supported platform, proven by CI replays and by
  a clean UBSan run with no exemptions;
- the server is authoritative for every result-affecting action, backed by a tampering suite;
- the eight-player target passes latency, loss, multi-day soak, and adversarial tests;
- the complete game runs without the legacy client or any legacy UI dependency, and the web client matches it with the parity matrix accepted;
- replays reproduce official results and remain readable across supported patch versions;
- every bundled track is converted and validated, and at least 95% of the community library
  converts, with each failure explained;
- creators can produce and distribute content through supported tools, with authorship and
  licence recorded;
- the 6a online services are production-ready (6b is not required for launch);
- dedicated-server operators have stable, signed packages, documentation, and observability;
- accessibility, performance, security, recovery, and rollback gates have all passed;
- the browser client passes mixed-client races, WASM determinism tests and web security
  review;
- the SDL2/web feature-parity matrix contains no unexplained gaps and automated visual and
  behavioural parity tests pass.

## Scope controls

Outside 3.0 unless additional staffing and a separate business case justify them:

- an open-ended general-purpose engine;
- user-supplied native-code plug-ins (the 2.0 `ObjFac1` model is closed and retired, not extended);
- peer-to-peer authoritative multiplayer (traffic keeps routing through servers);
- pay-to-win progression or gameplay-affecting purchases;
- native-app mobile or console releases (the browser client's phone and tablet support stays), and head-tracked VR beyond the web client's, before desktop operations are stable;
- procedurally generated tracks at the expense of the supported editor;
- unlimited backward compatibility inside the new simulation;
- ratings, matchmaking, tournaments, and sanctions (Stage 6b), unless pulled in deliberately.

## Programme checkpoints and risks

At the end of Stages 0, 2, 4, and 7, hold a formal continue, revise, or stop review. The
critical path is determinism, then authoritative networking. Identity, visual upgrades,
content distribution, and competitive features must not hide a failure to prove those
foundations.

| Risk | Mitigation |
| --- | --- |
| The 1990s simulation cannot be made deterministic cheaply | Stage 0 measures it first; the ADR allows a new simulation core |
| Prediction feels worse than the relay model | prototype under real network conditions in Stage 0; keep the relay path until Stage 2 passes |
| Scope creep from social and competitive features | Stage 6 split; 6b gated by a review |
| Community content cannot all be converted | a defined 95% target with explained failures, and a legacy mode for the rest |
| Unknown licensing of community content | record authorship and licence for all new content; legal review before wider distribution of the old library |
| Browser/WASM simulation diverges | WASM is in Stage 0 determinism and every golden replay gate; never maintain separate browser physics |
| SDL2 and web UI drift | SDL2 reference screenshots, shared presentation state, parity matrix, paired journey tests and zero unexplained gaps at release |
| Web becomes a reduced client | definition of done requires both targets; temporary exceptions are explicit, owned and expire |
| WebSocket becomes a second protocol | thin transport adapter feeds the same validated server protocol/session layer |
| Small-team capacity | stage browser work from protocol/WASM proof to full UI; each stage gate must pass before dependent work expands |

## Decisions to make before kickoff

- Confirm the latency and loss targets and the eight-player limit.
- Decide who owns operations (on-call, moderation) before Stage 6a starts.
- Choose the licence and authorship policy for community content. *Proposed in [ADR 0002](adr/0002-content-licence-policy.md); the catalogue check is enforced by `HoverNetTrackPack verify --catalogue`; confirm it and get legal review.*
- Agree the Win32 deprecation timeline once the Stage 0 inventory exists.
- Confirm SDL2 as the canonical UI/UX reference for browser parity and define screenshot
  tolerances/viewports for the visual regression suite.
- Confirm the browser support matrix and the production secure-WebSocket deployment model.
- Decide, after the interim restyle of the SDL2 UI, whether to try the web-based UI slice described under Stage 3 ("Longer term: one web-based UI for every platform"); not needed for 3.0.
