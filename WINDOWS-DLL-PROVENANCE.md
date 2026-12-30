# Windows DLL provenance and rights evidence

This inventory documents the local SML DX and SML2 candidate packages reviewed for the source-build chain. It is an evidence record, not a reproducible build attestation for the complete historical package.

## Byte hashes and origin evidence

| DLL | SHA-256 | Evidence and limits |
| --- | --- | --- |
| `SDL2.dll` | `53e8fa7e9ed43c30bd650c39396f0d9d2067d2fff0b926c9433b75202592e4aa` | Byte-matches SDL2 2.32.10 x64 runtime. Local SDL archive SHA-256 `f15cff5fca62ec9381a016ef1d42a95c638cd72d2f226ba5781c76fe43dbd1ac` matches the official release asset. MSYS2 recipe: [SDL2 2.32.10-1](https://github.com/msys2/MINGW-packages/blob/6638e49bbc69688c653aef20f10bc6a038e8942c/mingw-w64-SDL2/PKGBUILD). |
| `libc++.dll` | `a0f7544c848fd671657423163220de50c2cd3ade55344a30846679759a795d0e` | Exact match in LLVM-MinGW `20261104-ucrt-x86_64`; local archive SHA-256 `552191b5754c49a5a20723276a6fc56541ea1922c4c50b7b669022333fc1b40f` matches the official release asset. Apache-2.0 WITH LLVM-exception. |
| `libunwind.dll` | `609c7eec28fb7e53c49b6d9affd5c0332c2997824a1eb8ba064dbaf2013140c4` | Exact match in the same LLVM-MinGW archive. |
| `libwinpthread-1.dll` (SML DX) | `81d1bd9bffa48b5647d2bc47febecfdc18a4788da78c2047e3b581865cb87172` | Exact match in LLVM-MinGW archive. |
| `libwinpthread-1.dll` (SML2) | `b0d84f7b6346cf835ef19ecc95991cdaa6272bb8ad6fee43f446c07aa97fcbd9` | Exact match in local upstream SML2 Windows ZIP; archive SHA-256 `e1cdf3b1cd643b310e0fc1f144b57485830b8c066524b7c0e2caf8bd5ad80a6d` matches published v0.2.0 asset digest. MSYS2 recipe: [libwinpthread 13.0.0.r354.g40ab95d18-1](https://github.com/msys2/MINGW-packages/blob/108ebbd1dbb6b791df3757b3236c54ca2e698cc7/mingw-w64-winpthreads/PKGBUILD). |
| `libEGL.dll` | `da93c851b7e2e1614787dcd59bcebb61126e3905fa8e196ba57de44811ce251b` | Byte-matches upstream SML2 v0.2.0 ZIP. ANGLE 2.1.25748; embedded prefix resolves to [commit `890b5d8fa2988e3719e0d80421bf3e927db9cd5c`](https://github.com/google/angle/commit/890b5d8fa2988e3719e0d80421bf3e927db9cd5c). MSYS2 recipe: [ANGLE 2.1.r25748.890b5d8f-3](https://github.com/msys2/MINGW-packages/blob/82bcf47d0ae2621e1cd00fb82c8ee5db02b91955/mingw-w64-angleproject/PKGBUILD). BSD-3-Clause. |
| `libGLESv2.dll` | `50ec0a8e4b060fa3a965bf922dd244752122c794bff2b0a851a5f4780e254add` | Same archive, ANGLE commit, recipe and BSD-3-Clause notice as `libEGL.dll`. |
| `libgcc_s_seh-1.dll` | `54549c2946c3ccee5d8bd3680fd351539c30018acedea64568e474c40d0900db` | Byte-matches upstream SML2 v0.2.0 ZIP; embedded metadata says MSYS2 GCC 15.2.0 Rev9. MSYS2 recipe: [gcc-libs 15.2.0-9](https://github.com/msys2/MINGW-packages/blob/bd78bcbcbdb7b6bdcc7a210c646ce9ef49eb7c65/mingw-w64-gcc/PKGBUILD). GPLv3 and GCC Runtime Library Exception. |
| `libstdc++-6.dll` | `dc352127b8f399f95536d75745fcbc76c5b498d44d8fc55469fba1d8abac1823` | Byte-matches same ZIP; metadata says GCC 15.2.0. Same recipe and license family as `libgcc_s_seh-1.dll`. |
| `zlib1.dll` | `cb7ab3788d10940df874acd97b1821bbb5ee4a91f3eec11982bb5bf7a3c96443` | Byte-matches upstream SML2 v0.2.0 ZIP; metadata says zlib 1.3.1 / MSYS2 GCC 13.2.0 Rev3. MSYS2 recipe: [zlib 1.3.1-1](https://github.com/msys2/MINGW-packages/blob/e0c02d4c9b95c912d200cf73f11d4b79bd20801a/mingw-w64-zlib/PKGBUILD). zlib license. |

Matthew Stanley's [reply in issue #14](https://github.com/mstan/SuperMarioLand2Recomp/issues/14#issuecomment-8208424070) supplies the MSYS2 package versions and recipe commits. He reports checking the seven DLLs from his published Windows archive byte-for-byte against the original MSYS2 package archives and matching their `.BUILDINFO` hashes. This is maintainer-provided build provenance plus the local archive/hash checks; it is not an attestation that the old ports' entire package is reproducible from this source branch.

## Rights and notices

- Stanley confirmed MIT redistribution rights for his original contributions to the pinned `gbrecompiled` revision. The full text is in [`LICENSES/Matthew-Stanley-MIT.txt`](LICENSES/Matthew-Stanley-MIT.txt).
- Toruzz said his own contributions to both DX hacks may be treated as CC0/public-domain-equivalent for this purpose, with attribution appreciated: [author reply](https://github.com/toruzz/SuperMarioLandDX/issues/7#issuecomment-8194560738). This concerns only material he owns or controls.
- Those statements do not grant rights to Nintendo-owned game content, generated game-specific output, artwork, or marks. They are not overall legal clearance for distribution.
- Preserve applicable SDL2, LLVM-MinGW, ANGLE, GCC, MinGW-w64 and zlib notices with any binary redistribution.
