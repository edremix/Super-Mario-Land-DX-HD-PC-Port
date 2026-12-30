# Super Mario Land DX — public source and build chain

This repository contains the Windows launcher sources, Android host-app source overlay, achievements/save-transfer feature module and common runtime patch used by this port. It does not contain a ROM or generated guest source. To build the game, provide your exact matching ROM locally and generate the guest project into an ignored directory.

## Pinned inputs

- Recompiler/runtime base: [`mstan/gbrecompiled` at `743f52e73ec5cc90478b3591632406ac7764b45c`](https://github.com/mstan/gbrecompiled/tree/743f52e73ec5cc90478b3591632406ac7764b45c)
- Runtime submodule: [`rbengine` at `28a2a472986a7d692d0378a22e756b0936413507`](https://github.com/RetroPortingToolKit/rbengine/tree/28a2a472986a7d692d0378a22e756b0936413507)
- SDL2 commit: `5d249570393f7a37e037abf22cd6012a4cc56a71`; zlib commit: `51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf`.

`source-build/patches/gbrecompiled-runtime.patch` plus `source-build/runtime-additions/` are the port's common runtime overlay. `launcher/` holds the matching Windows `Launch.exe` and `Settings.exe` C++ sources and settings UI.

## Build outline

1. Check out the exact recompiler commit and initialize `rbengine` at its pinned SHA. Apply `source-build/Apply-EngineOverlay.ps1` to a clean checkout.
2. Run `source-build/Build-Recompiler.ps1 -EngineRoot <checkout>` to build the pinned recompiler with CMake and Ninja. Keep all generated projects outside this Git checkout.
3. Run `source-build/Generate-Project.ps1 -Game SML_DX -EngineRoot <checkout> -RomPath <your exact DX ROM> -OutputRoot <ignored build folder>`. The script checks ROM size and SHA-256, writes a local-only TOML file, and runs the pinned generator with `configs/SML_DX_dispatch.toml`.
4. Build Windows with `source-build/Build-Windows.ps1` and your local LLVM-MinGW, SDL2, zlib and ANGLE/GLES paths. Build Android with `source-build/Build-Android.ps1` and your local JDK/SDK/NDK/SDL2 paths. Android signing keys remain local.
5. `source-build/Build-Android.ps1` applies the Android host overlay from `android-overlay/SML_DX/` and points the generated native build at the public feature sources. The overlay contains the ROM import screen, UI/input glue and game activity; it contains no generated guest C.

## Verification state

Both Windows launcher sources compiled locally with LLVM-MinGW 20261104-ucrt-x86_64. This is not a clean-checkout full game build. Android device/install regression and a full regenerated Windows package test have not been completed from this public source branch. Do not treat this source publication as a finished reproducible release until those tests pass.

## Boundaries

The generated project is derived from the builder's private ROM and must stay local. The runtime patch is limited to common runtime/UI code; no generated game functions, ROMs, saves, release binaries or frame artwork are included. Matthew Stanley confirmed MIT redistribution rights for his original contributions to the pinned recompiler fork, and Toruzz stated that his own DX-hack contributions may be treated as CC0/public-domain-equivalent for this purpose; see [license and source provenance](PROVENANCE-AND-LICENSES.md). The [Windows DLL inventory](WINDOWS-DLL-PROVENANCE.md) records package and byte provenance. Nintendo-owned game-derived output and other third-party rights are still not cleared by those statements.

See [detailed source-build commands](source-build/BUILD-SOURCE.md) and [component/license/artifact provenance](PROVENANCE-AND-LICENSES.md) for the full input chain, historical asset hashes and explicitly open licensing/build reproducibility items.
