# Release 2.3.1 source snapshot

This snapshot contains the actual local runtime/recompiler source, generated C for both games, current game feature module, Android Java/Gradle projects, SDL2 2.32.10, zlib 1.3.1, rbengine and the launcher/installer/localization source. Raw .gb/.gbc ROMs, BIOS images, APK/EXE/DLL outputs, signing keys, SDK binaries, build caches and .git directories are excluded. License gaps are recorded in the release Supply-Chain/ folder; this archive is not a blanket relicensing of upstream or Nintendo-derived content.

## Windows

Requirements: CMake + Ninja, x64 LLVM-MinGW (release used 20261104-ucrt-x86_64), SDL2 development package 2.32.10, zlib static development library, and ANGLE GLES/EGL headers/import libraries plus the matching runtime DLLs. Toolchains and legacy prebuilt DLL sources are not bundled. See components.json and binary-inventory.json for versions/provenance.

Configure the generated game directly, for example:

cmake -G Ninja -S gbrecompiled/output/SML_DX -B build-SML_DX -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DGBRT_BOOT_IMPLEMENTATION=HLE -DGBRECOMP_RECOMP_UI=OFF -DRBE_BUILD_TESTS=OFF -DSDL2_DIR=<SDL2 CMake directory> -DZLIB_LIBRARY=<static zlib library> -DZLIB_INCLUDE_DIR=<zlib include directory> -DCMAKE_C_FLAGS=-I<GLES includes> -DCMAKE_CXX_FLAGS=-I<GLES includes> -DCMAKE_EXE_LINKER_FLAGS=-L<GLES import libraries>

cmake --build build-SML_DX

Repeat with SML2_DX. The generated ROM source contains an external pointer and expected SHA, not the ROM input. Build the recompiler from gbrecompiled/ only if regenerating code; provide the exact private ROM separately. The shipped generated C can be built without the raw ROM, but play requires that ROM.

Compile distribution/launcher.cpp with the matching game's game_config.h and launcher.rc using LLVM-MinGW C++17, -static -municode -mwindows, -lshell32 -lbcrypt. The resource should be compiled from that game's distribution subfolder so Game.ico resolves. Place Launch.exe beside the matching game executable and runtime DLLs. The payload needs defaults/ and Documentation/ from the matching installed distribution (game.gbc and uninstaller files are excluded when preparing a ROM-free installer payload).

Inno Setup 7.1.1: ISCC /DPayloadRoot=<payload parent> /DRomRoot=<private ROM directory> /DWithROM=0 distribution/SML_DX.iss builds the ROM-free installer. /DWithROM=1 includes the exact ROM. Repeat for SML2_DX. ROM-free compilation does not read a ROM input.

## Android

Requirements used by this release: JDK 17, Gradle 8.7, Android SDK platform/build-tools 34, NDK 26.3.11579264, CMake 3.22.1. Extract to a short path on Windows. Set SDL2_SOURCE_DIR to the SDL2 folder in this snapshot; set JAVA_HOME and ANDROID_HOME to your own SDKs. No local.properties or developer signing key is shipped.

Copy the exact privately supplied ROM to gbrecompiled/output/<game>/android/app/src/main/assets/game.gbc before assembling the ROM-included APK. Run Gradle :app:assembleDebug from that game's android folder. A newly generated debug key will not match the author's earlier APKs; updates of those installed apps require the existing signing identity, which is intentionally not part of this archive. Source language catalogs are in runtime/src/gb_ui_i18n.cpp and Android UiStrings.java; locale tests are supplied under distribution/.

## Completeness and boundaries

source-files.sha256 lists every included file. A relocated native CMake build is used to check the current snapshot layout. Hardware SDKs, graphics-driver libraries and exact source provenance for legacy ANGLE/GCC binaries remain external requirements; they are not presented as reproducible here. Do not add ROMs or private keys when redistributing the ROM-free source archive.

Release 2.3 adds features/save_transfer.cpp and save_transfer.h. Windows links comdlg32 for Unicode system file dialogs. Android document-picker code is in GameActivity.java, with a queued MobileBridge request processed on the runtime host thread.

2.3.1 is a first-game-only SRAM hotfix: its Android build is versionCode 11. The second game remains 2.3. For the first DX ROM the raw battery RAM is 2 KiB. Import accepts recognizable 8/32 KiB padded/mirrored SRAM and rejects erased FF files without modifying live progress.
