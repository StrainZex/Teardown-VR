# Teardown VR 2.0.1 validation

Checked November 30, 2026 on Windows x64 with Visual Studio 2022 and Python 3.14.

## 2.0.1 build and automated checks

- Built the current runtime and both retained compatibility runtimes from source, with freshly compiled native dependencies.
- Passed 276 stereo, camera, input, and signature-guard checks. Signature fixtures are synthetic; they do not establish compatibility with an unknown game executable.
- Passed 22 grab/contact-path checks with mocked game APIs, plus pose-cache, avatar, focus/staleness rejection, and player-assist checks.
- Passed 27 controller layout checks, including Vive pad regions and held gestures, recenter click reservation, invalid analog values, neutral releases, and input refresh during menu-only rendering.
- Passed controller manifest/binding checks for Touch, Index, and Vive; all runtime input consumers use the shared adapter.
- Passed 21 startup/log/PowerShell checks for PID/time-qualified logs, stale logs, bounded reads, runtime discovery, and preserving SteamVR sessions.
- Passed the live desktop OpenGL test for both-eye HUD blending, clipping, cursor visibility, and render-state restoration.
- Passed Lua accessory/menu and hYve behavior checks, tablet asset checks, and 12 performance-preset/restore checks.
- Reviewed input paths for per-frame work: action handles initialize once; sampling covers scene and menu-only presentation; fallback device discovery is cached. No new blocking file reads or scene scans were added to render/input paths. Launcher log reads are bounded and happen outside the game process.

## 2.0.1 limits

No headset or in-game session was run for 2.0.1. Real-device bindings, controller feel, headset alignment, streaming behavior, and performance still need hardware testing. Earlier Quest 3S/Virtual Desktop testing was for 2.0.

No current-session log file was available to run `tests/check_freeze_log.ps1` against. The previously supplied r7.34 screenshot contains a 2,531 ms desktop-swap stall and a watchdog warning; it is not validation of the new DLL. Freezing is not claimed resolved. The `native spray` and `camera view` errors remain unconfirmed; diagnostics improved while signature guards stayed enabled.

SteamVR/OpenVR is required; native OpenXR-only rendering and standalone play are not implemented. Older runtimes retain older gameplay features. Original 2.0 downloads are preserved. `SOURCE_MANIFEST.json` describes the 2.0.1 source package.

## Historical 2.0 source archive validation

Checked November 26, 2026 on Windows x64 using Visual Studio 2022 and Python.

- Compiled all three runtimes from the included source and dependency files,
  without using pre-existing project object files or game executables.
- Ran 276 stereo, camera, input and signature-guard checks. Default signature
  tests used synthetic data; they do not establish compatibility with an
  unknown real executable.
- Ran 22 grab/contact-path checks with mocked engine APIs, nonblocking pose
  snapshot and avatar checks, and player-assist checks.
- Passed the live OpenGL both-eye HUD, controller cursor and state-restoration test.
- Passed Lua accessory/menu and weapon-behavior tests, including buffered firing,
  complete shotgun volleys, original impacts/tracers and bounded inventory writes.
- Passed tablet asset checks and 12 graphics-preset/restore checks.
- Generated the portable runtime ZIP from this source tree.
- All packaged PowerShell scripts passed syntax parsing.

This source export changes packaging and build/test paths, not native gameplay
code or the mod's Lua/model/sound content. Those files match the existing r7.34
source and release. Source archive hashes are listed in `SOURCE_MANIFEST.json`.

No new headset session was performed for this source export. The last available
r7.34 game log still contained frame gaps of at least 250 ms and watchdog warnings.
Loading/focus changes can contribute to those measurements; their cause is not
established by the log alone. Freezing is not claimed resolved. Private session
logs and game-derived analysis fixtures are not included.
