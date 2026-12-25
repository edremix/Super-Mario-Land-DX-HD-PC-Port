# RecompLauncher setup

1. Install the Windows x64 portable ZIP from [v2.4.2](https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/releases/tag/v2.4.2), not the older installer ZIP.
2. Select your matching DX .gbc ROM in Easy Setup (see ROM-CHECKSUMS.md).
3. Setup verifies its SHA-256 and copies it into recompdata/content/game.gbc. The source can then be moved or removed. Updates reuse this verified copy; no network fetch is performed.
4. Choose window mode, aspect and menu language on the launcher page, then press Play.

Saves, checkpoints, recovery backups, settings, controls, ImGui layout and Game.log stay under recompdata. The manifest lists battery saves, RTC, checkpoint slots, recovery backups and small settings for backup/sync. ROMs and logs are not save entries. Your previous standalone saves are not automatically migrated; use the game's existing import/export menu. Checkpoints still require the same game, platform and compatible build.

## Standalone use and command line

Unzip to a writable folder. Copy your exact matching ROM next to Launch.exe as game.gbc and open Launch.exe. Without new options, the existing per-user data location is retained.

- `Launch.exe --game="C:\Games\My DX ROM.gbc"`: read a ROM from that path.
- `Launch.exe --data-dir="C:\Games\MyPort\recompdata"`: keep all writable state in one folder; uses its content/game.gbc unless --game is supplied.
- `Launch.exe --prepare --game="C:\Games\My DX ROM.gbc" --data-dir="C:\Games\MyPort\recompdata"`: windowless, verified import with UTF-8 progress lines. With a valid retained ROM, --game may be omitted and it prints `progress 1 Already built`.
- `--check`: validate the selected ROM, runtime executable and bundled libraries, without starting gameplay.
- `--open-data`: open the selected data folder. Existing aspect shortcuts are retained.

`RECOMPLAUNCHER_DATA` takes priority over --data-dir, then SML_DATA_DIR and finally the existing per-user default. Launch.exe waits for the game and returns its exit code. RecompLauncher errors are printed instead of opening a blocking message box. There is no self-updater or first-start download in either launcher or game.

## Building the portable package

Run `python package.py --help`. Supply a ROM-free payload folder (game executable, bundled DLLs, defaults, documentation and notices) and an LLVM-MinGW compiler bin folder. The script rebuilds Launch.exe and writes one Windows-x64-Portable.zip, with recomplauncher.json next to Launch.exe and preserved dependency notices. It rejects game ROMs, saves and nested installers and never includes recompdata. Python and the compiler are maintainer tools only.

The desktop integration targets Windows; an Android ROM-free ARM64 APK (app 2.4.1) is included in the joint release. No Linux/macOS builds or support for Proton, Steam Deck or Android cloud saves is claimed. Recomp Achievements integration and optional RetroAchievements Casual support shipped in 2.4.0; hosted list activation and real-account checks remain unconfirmed. RecompLauncher Developer-tab UI testing remains separate from automated checks.

See [integration report and testing limits](RECOMPLAUNCHER-REPORT.md). The current portable release contains this integration; older 2.3-series installer downloads do not.

2.4.0 adds the optional RetroAchievements client and Recomp SDK. See ACHIEVEMENTS.md. Account tokens live under accounts/ and are deliberately not save/cloud backup entries.
