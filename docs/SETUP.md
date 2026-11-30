# Super Mario Land DX GBC PC-Port by edremix

Release 2.2 | Windows x64 — public ROM-free edition

## Windows first run

Use the main Start-menu shortcut or Launch.exe. The launcher checks the ROM, starts the game without a console window, and writes Game.log into %LOCALAPPDATA%\edremix\SML_DX. Use the Original, 4:3 and 16:9 Start-menu shortcuts to select a format directly. The main shortcut uses your saved preference.

- Arrow keys: move. Z: A. X: B. Enter: Start. Right Shift: Select.
- F10 or Escape: runtime settings. The local options section is labelled Spieloptionen in the current German game UI.
- F2: cycle Original, 4:3 and 16:9. The last two stretch the original image; black bars can remain outside the selected aspect rectangle on a differently shaped monitor.
- Hold R: rewind. Hold Tab: approximately 2.5x fast-forward. The settings menu also offers 4x speed and an approximately one-second rewind button. Actual speed depends on the device; fast-forward can mute audio.
- Controller: D-pad/left stick for movement, LT for rewind, RT for fast-forward, L3/R3 for the runtime menu. Configure the controller bindings in the runtime menu. Availability depends on the Windows/SDL controller mapping.

## Cheats and rewind

Cheats are initially off on each program start. Enable them individually in the local game options section. This game includes Keep 99 lives, Freeze timer and Keep 99 coins. Disabling a cheat stops forcing its value; it does not undo already awarded lives/coins. Timer cheats are limited to normal play so level-completion sequences can proceed.

Rewind is an in-memory history, not a replacement for a persistent save. Its available duration depends on memory/runtime behavior (up to approximately 30 seconds in the current configuration). Changing aspect resets the rewind history. Back up save files before experimenting with cheats.


## Language and troubleshooting

Choose Language / Sprache at the top of the runtime menu. English is the default; the preference is saved. One legacy shortcut/help hint may remain partly German.

If the launcher rejects the ROM, compare its size and SHA-256 with INSTALLATION.md. For missing DLLs, reinstall and keep all runtime files together. For a blank window or exit, inspect Game.log and report the level/action and relevant log excerpt. Full game coverage has not been established. Controller support on Windows depends on the device/SDL mapping; check runtime bindings.

User data is separate from the application. Close the game before changing files and back up saves. The optional SML_DATA_DIR environment variable can redirect launcher data to an absolute writable path; leave it unset for normal use.
