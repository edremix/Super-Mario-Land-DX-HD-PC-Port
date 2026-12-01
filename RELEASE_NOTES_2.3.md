# Release 2.3 — save game import and export

## Save game import/export — new in 2.3

Windows: **F10 / Escape → Save games** (German: **Spielstände**). Android: **Menu → Save games** in the local Android edition. Export a **.smlsave checkpoint** to preserve this exact game moment, then import it to resume. Checkpoints require the same game, platform and compatible build; they are not a universal emulator save format.

Every import first writes an automatic recovery checkpoint to **User Data / Save Backups**. Windows users can import that backup directly. Android offers **Export latest backup** to copy it out of app storage. A failed backup prevents import. Damaged or incompatible checkpoints leave current progress unchanged.

**Super Mario Land 2 DX** also imports/exports **8,192-byte .sav battery files** for normal game progress, including Windows ↔ Android transfer. A .sav import restarts the machine. Raw .sav files do not identify their game: select a matching DX save. The supplied first-game DX ROM declares 2-KB battery RAM. Its .sav/.srm transfer was incorrectly disabled in 2.3 and is enabled in the first-game hotfix 2.3.1. An erased FF-filled SRAM image contains no progress; use checkpoints for exact moments.

Settings and touch/controller layouts are kept separately. Imported state clears rewind history. See [the full save guide](docs/SETUP.md). Fresh physical Android document-picker testing remains outstanding; both APK builds and native transfer tests passed.

Windows downloads are ROM-free only. Supply your own exact matching DX ROM. No Android APK or ROM-included installer is uploaded. Prior experimental compatibility and licensing/provenance limits remain documented.

## SHA-256

```text
50105b17c8d8f0a8c0ebc778928e8dd0958d6ddc7e2d3a062df79d18420eee09  Super-Mario-Land-DX-2.3-ROM-Free.zip
f4d1407df92a55afd2409ef9e235a68dbcecb58b045d96a59b9b3be12b3202a7  Super-Mario-Land-DX-2.3-Windows-Without-ROM.exe
457e5fc568f7b79601e51caa5bfcb631ea0e427955133603a14af5cb885d1282  Super-Mario-Land-DX-Ports-2.3-Source.zip
7bf41ab510e205ee33d52d8bfd49a9da805b2bb06c29c419b056e0e66ba53f0b  Super-Mario-Land-DX-2.3-English-Documentation.zip
```
