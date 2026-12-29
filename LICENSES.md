# Project-owned source licensing (limited scope)

This repository contains components with different ownership and license terms. **This is not a repository-wide MIT license.**

## MIT-licensed scope

The maintainer, edremix, grants the MIT license below for the independently authored portions of the following files, **only to the extent edremix owns or controls the relevant copyright**. The reviewed versions are recorded at commit `b29da04e273009ae60ae6d1621c088128a16c9a5`:

- `launcher/launcher.cpp`
- `launcher/settings_launcher.cpp`
- `launcher/SettingsLauncher.ps1`
- `launcher/game_config.h`
- `source-build/Apply-EngineOverlay.ps1`
- `source-build/Build-Android.ps1`
- `source-build/Build-Recompiler.ps1`
- `source-build/Build-Windows.ps1`
- `source-build/Generate-Project.ps1`
- `source-build/BUILD-SOURCE.md`
- `SOURCE-BUILD.md`
- `tests/ci_fixture.py`
- `tests/launcher_probe.cpp`
- `tests/test_integration.py`

These files are project-specific launcher source, build orchestration, build documentation and local/CI test helpers. References to game names, ROM checksums, third-party APIs, and external dependencies do not grant rights in the referenced material. This notice does not claim copyright in third-party material, existing third-party contributions, or other people's work. Retain all applicable notices.

## Outside the scope of this grant

- Nintendo game code, assets, ROMs, audiovisual material, characters, artwork, logos, trademarks and game-derived output (including generated C/C++ and compiled guest code).
- Toruzz's DX modifications and any other third-party game modifications or graphics.
- Upstream GB Recompiled, mstan and GB-Recomp fork contributions, rbengine, RecompAchievements, rcheevos, cJSON, SDL, ANGLE, GCC, zlib, and other dependencies. Their authors' existing terms and notices remain in effect; unresolved rights are not cleared here.
- Runtime overlays/patches, Android host overlays, achievements/feature integrations, game-specific dispatch metadata, generated-project templates and other files not explicitly listed above remain outside this particular grant pending an individual origin/scope review. Existing separately licensed portions retain their applicable licenses.
- Release packages, historical build artifacts, DLLs, APKs and EXEs as a whole are not relicensed by this notice. No Nintendo or other third-party permission or release approval is implied.

See [provenance and licenses](PROVENANCE-AND-LICENSES.md), [component review](docs/Supply-Chain/LICENSE-REVIEW.md), and the preserved notices under `docs/Licenses/`, `docs/Supply-Chain/Licenses/` and vendored third-party directories. The unresolved upstream-contribution question is tracked in [issue #5](https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/issues/5).

This explicit allowlist does not automatically cover files added or substituted later. Preserve this license notice with the covered portions when copying or distributing them.

## MIT license for the above scope

```text
MIT License

Copyright (c) 2026 edremix

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```
