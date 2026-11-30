Teardown VR 2.0.1 (based on r7.34)

Windows x64, single-player. Requires your own Steam copy of Teardown,
SteamVR, a connected PC VR headset and the Microsoft Visual C++ x64 runtime.

SETUP
1. Extract this entire folder somewhere writable. Do not run from inside the ZIP.
2. Launch and close Teardown once, then close it before installation.
3. Double-click Install-VR.cmd. It finds Teardown through Steam's libraries,
   installs the two included VR mods and applies small checked game-script patches.
4. In Steam > Teardown > Properties > Launch Options, enter: -gfxapi OpenGL
5. Connect your headset with your usual PC VR software and make it available
   to SteamVR. Double-click Enable-VR.cmd and load a level. Existing SteamVR
   sessions are preserved. The launcher starts the game or SteamVR if needed.
6. If you use a different mod list, enable Sledge VR accessories and Sledge VR
   hYve gun pack in that list. The installer enables them in the Default list.

CONTROLLERS AND CONNECTIONS
SteamVR/OpenVR is required. Native OpenXR-only and standalone operation are
not implemented. Steam Link, Quest Link/Air Link, Virtual Desktop and native
SteamVR headsets can use the same launcher when they expose the headset to
SteamVR. These new connection flows have not been hardware-tested for 2.0.1.

Default bindings are included for Touch, Index/Knuckles and Vive wands.
Keep the input folder beside runtime. Remap through SteamVR's controller
bindings for the running application. See CONTROLS.md for separate layouts
and full actions. Earlier testing was Quest 3S with Virtual Desktop on 2.0;
no new hardware compatibility or performance guarantee is made for 2.0.1.

Tap B (right menu on Vive) for VR settings; double-tap for pause; hold for map.
Enable hYve gun pack in VR settings to use the included weapons. Its default
is off; no personal VR settings are supplied. The isolated hands/gun-pack mode
is optional. Performance.bat provides optional graphics presets.
Disable-VR.cmd turns VR off for the current session.
Uninstall-VR.cmd removes the installed VR mods, reverses the two known game
patches and removes this folder's runtime binaries. Extract the ZIP again to reinstall.
Unknown game-script versions or modified mod files are not overwritten by uninstall.

SUPPORTED EXECUTABLES
Steam build 26758720 (based on r7.34), Steam build 26320217 (based on r7.23),
and the retained 2.1 executable (based on r7.20), with 2.0.1 input/startup updates. Older runtimes retain their older
feature set; the hYve gun pack requires the 2.2 bridge. Native signatures are
checked before attaching. The installer also requires matching game scripts.
Other updates may require a new VR build. No game executable is supplied.

CONTENTS
Only VR launch/install/uninstall/performance scripts, controller bindings, runtime binaries,
the accessories/tablet mod, the extracted hYve weapon pack, reversible patches,
file checksums and required credits/licenses are included.
No saves, account information, user profiles, personal settings, logs, backups,
full game scripts, Workshop library, development source or debug symbols are included.
Personal build-path metadata has been removed from the VR binaries.

Installation creates restore copies from the recipient's own game under
LocalAppData/TeardownVR. Runtime logs/settings may be created after use; none
are present in this ZIP. Saves and unrelated mods are not included or replaced.

The current gun pack uses original hYve bullets with buffered trigger taps,
complete shotgun volleys and the green Glock sight. The latest stall-reduction
changes are retained, but freezing is not guaranteed resolved on every setup.

Weapon assets and original behavior: MythRillin / SnakeyWakey, hYve mYnd [TEST].
See the weapon pack's CREDITS.txt and the licenses folder for third-party notices.

UPDATING
Close Teardown and extract this ZIP into a new folder. Run Install-VR.cmd,
then use this folder's Enable-VR.cmd. Do not mix old/new runtime files.
The original 2.0 release remains available separately on GitHub.

STARTUP DIAGNOSTICS
If startup fails, collect these files from the same attempt:
- TeardownVR-Launcher.log beside Enable-VR.cmd.
- runtime/current/SledgePortAttach.log (or the selected compatibility folder).
- runtime/current/SledgePort21.log (or the selected compatibility folder).
Review logs before sharing; they can include local folder paths.
The native spray/camera view signature errors are not confirmed fixed.
Signature guards remain enabled; new diagnostics show what failed.

Full release notes: https://github.com/StrainZex/Teardown-VR/releases/tag/v2.0.1
