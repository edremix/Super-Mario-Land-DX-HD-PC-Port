# Android 2.4.0 — ROM-free installation and setup

Super Mario Land DX GBC PC-Port by edremix

Super Mario Land 2 DX GBC PC-Port by edremix

These public arm64 APKs contain no ROM. Each app imports the player's own matching, uncompressed .gbc file on its first start. The earlier PRIVATE APKs are not release assets. This guide supersedes the earlier achievement guide's Android packaging/signing section.

## Install and start

1. Download the matching `2.4.0-Android-arm64-ROM-free.apk` from the game's GitHub release. Android 7.0 or later and an arm64 device are required.
2. Install the APK. When updating an existing matching app, install over it; do not uninstall or clear app storage. Export important checkpoints/battery saves before updating.
3. Open the app. If a valid private ROM is already installed, it is verified and reused automatically. Otherwise, tap **Select ROM** / **ROM auswählen** and choose your own uncompressed .gbc file using Android's system document picker.
4. The importer checks the exact file size and SHA-256, copies the verified file into private app storage and starts the game. It does not modify the source file. Future starts reuse the private copy, so moving the source file is safe.

No broad storage permission is requested. Cancel returns to the import screen; incorrect, truncated or unreadable files show a retry message. An invalid selection never replaces an existing ROM or changes saved games. ZIP files, other revisions and the original monochrome games are not accepted.

| App | Required DX revision | Bytes | SHA-256 |
| --- | --- | ---: | --- |
| Super Mario Land DX | DX v1.0 | 131072 | `cc71de49e45c331c4a2aeb70ccc5bcb4dfb182b7ba4ec584290bf045ab8bf258` |
| Super Mario Land 2 DX | DX v1.81 (USA) | 1048576 | `1dd604a91b9ee99ef381cc795da3ae28c72d04ba9de78b355df829e56ce49c46` |

## Controls, saves and achievements

Portrait/landscape, touch-control visibility/layout and gamepad controls remain available. **Menu → Save games** imports/exports supported saves. **Menu → Achievements** provides optional RetroAchievements sign-in and the original list. Cheats hold RetroAchievements until an app restart; rewind/imports restore or reset partial progress as described in ACHIEVEMENTS.md. Recomp event lists remain drafts pending catalog IDs/review/publication; releasing these APKs does not publish those lists.

Imported ROMs, temporary ROM imports and account tokens are excluded from Android cloud/device-transfer backups. Keep your own ROM copy. Uninstalling or clearing app storage removes local app data; export saves first.

## Signing and upgrades

The public APKs are non-debuggable release builds, versionName 2.4.0, versionCode 13. Package IDs remain `io.gbrecompiled.sml_dx` and `io.gbrecompiled.sml2_dx`. A persistent production signing key is linked to the previous private-build certificate through Android's signed proof-of-rotation. Android 9+ uses the new production certificate; Android 7/8 retains the original signature for update compatibility. Keep the release keystore, password and lineage privately backed up, never in GitHub or source archives. Future releases must retain this identity/lineage.

## Verification and limits

Both real ROMs pass host-Java tests of the exact importer implementation: successful import/reuse, wrong-game hash, wrong size, empty/truncated/oversized input, simulated document-provider failure, temporary-file cleanup and preservation of an existing valid ROM. Release APKs are separately checked for signatures, package/version/launch activity, non-debuggable status, ROM extensions and complete source-ROM byte sequences in every ZIP entry, including native libraries.

No Android device or emulator was connected during these checks. First-start UI, provider cancellation, portrait/landscape UI and installation over the existing app must still be checked on a device. Certificate lineage verification establishes signing continuity, not an actual device-install test. Real-account achievement awards remain unverified.

For Android source, use the additional `Super-Mario-Land-DX-Ports-2.4.0-Android-ROM-free-Source.zip` attached to the releases. It contains the complete matching source snapshot for both games, including this importer. The earlier source snapshot remains the original Windows/private-Android snapshot.
