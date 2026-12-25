# Changelog

## 2.4.2 — Windows Settings launcher

- Windows portable build updated; 4× fast forward defaults to off.
- Android package remains 2.4.1 (already defaults to off); both packages attached to v2.4.2.

## 2.4.1 — Windows + Android

- Windows ten-slot save-state panel with timestamps, previews and F5/F8 for the selected slot.
- Android ROM-free APK versionCode 14, existing app ID and signing lineage retained.

## 2.4.0 — Achievements and ROM-free Android

- Recomp Achievements SDK with a read-only GB/CGB memory bridge and independently authored draft event lists.
- Optional RetroAchievements sign-in, original supported DX sets in Casual mode, achievement list and notifications.
- Completed-frame ticking, paused network polling, sticky cheat/debug hold, Casual marking for rewind/import/fast-forward, and checkpointed partial rule progress.
- Windows controls and a native Android achievement dialog/HTTPS bridge; account folders excluded from save/cloud backups.
- Both real games triggered their first own coin achievement in headless input-driven tests. Real-account/device and full-playthrough tests remain outstanding.

## 2.3.2 (development milestone, shipped in 2.4.0) — RecompLauncher portable integration

- ROM-free Windows x64 portable ZIP with a top-level recomplauncher.json.
- Optional --game, --data-dir and windowless --prepare launcher modes; exact SHA-256 validation, atomic ROM import and cancellation recovery.
- RecompLauncher settings for window mode, aspect and menu language; declared save/checkpoint backup paths and logs.
- Under RecompLauncher all data lives in recompdata; existing standalone user data is not automatically copied. Use the existing save import/export UI to transfer progress.
- Gameplay, graphics, save formats and launching without the new options are unchanged.

## 2.3.1

Fixed the first-game exclusion of raw SRAM import/export. Added .srm selection, recognition of padded/mirrored 2-KB SRAM, and a clear no-progress message for erased FF files. The second game remains 2.3.

## 2.3

Added the visible Save games section, system file pickers, checkpoint export/import, automatic recovery backups and Android backup export. Land 2 also supports battery .sav export/import and an in-process reboot after import. Load operations validate input before replacing live state; backup failure cancels import. Existing data locations, Android package IDs and signing identity are preserved.

## 2.2

Promoted the accepted 2.1 runtime to release 2.2, with updated launcher/package version metadata, English documentation, release archives and checksums. This promotion did not add newly drawn graphics or a different gameplay engine.

## 2.1

English/German application language selection and saved preference; documentation, dependency/provenance records and packaging verification updates.

## 2.0

Windows installers with and without ROM, external ROM selection and validation, a standalone launcher, separate user data, English installation/setup documents and versioned release packaging. Only the without-ROM edition is distributed here.

## 1.4 / 1.4.1

Android controller input path beyond SDL mapping, input testing and remapping; compact menu and larger controls; portrait/landscape support; independent editable touch layouts and visibility toggle. Supplied cover artwork was adopted for app icons.

## 1.2 / 1.3

Selectable cheats, rewind and fast-forward; display format controls; Windows Original/4:3/16:9 stretch choices and Android original/fullscreen stretch. 21:9 and 32:9 options were removed. Touch controls gained a direct show/hide action.

## Initial versions / 1.1

Static-recompilation builds for Windows and Android, with sharper presentation of the original DX pixel graphics and bundled runtime support.
