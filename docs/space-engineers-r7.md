# Space Engineers compatibility build (v0.11.1 r7)

This branch preserves the v0.11.1 baseline (`dd018f79858314ed542a47c528608752b13bd261`) and the tested Space Engineers changes. It is an unofficial fork of https://github.com/metasequoiaime/msime-windows; the upstream license and notices remain applicable.

## Compatibility scope

This unofficial modification targets Space Engineers and similar games with Chinese input compatibility problems. Only Space Engineers 1 has been tested successfully. Other games, including Space Engineers 2, remain untested; they are potential future adaptation targets, not confirmed supported games. The game-specific behavior currently matches SpaceEngineers.exe only. Validation covers the windowed configuration listed below.

## Changes

- Fall back to `TF_CreateCategoryMgr` when COMless activation cannot create the category manager through COM. The affected game returned `E_NOINTERFACE`; the fallback and activation succeeded in the real host.
- Allow the IME candidate window for SpaceEngineers.exe COMless activation when the host suppresses its UI. Anchor it inside the game client area instead of using the hidden EDIT control's off-screen caret.
- Use effective half-width input in this game without modifying the shared width compartment. The game's Chinese bitmap fonts lack full-width Latin/digit glyphs and U+3000. English and idle Space pass through; Space during Chinese composition continues to select a candidate. Full-width conversion is unavailable in this compatibility path.
- Add optional early game-only diagnostics independent of the Server IPC handshake. `MSIME_EARLY_GAME_TRACE` defaults to OFF. When compiled in and opted in, it records bounded metadata asynchronously, with a 4 MiB file cap and a 15-minute per-process window.

## Validation

Windows 11, Steam Space Engineers 01_210_014, DX11 windowed, x64 diagnostic build 0.11.1.9007. Actual loaded DLL path, version and SHA256 were verified. Release build and all 17 existing CTest cases passed; the tests alone do not cover real-game behavior.

The tester confirmed Chinese composition/candidates/commit, space and number selection, Backspace, paging, Esc cancellation, Enter selection/sending without duplicate input, direct English/digits/spaces, WASD and shortcuts after closing chat, Alt+Tab, and Notepad Chinese input. Other display modes and other games have not been separately validated.

## Build and diagnostics

Follow the repository and windows/ build instructions. This is a standalone windows/ CMake project using x64-windows-static and static CRT. The tested toolchain was VS 2022 MSVC 19.44 with Windows SDK 10.0.26100.

For a diagnostic build, set `-DMSIME_EARLY_GAME_TRACE=ON`. Enable HKCU\Software\Metasequoia\Debug\EarlyGameTrace (DWORD 1). If that key cannot be read inside the game, an `early-game-trace.enabled` file beside the diagnostic DLL enables the same allowlisted trace. No other executable is traced. Logs use the actual Windows desktop directory, with the product log directory as fallback.

To disable early diagnostics, set the DWORD to 0 and remove the marker file. Restart the host. The ordinary `general.tsf_diagnostic_log` configuration is separate; set it to false to disable Server TSF diagnostics as well.

No game binaries, graphics settings, global keyboard hooks, clipboard simulation, or DLL patches in the game were introduced. This branch is a development build, not a signed official release. Local logs, private configuration, PDBs and build caches are intentionally excluded from source control.
