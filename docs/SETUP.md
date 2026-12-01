# Super Mario Land DX GBC PC-Port by edremix

Release 2.3 | Windows x64 — public ROM-free edition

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

## Import and export save games — new in 2.3

Windows: press F10 or Escape, then select Save games / Spielstände near the top. Android: Menu / Menü > Save games / Spielstände. Select Export checkpoint / Spielmoment exportieren or Import checkpoint / Spielmoment importieren. Use the system file picker to choose the location.

A .smlsave checkpoint stores the current game moment, including RAM and hardware state. It requires the same game, platform and a compatible build. Windows/Android checkpoint interchange and compatibility with other emulators are not promised. The loader validates ROM identity, build ABI, size and checksum. Existing compatible .state slot files can also be selected. A damaged/incompatible import leaves live progress unchanged.

Before each import, the current moment is saved automatically to User Data / Save Backups. A failed backup prevents import. Windows: open User Data from the Start menu; import a backup checkpoint to restore it. Android: use Export latest backup in the Save games menu, then import that file. Keep important exports somewhere outside the app; uninstalling Android can remove private backups.

Super Mario Land 2 DX additionally offers Export .sav and Import .sav for its normal cartridge progress. A matching raw .sav must contain exactly 8,192 bytes. Raw .sav files carry no ROM identity: choose a save from the same DX version. A .sav import restarts the machine so the game reads the imported progress. These battery saves are the format to use for normal progress transfer between Windows and Android. The supplied first-game DX ROM declares 2-KB battery RAM. Its .sav/.srm transfer is enabled in first-game hotfix 2.3.1; an erased FF-filled SRAM contains no progress.

The game stays paused during the transfer. Rewind history is cleared after an import. Settings, controls and touch layouts are not part of the transfer. Cheats remain application options: turn them off before loading a clean save. Automatic backups contain no ROM.

## First-game SRAM import/export — fixed in 2.3.1

Windows: F10/Escape > Save games. Android: Menu > Save games. The first DX edition now offers Export .sav and Import .sav / .srm. The supplied DX ROM declares MBC5 battery RAM with 2,048 usable bytes; the first game's raw SRAM buttons were incorrectly disabled in 2.3. The second game remains at version 2.3.

Use Import .sav / .srm for a raw battery save. A 2,048-byte file is accepted directly. An 8,192- or 32,768-byte container is accepted only when the extra area is recognizable zero/FF padding or repeats the 2-KB RAM. Other sizes or unrecognized padding are rejected. Exports contain the 2-KB cartridge RAM and may use either .sav or .srm as their filename extension; the byte format is the same. Raw SRAM has no game identity: use only a save for the matching DX ROM.

An entirely FF-filled SRAM file is erased/empty. It contains no persistent progress to recover. Import reports this clearly and leaves the running game unchanged. An .srm extension does not make an emulator checkpoint: a separate RetroArch .state file is a different format and is not supported by this runtime's checkpoint loader. Renaming extensions does not convert formats. Use .smlsave checkpoints to preserve an exact moment in this port, including games whose SRAM contains no progress.

Before a nonempty import, an automatic .smlsave backup is written to User Data / Save Backups. A failed backup cancels import. A successful SRAM import restarts the machine. Existing save files, controls and application IDs are preserved during an update. Android is version 2.3.1, versionCode 11, signed with the same key. Physical Android file-picker testing remains outstanding.
