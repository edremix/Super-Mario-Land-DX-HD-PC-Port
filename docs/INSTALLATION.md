# Super Mario Land DX GBC PC-Port by edremix — Installation

## Requirements and ROM

Windows 10 or 11, 64-bit x64, a working graphics driver and writable per-user storage. Runtime libraries are included. Administrator rights, Python, Java and a separate emulator application are not required.

Required file: Super Mario Land DX.gbc
Size: 131,072 bytes
SHA-256: cc71de49e45c331c4a2aeb70ccc5bcb4dfb182b7ba4ec584290bf045ab8bf258

Provide your own matching DX ROM. A different region, revision or patch is rejected because the generated executable requires this exact input. This project does not download or patch a ROM for you.

## Current Windows 2.4.2 portable release

1. Download `Super-Mario-Land-DX-HD-PC-Port-2.4.2-Windows-x64-Portable.zip` from [v2.4.2](https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/releases/tag/v2.4.2) and verify `SHA256SUMS-Release-2.4.2.txt`.
2. Extract into a fresh writable folder, keep DLLs together and run `Launch.exe`. Select your own exact matching DX ROM, or use [RecompLauncher Easy Setup](../RECOMPLAUNCHER.md).
3. Back up your game data before switching from the historical installer. Do not mix launcher-managed and standalone data without a deliberate backup/restore.

The same release contains the Android ARM64 app 2.4.1. Install over a compatible existing app and import your own matching ROM at first start. The earlier Android guide and exact ROM hashes are linked from the [README](../README.md).

## Historical standalone installer (2.3.1)

1. Download `Super-Mario-Land-DX-2.3.1-ROM-Free.zip` from Release 2.3.1 and extract it, or download the direct `Windows-Without-ROM.exe` installer.
2. Run the installer. On the Select DX ROM page, browse to the matching file. Setup validates its SHA-256 and copies it as `game.gbc`; your source file is not moved or modified.
3. Choose the installation folder and optional desktop shortcut, then install. The default folder is `%LOCALAPPDATA%\Programs\edremix\SML_DX`.
4. Start the game with its Start-menu shortcut or `Launch.exe`. Display-format shortcuts are also provided.

The installer is not Authenticode-signed, so Windows may show an unknown-publisher prompt. Compare the download with SHA256SUMS.txt. All public executable downloads here omit the raw ROM.

## Updates, saves and uninstall

Close the game before updating. Setup asks for the ROM again and can reuse an already installed matching `game.gbc`. User data is stored separately in `%LOCALAPPDATA%\edremix\SML_DX`. The Start-menu User Data shortcut opens saves, settings and Game.log. Updates and uninstall preserve this data folder; back it up for important progress.

Uninstall through Windows Settings > Apps or the installed uninstaller. Installed program files and the installer-managed ROM copy are removed; the original source ROM outside the application folder is untouched. Old portable save folders are not migrated automatically: back them up, run 2.3.1 once, close it and copy the desired saves into the new data folder.

## Automated installation

Use `/VERYSILENT /SUPPRESSMSGBOXES /NORESTART /ROM="C:\path\to\matching.gbc"`. Optional `/DIR="C:\destination"` selects a folder and `/LOG="C:\path\setup.log"` retains a log. Missing/mismatched ROM input stops installation. A zero exit code indicates success.
