# Super Mario Land DX HD PC-Port — Windows 2.4.2 / Android 2.4.1

## Current downloads

The [v2.4.2 release](https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/releases/tag/v2.4.2) includes both ROM-free platform packages:

- Windows x64: `Super-Mario-Land-DX-HD-PC-Port-2.4.2-Windows-x64-Portable.zip`. Extract the entire archive and run `Launch.exe`, or install through RecompLauncher Easy Setup. The updated Settings launcher defaults 4× fast forward to off.
- Android ARM64: `Super-Mario-Land-DX-HD-PC-Port-2.4.1-Android-arm64-ROM-free.apk` (app version 2.4.1, versionCode 14, unchanged in v2.4.2). Install over the compatible existing app; do not uninstall or clear app data. On first start, select your own matching DX .gbc file. The import launcher verifies its size and SHA-256, preserves existing data on cancellation or rejection, and reuses a valid retained ROM.
- Verify both packages with `SHA256SUMS-Release-2.4.2.txt` from the same release. The [v2.4.1 release](https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/releases/tag/v2.4.1) includes the matching Android setup guide and Android ROM-free source snapshot. Earlier ROM-containing private APKs remain excluded.

Windows 2.4.1 introduced a ten-slot save-state panel with slot status, timestamps and gameplay previews. F5 saves and F8 loads the selected slot. Save-file import/export remains a separate function.

## Achievement integration (since 2.4.0)

Both Recomp Achievements and optional RetroAchievements Casual support are integrated. Open **Achievements** in the game settings (Android: Menu → Achievements). Cheats, rewind, fast-forward and imports have explicit fairness handling. Four independently authored Recomp goals are supplied as draft lists; they are not yet published on RecompLauncher. See [setup, verification and remaining tests](ACHIEVEMENTS.md).

RetroAchievements support powered by RetroAchievements (retroachievements.org). No ROM, account token or password is included. The integration is published in the ROM-free builds; real-account/device testing and hosted Recomp Achievements list publication remain unconfirmed.

<a href="https://recomplauncher.com/game/super-mario-land-dx-hd-pc-port"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

## RecompLauncher support — current Windows portable build

Install the **Windows x64 portable ZIP**, then choose your exact matching DX ROM in Easy Setup. No installer, administrator access, ROM download or build tools are needed to play. See [RecompLauncher setup](RECOMPLAUNCHER.md) and [ROM identity](ROM-CHECKSUMS.md).

The manifest provides verified-copy recognition, automatic ROM import, display/language settings, save backups and logs. The desktop manifest targets Windows. Linux, Proton, Steam Deck and the RecompLauncher Android integration have not been verified. A separate public Android APK is available. Existing ROM-containing Android APKs remain excluded.

**Super Mario Land DX GBC PC-Port by edremix**

A Windows x64 port built with static recompilation, sharp presentation of the original GBC pixel graphics, configurable controls, cheats, rewind and fast-forward. **Bring your own exact matching DX ROM. No ROM is included in the public downloads.**

<a href="https://www.buymeacoffee.com/edremix" target="_blank"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Buy Me a Coffee" style="height: 60px !important;width: 217px !important;" ></a>

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/J3J51IXR7B)

[Download current release 2.4.2](https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/releases/tag/v2.4.2) · [Installation](docs/INSTALLATION.md) · [Setup and controls](docs/SETUP.md) · [Changes](CHANGELOG.md)

![Original-aspect Windows gameplay](screenshots/01-original-gameplay.png)

## Fixed in 2.3.1: first-game .sav / .srm transfer

The Save games menu now includes **Export .sav** and **Import .sav / .srm** on Windows and Android. The supplied DX ROM declares 2,048 bytes of battery RAM. The previous first-game exclusion was incorrect. Checkpoint features and automatic recovery backups are retained.

Exact 2-KB SRAM is accepted; 8/32-KB containers are accepted when their unused area is recognizable zero/FF padding or repeats the 2-KB RAM. Exports contain 2 KB and may be named .sav or .srm. Raw saves do not identify their game. A nonempty import creates a backup and restarts the machine.

An entirely FF-filled .srm is erased/empty and contains no progress to restore. The app now explains this and leaves live progress unchanged. RetroArch .state files are a different format; renaming one does not convert it to .srm or to this port's .smlsave checkpoints. See [Setup](docs/SETUP.md).

## Save game import/export — new in 2.3

Windows: **F10 / Escape → Save games** (German: **Spielstände**). Android: **Menu → Save games** in the local Android edition. Export a **.smlsave checkpoint** to preserve this exact game moment, then import it to resume. Checkpoints require the same game, platform and compatible build; they are not a universal emulator save format.

Every import first writes an automatic recovery checkpoint to **User Data / Save Backups**. Windows users can import that backup directly. Android offers **Export latest backup** to copy it out of app storage. A failed backup prevents import. Damaged or incompatible checkpoints leave current progress unchanged.

**Super Mario Land 2 DX** also imports/exports **8,192-byte .sav battery files** for normal game progress, including Windows ↔ Android transfer. A .sav import restarts the machine. Raw .sav files do not identify their game: select a matching DX save. The supplied first-game DX ROM declares 2-KB battery RAM. Its .sav/.srm transfer was incorrectly disabled in 2.3 and is enabled in the first-game hotfix 2.3.1. An erased FF-filled SRAM image contains no progress; use checkpoints for exact moments.

Settings and touch/controller layouts are kept separately. Imported state clears rewind history. See [the full save guide](docs/SETUP.md). Fresh physical Android document-picker testing remains outstanding; both APK builds and native transfer tests passed.

## What “HD” means here

The original 160 × 144 pixel image is scaled for modern displays with a sharp pixel filter. The DX ROM supplies the color graphics. This edition does not introduce redrawn HD artwork, replacement textures or additional visible level area. Original preserves the 10:9 image; 4:3 and 16:9 stretch that same image. Black bars can remain outside the selected rectangle. 21:9 and 32:9 are not offered.

## Improvements in this edition

- Standalone Windows launcher and bundled runtime libraries; no separate emulator application or development tools needed to play. The CPU code is statically recompiled; the shared runtime still implements GBC graphics, audio and hardware behavior.
- Sharp pixel scaling, saved display preference, Original / 4:3 / 16:9 shortcuts and an F2 format switch.
- Keyboard and configurable controller bindings, with trigger shortcuts for rewind and fast-forward.
- Individually selectable cheats: Keep 99 lives, Freeze timer and Keep 99 coins. Cheats start disabled. Timer cheats are restricted to gameplay to let completion sequences proceed.
- In-memory rewind history (up to approximately 30 seconds, depending on runtime behavior), a one-second rewind action, hold-to-fast-forward at about 2.5× and a 4× menu option.
- English and German application menus with saved language preference. This does not translate the original game's text.
- Earlier per-user installer, current standalone portable launcher, ROM selection and SHA-256 validation, separate persistent user data, English installation/setup guides, dependency notices and release checksums.
- App icons based on the supplied original-style cover artwork. Original game and cover artwork authorship remains with its respective owners.

## Screenshots

These are real Windows captures from Release 2.2 (the earlier interface, before the new Save games button), without AI-generated or retouched gameplay. The 16:9 view stretches the source image inside the captured window.

![16:9 stretched gameplay](screenshots/02-stretched-16-9.png)

![English runtime settings](screenshots/03-settings-english.png)

![German runtime settings](screenshots/04-settings-german.png)

## Related Android work

The local Android edition received a compact pause menu, larger touch targets, portrait/landscape/automatic orientation, separately saved draggable touch layouts, button size/opacity settings and a toolbar toggle to hide/show controls without opening a menu. A direct Android controller input path handles digital buttons and analog axes, mapping and input tests, deadzones, and release of held input on disconnect or focus loss. Bluetooth testing was reported successful with a GameSir G8 Plus on the user's Samsung device. Android also supports original aspect and stretched fullscreen, cheats, rewind and fast-forward.

**The current public release includes the ROM-free Windows portable ZIP and Android ARM64 APK.** Only earlier private ROM-containing builds remain excluded.

## Known limits and testing

This is an experimental static recompilation project. Selected gameplay/startup paths, menus, packaging and ROM import were checked; user testing also covered Windows installation and the reported Android/controller combination. A full playthrough and extended save testing remain outstanding. Unsupported static paths may exit in strict mode; perfect compatibility is not promised.

A legacy shortcut/help hint can remain partly German while the English UI is selected. Rewind is temporary RAM history and resets when changing aspect. Disabling a cheat stops forcing its value but does not undo lives or coins already gained. Actual fast-forward speed depends on the device and may mute audio.

## Credits and source

Original games: Nintendo. Runtime/recompiler: [mstan/gbrecompiled](https://github.com/mstan/gbrecompiled), based on [arcanite24/gb-recompiled](https://github.com/arcanite24/gb-recompiled). See [credits and licensing status](docs/CREDITS.md), the preserved [license review](docs/Supply-Chain/LICENSE-REVIEW.md) and individual notices.

The release includes the shared source archive for both ports and build instructions. Raw ROMs and private signing keys are excluded. Generated game code remains game-derived; “ROM-free” is not a claim that every licensing question is resolved. No blanket license for all game content or fork changes is asserted.
