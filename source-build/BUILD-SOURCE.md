# Rebuilding the two ports from source

This source layer is for the game's own launcher, runtime changes, achievement/save-transfer feature code and host-app glue. The shared `achievements/source/features` module is the project's own feature source and is consumed by `source-build/game_build.cmake`. It does not contain ROMs, generated guest C files, game data, an APK/EXE, signing keys, or the Game Boy Color frame artwork. A matching ROM must be supplied locally to the pinned public recompiler to generate guest code; that output stays on the builder's machine.

## Source chain

1. Start from `mstan/gbrecompiled` commit `743f52e73ec5cc90478b3591632406ac7764b45c` and its declared submodules. Use `RetroPortingToolKit/rbengine` commit `28a2a472986a7d692d0378a22e756b0936413507` for the runtime dependency. Apply `patches/gbrecompiled-runtime.patch` from this repository. This patch changes only common runtime and platform files; it contains no generated `SML_DX` or `SML2_DX` game functions.
2. Obtain SDL2 `5d249570393f7a37e037abf22cd6012a4cc56a71`, zlib `51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf`, LLVM-MinGW 20261104-ucrt-x86_64, CMake 4.4.5, Ninja, JDK 17, Gradle 8.7, Android SDK/build tools 34, NDK 26.3.11579264, and the ANGLE/GLES import libraries from their respective upstream sources. Do not copy prebuilt SDK/runtime files into this repository. See the license review for the still-incomplete provenance of some legacy Windows DLLs.
3. Generate the game project locally with the pinned `gbrecomp` and the user's exact matching ROM. Keep the ROM path in a local-only TOML config, point `output_dir` at an ignored local build folder, and use that game's `*_dispatch.toml` manifest from `configs/`. Never commit or upload the generated output folder.
4. Build `launcher/launcher.cpp` and `launcher/settings_launcher.cpp` against the matching `game_config.h` using LLVM-MinGW. Then run `Build-Windows.ps1` with the generated game project and local SDL2/zlib/GLES paths. The script compiles both launcher programs and the native executable; it does not bundle the ROM or artwork. The script installs the checked-in `game_build.cmake` glue and uses the public `achievements/source/features` sources.
5. To build Android, run `Build-Android.ps1` with that game's generated Gradle project and local SDK paths. It overlays only the public Android host/activity sources and manifest, redirects the generated native CMake feature include to the same public feature module, and uses that module. The ROM importer asks the player to choose their own file at first start; no ROM is placed in the generated Android assets.

## Local regression checks

- First run `tests/test_integration.py` and the game-specific Android ROM-import tests from the project source. Tests must use temporary data directories and synthetic inputs wherever possible.
- After a local ROM has been provided, generate and build each game in a fresh ignored directory, run the packaged Windows launcher, and run the APK on an Android device. Keep logs, generated guest C, screenshots containing the ROM/game, APK/EXE outputs, and saves local.
- For SML2, also run `tests/test_static_dispatch.py -v` and `tools/check_static_dispatch.py` as described in `docs/STATIC-DISPATCH-ISSUE-2.md`. Gameplay regression remains separate from static source coverage.

## Reproducibility boundary

Launcher sources compile with the pinned local LLVM-MinGW toolchain. The full game and Android build is not reproducible from this Git repository alone because it intentionally omits the player's ROM and resulting generated code, and some external Windows runtime binaries lack exact source-build provenance. The source chain identifies the public generator/runtime bases and all project-authored overlay sources; it does not claim that a ROM-free checkout can build the final game executable by itself.

## Verification record

For this source-chain change, the PowerShell scripts parse successfully, the Android feature-include rewrite was exercised against the generated CMake line, the common runtime patch passes `git apply --check` against the pinned clean source snapshot, and both launcher sources were compiled locally with LLVM-MinGW. The Python integration-test files pass syntax compilation. The end-to-end package test was not run because the available Python 3.12 environment lacks `jsonschema`; a clean generated native build, Android SDK/device install, and a fresh full gameplay/update regression were not run for this source branch. No successful full-build claim is made.
