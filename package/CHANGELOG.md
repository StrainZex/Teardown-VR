# Changelog

## Teardown VR 2.0.1

This is a separate update to the same Teardown-VR project. The original [2.0 / r7.34 release](https://github.com/StrainZex/Teardown-VR/releases/tag/v2.0-r7.34) and its downloads remain unchanged.

### Added

- SteamVR action bindings for Oculus/Meta Touch, Valve Index/Knuckles, and HTC Vive wand controllers, with editable actions for other controllers.
- Separate controller layouts in the README, including a Vive touchpad layout for actions normally assigned to Touch face buttons.
- Shared controller input for gameplay, grabbing, menus, tablet interaction, and recentering across the included runtime variants.
- More useful launcher and attachment diagnostics for startup failures, including signature read errors and expected/actual bytes.

### Changed and intended fixes

- Preserve a running SteamVR session instead of closing it during launch. This aims to avoid disrupting Steam Link, Quest Link/Air Link, and other streaming connections.
- Check that scene-readiness messages belong to the current game process, reducing the chance of acting on a previous session's log.
- Clarify that the selected game-build label is a candidate, not a verified Steam build ID.
- Correct misleading attachment failure messages that previously said no DLL was loaded even when the VR bridge was already present.

### Still needs testing

- The new controller layouts and connection flows need real hardware testing. Earlier hardware testing covered Quest 3S through Virtual Desktop on 2.0, not this release.
- The reported `native spray` and `camera view` signature failures are not confirmed fixed. Game-code checks remain enabled. Capture the new diagnostics if either error occurs.
- No native OpenXR backend has been added. Every supported connection route must expose the headset to SteamVR/OpenVR. Direct OpenXR-only and standalone operation are unsupported.
- Freezing, performance, pose alignment, and controller feel still need a fresh headset session. Offline tests cannot prove those issues resolved.
- The supported Teardown executable snapshots are unchanged. Older compatibility runtimes retain their older gameplay features.

### Updating

Close Teardown and extract 2.0.1 into a fresh folder. Run its installer, then use its launcher. Keep the old ZIP to return to 2.0; do not mix runtime files from different versions.
