# Achievements — 2.4.0 candidate

Both Super Mario Land DX ports now link Recomp Achievements and the optional RetroAchievements client. RecompLauncher and RetroAchievements remain separate services: a RetroAchievements unlock never becomes a Recomp Achievements unlock.

## Windows

Open the game with Launch.exe. Press F10 / Escape and expand **Achievements**. Recomp Achievements connects when RecompLauncher starts the game with its session. For RetroAchievements, tick **Enable RetroAchievements**, enter your own username/password and press **Sign in**. The account token is remembered; the password field is cleared after submission. **Sign out** removes the saved token. You can inspect the original achievement list in the same section. Unlock notices appear over gameplay.

RetroAchievements is optional and disabled by default, except when the player previously enabled it. It works independently of RecompLauncher, exclusively in Casual / Softcore mode; Hardcore is never enabled. Each port sends its own product/version User-Agent. No credentials were used for the automated tests, and no real account has been signed in by the developer tooling.

## Android

Public ROM-free arm64 APKs are now attached to release 2.4.0 (versionCode 13). The first-start import launcher validates the player's exact DX ROM and copies it into private storage before SDL starts; an already installed valid ROM is reused. Package IDs stay the same, and production-key rotation preserves upgrade signing continuity. See [Android-Setup-2.4.0.md](Android-Setup-2.4.0.md) for supported revisions, signatures and test limits. The older ROM-containing PRIVATE APKs remain excluded from public downloads.

Open **Menu → Achievements** for the native RetroAchievements account/list dialog. HTTPS requests run on worker threads; credentials and account tokens are excluded from release archives and Android backups. Imported ROMs are also excluded from backups. Real-device installation, first-start UI, provider cancellation and real-account awards remain unverified. Successful builds, host importer tests and certificate-lineage checks do not replace device testing.

## Supported original RetroAchievements sets

- Part 1: game 504; matching DX v1.0, MD5 `b45f850d25943a636d9999f90a2bbaa8`.
- Part 2: game 540; matching USA DX v1.81, MD5 `946a4a60bbd5328ca2250d5f9f0606c7`.

These hashes were checked against the actual local ROMs and the public supported-hash pages. The SDK is given the fingerprint only after the runtime's immutable SHA-256 identity matches this port. Neither a ROM nor an achievement set copied from RetroAchievements is distributed. The original, unchanged RetroAchievements set is fetched for the signed-in player by the SDK.

Sources: https://retroachievements.org/game/504/hashes and https://retroachievements.org/game/540/hashes.

## Recomp Achievements list publication

The SDK connection and memory reader are integrated for both games. Independently authored draft event lists are included in `lists/SML_DX.json` and `lists/SML2_DX.json`, with four original goals each: collect a coin, collect ten live coins, collect twenty-five live coins, and reach a live ending transition. Demo gameplay is excluded. No titles, descriptions or condition strings were copied from the RetroAchievements sets.

These draft lists have no invented catalog `game` ID. They can be used with `RL_ACH_TEST=<list path>` outside RecompLauncher. Before players receive them through RecompLauncher, obtain each game's actual catalog ID, add it as `game`, and have the list reviewed/published through the developer hub. They are NOT already live on the website. Ending detection is covered by controlled RAM tests, but a full natural playthrough has not been completed.

The memory reader follows the SDK/rcheevos Game Boy address map: fixed WRAM bank 0 at C000, physical bank 1 at D000, HRAM at FF80, CGB banks 2–7 at 10000–15FFF, and additional cartridge banks at 16000 onward. Reading does not touch the live GB bus or change I/O registers.

## Cheats, rewind, fast-forward and imports

- Enabling a cheat marks the Recomp session Casual before the cheat is applied. RetroAchievements checking is held for the rest of that application run, even after the cheat is switched off, because turning it off does not undo changed coins/lives. The UI explains the hold. Restarting the application creates a fresh session; loading a checkpoint cannot clear a live session's taint. Debug memory writes receive the same treatment.
- Rewind and checkpoint import restore RetroAchievements' partial rule progress from the snapshot. They notify RecompLauncher of the save load and mark the session Casual. Already reported Recomp events are not rolled back or emitted twice. Importing an already-finished checkpoint does not create a fresh ending/coin event.
- Compatible old schema-2 checkpoints without achievement data can still load; partial achievement progress is reset instead of guessing. Checkpoints written by 2.4 add a CRC-checked optional host-progress trailer and cannot be loaded by older builds that do not understand it. Existing game-specific snapshot extensions remain separate. Battery .sav/.srm formats are unchanged.
- Battery imports reset partial achievement rules, rebase live event detection, mark the Recomp session Casual and restart the guest. Invalid imports leave live state unchanged and do not trigger successful-import notifications.
- Fast-forward marks Recomp sessions Casual. RetroAchievements remains Softcore and is checked once per completed guest frame, independent of presentation speed. Pauses and rewind presentation never add achievement frames; idle polling handles network replies while paused.

## Accounts and backups

Tokens are stored under the selected user-data directory in `accounts/retroachievements/retroachievements.json`. No password is stored by the game. This account folder is intentionally absent from the RecompLauncher save/cloud backup entries and excluded from Android cloud/device-transfer backup rules. Do not copy it into a release or include it with diagnostic reports. Use **Sign out** on shared machines.

## Verification

- SDK pinned to `elripalda/RecompAchievements@3b95f14d195a56e24cc12608d52b408398bd561a`; its license and the rcheevos/cJSON notices are retained.
- SDK tests passed: memory rules, fake-server RetroAchievements sign-in/unlocks/Softcore/hold/state/offline/logout, and Windows named-pipe reconnection.
- Both port-specific integration tests passed with the real SDK, a synthetic GB memory image and a fake HTTP server: correct fingerprints, mapped WRAM/HRAM/extended banks, Softcore requests, real rule unlocks, rewind of partial hit counts, legacy checkpoints, corrupted trailer rejection, successful checkpoint/battery imports, finished-save false-positive prevention, sticky cheat hold, fast-forward Casual marking and all four independent Recomp events.
- Both actual generated game binaries completed 2,100 headless guest frames with no interpreter fallback. Both also unlocked the first own Recomp achievement from an actual in-game coin collected through input, without RAM writes. These were local test-mode unlocks, not website/account awards.
- Windows and Android builds are produced separately. Automated tests do not establish a full playthrough, real-account server acceptance or physical-device UI behavior. Those remain explicit pre-release checks.

RetroAchievements support powered by RetroAchievements (retroachievements.org).

SDK documentation: https://github.com/elripalda/RecompAchievements/blob/main/docs/adding-it.md and https://github.com/elripalda/RecompAchievements/blob/main/docs/retroachievements.md.
