# Release 2.3.1 — Super Mario Land DX SRAM fix

## First-game SRAM import/export — fixed in 2.3.1

Windows: F10/Escape > Save games. Android: Menu > Save games. The first DX edition now offers Export .sav and Import .sav / .srm. The supplied DX ROM declares MBC5 battery RAM with 2,048 usable bytes; the first game's raw SRAM buttons were incorrectly disabled in 2.3. The second game remains at version 2.3.

Use Import .sav / .srm for a raw battery save. A 2,048-byte file is accepted directly. An 8,192- or 32,768-byte container is accepted only when the extra area is recognizable zero/FF padding or repeats the 2-KB RAM. Other sizes or unrecognized padding are rejected. Exports contain the 2-KB cartridge RAM and may use either .sav or .srm as their filename extension; the byte format is the same. Raw SRAM has no game identity: use only a save for the matching DX ROM.

An entirely FF-filled SRAM file is erased/empty. It contains no persistent progress to recover. Import reports this clearly and leaves the running game unchanged. An .srm extension does not make an emulator checkpoint: a separate RetroArch .state file is a different format and is not supported by this runtime's checkpoint loader. Renaming extensions does not convert formats. Use .smlsave checkpoints to preserve an exact moment in this port, including games whose SRAM contains no progress.

Before a nonempty import, an automatic .smlsave backup is written to User Data / Save Backups. A failed backup cancels import. A successful SRAM import restarts the machine. Existing save files, controls and application IDs are preserved during an update. Android is version 2.3.1, versionCode 11, signed with the same key. Physical Android file-picker testing remains outstanding.
