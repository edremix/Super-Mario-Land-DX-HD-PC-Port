# Source, license and artifact provenance

## Public source chain

| Component | Exact source | Notes |
| --- | --- | --- |
| GB recompiler | [`mstan/gbrecompiled@743f52e73ec5cc90478b3591632406ac7764b45c`](https://github.com/mstan/gbrecompiled/tree/743f52e73ec5cc90478b3591632406ac7764b45c) | Project generator and upstream runtime tree. |
| Runtime dependency | [`RetroPortingToolKit/rbengine@28a2a472986a7d692d0378a22e756b0936413507`](https://github.com/RetroPortingToolKit/rbengine/tree/28a2a472986a7d692d0378a22e756b0936413507) | Declared submodule revision. |
| Port runtime overlay | [`source-build/patches/gbrecompiled-runtime.patch`](source-build/patches/gbrecompiled-runtime.patch) and `source-build/runtime-additions/` | Project-authored common runtime changes, applied after the pinned upstream checkout. |
| Port features | [`achievements/source/features`](achievements/source/features) | Project-authored achievements, save transfer and mobile bridge integration. RecompAchievements SDK provenance and license are recorded in its `third_party/RecompAchievements` directory. |
| Launcher and settings | [`launcher/`](launcher) | Project-authored Windows launcher/settings source. |
| Android host overlay | [`android-overlay/SML_DX/`](android-overlay/SML_DX) | Project-authored Android host/activity and ROM-import glue. |
| Game-specific dispatch metadata | [`source-build/configs/SML_DX_dispatch.toml`](source-build/configs/SML_DX_dispatch.toml) | Small runtime-confirmed dispatch seed list; no machine code or ROM bytes. |

The build scripts pin CMake 4.4.5, Ninja, LLVM-MinGW 20261104-ucrt-x86_64, SDL2 commit `5d249570393f7a37e037abf22cd6012a4cc56a71`, zlib commit `51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf`, JDK 17, Gradle 8.7, Android build tools 34 and NDK `26.3.11579264`. Toolchain acquisition and the exact binary hashes for all external SDK/toolchain downloads are not yet locked by this source repository.

## License and origin review

- - The authored files have a limited project MIT allowlist; see `LICENSES.md`. Stanley's separate grant covers his original upstream contributions, with its exact text copied to `LICENSES/Matthew-Stanley-MIT.txt`.
- The pinned upstream repositories and the bundled RecompAchievements/rcheevos/cJSON components retain their upstream license files. Check each component's included license before redistribution.
- The legacy Windows DLL byte and source-package evidence is now recorded in [WINDOWS-DLL-PROVENANCE.md](WINDOWS-DLL-PROVENANCE.md). The historical package is still not established as a complete reproducible build from this source branch.
- No ROM, save file, generated game C/C++, compiled game executable, APK, SDK binary, or user-specific path is included in this source branch. The ROM hashes used by the local generator are documented separately in `ROM-CHECKSUMS.md`; the ROM itself remains user-supplied.

## Existing release artifacts

These are historical binaries; the new source branch is not their build commit. Do not treat the hashes as proof of a reproducible build until a clean build is tied to a source commit and its external toolchain manifest.

| Existing release | Asset | SHA-256 | Source relationship |
| --- | --- | --- | --- |
| [`v2.4.2`](https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/releases/tag/v2.4.2) | `Super-Mario-Land-DX-HD-PC-Port-2.4.2-Windows-x64-Portable.zip` | `fab1457b31737999570eb5d88a9f637c819ef956358274260fbebaf2f6453f57` | Historical binary; not rebuilt from this source branch. |
| [`v2.4.2`](https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/releases/tag/v2.4.2) | `Super-Mario-Land-DX-HD-PC-Port-2.4.1-Android-arm64-ROM-free.apk` | `5c36ebe5c0816002eb76e7642326a9ee400b483d4caddd48c667db9b183b29a3` | Historical binary; not rebuilt from this source branch. |


## Additional permission and provenance evidence

Matthew Stanley confirmed in [issue #14](https://github.com/mstan/SuperMarioLand2Recomp/issues/14#issuecomment-8208424070) that his original contributions at the pinned `mstan/gbrecompiled` revision may be modified and redistributed under MIT, and requested inclusion of the complete license text. The response also supplies exact MSYS2 package versions and build-recipe commits for ANGLE, GCC runtimes, zlib, SDL2 and winpthreads. Toruzz stated in [issue #7](https://github.com/toruzz/SuperMarioLandDX/issues/7#issuecomment-8194560738) that his own authored contributions to both DX hacks may be treated as CC0/public-domain-equivalent for this purpose, with attribution appreciated. Neither statement grants rights in Nintendo-owned material. The [DLL inventory](WINDOWS-DLL-PROVENANCE.md) records the source package hashes and component limits.
