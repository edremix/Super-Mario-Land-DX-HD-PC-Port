# License review - Release 2.2

## Confirmed notices

The copied SDL2, Dear ImGui, rbengine, zlib and LLVM/MinGW notices identify the corresponding license terms. Original notice texts are retained in Licenses/. Inno Setup and available Android NDK notices are included as well. components.json records provenance and exact known revisions; binary hashes are in binary-inventory.json.

## Unresolved information

- Original upstream arcanite24/gb-recompiled currently identifies the MIT license; its unmodified notice is included as GB-Recompiled-Upstream-MIT.txt. The used mstan development-fork checkout still has no project-wide license file. Terms covering all fork-specific additions are not independently established. The upstream MIT notice is not presented as a blanket license for every fork modification.
  Sources: https://github.com/arcanite24/gb-recompiled and https://github.com/mstan/gbrecompiled
- The upstream Windows graphics bundle supplies ANGLE/GCC/shared-zlib DLLs but does not identify all their exact source/toolchain revisions. General upstream license copies and the recorded bundle metadata are preserved; exact-source reconstruction for those prebuilt DLLs remains incomplete.
- Nintendo ROMs, game-derived generated code and user-supplied cover artwork retain separate authorship. No public distribution permission for that content is established here. A ROM-free installer omits the raw ROM but is not asserted to remove every licensing question about the generated executable or cover artwork.

This is a factual provenance/notice audit, not a blanket clearance for public redistribution. The unresolved upstream license and legacy binary provenance entries remain visible rather than being marked complete. No third party has been contacted or granted permission on the user's behalf.
