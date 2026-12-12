# Historical 2.3.2 integration report

This report records the earlier launcher-only work. Its achievement-related limitations are superseded by ACHIEVEMENTS.md in the 2.4.0 candidate.

# RecompLauncher integration report

## What I added

Format-1 manifest with Easy Setup, project-verified DX ROM checksums, windowless verified ROM import, retained-copy reuse after updates, window/aspect/language settings, save/checkpoint/recovery backup paths, logs and an Open User Data action. Optional --game and --data-dir modes reuse the launcher's existing SHA-256 validation and defaults. RECOMPLAUNCHER_DATA has priority; the child uses that working directory so ImGui's relative file stays with the data.

One ROM-free Windows x64 portable ZIP per game, with the manifest beside Launch.exe. package.py always includes it and preserves dependency notices. The README badge uses the upstream theme-aware HTML and links to the homepage because neither repository was in the downloaded catalog. No gameplay, graphics, save formats or native runtime binaries were changed. Android ROM-containing APKs are not distributed or advertised as supported.

## What I checked, and how

- Read ADD-SUPPORT.md, the complete DEVELOPERS.md, SETUP-INPUTS.md, ANDROID.md and the JSON schema. Both repositories are public, active, with no prior RecompLauncher PRs or existing manifest.
- Both profiles pass the downloaded upstream Draft-7 JSON schema using Python jsonschema. Rebuilt both Windows launchers with the cached LLVM-MinGW compiler and linked Windows libraries.
- Both real-ROM portable archives passed isolated setup tests: exact-ROM acceptance, wrong ROM refusal, retained copy with source removed, repeated setup without replacement, simulated interrupted-copy recovery, preserved settings, environment/data precedence, UTF-8/space-containing ROM filenames, and --check.
- A separate child fixture verified the exact ROM/assets/state environment, portable child working directory, waiting/exit behavior and the baseline launcher invocation without new arguments. It replaces the game executable only inside isolated test folders, never in the distributed ZIP.
- ZIPs have top-level manifests, expected runtime executables/DLLs, no installer, ROM, save or recompdata folder. Inspected full archive members for the exact private ROM byte sequences; neither archive contains either ROM. Included notices are retained.
- Runtime paths traced: gb_host_paths.c, runtime_preferences_path, sdl_get_persistent_path, game preferences/language helpers, cheat paths and save_transfer.cpp all use GBRECOMP_STATE_DIR. ImGui's remaining relative imgui.ini is redirected by the child working directory in opt-in data mode. The normal launcher keeps its original working directory/data behavior.
- Searched the launcher, shared game features and runtime for updater/check/download/self-patch paths. There is no self-updater or update-check network path to disable; existing local BPS game-enhancement handling does not replace the application.
- Dump size and CRC32 were computed only after matching the existing project-documented SHA-256. ROM-CHECKSUMS.md records this provenance; these are project DX identities, not invented retail No-Intro/Redump entries.
- Windows GitHub CI passed for both games: official-schema validation, MSVC launcher/probe compilation and all synthetic launch-contract tests. The initial CI run found a missing explicit user32.lib link, which was corrected. Passing runs: https://github.com/edremix/Super-Mario-Land-DX-HD-PC-Port/actions/runs/48902336634 and https://github.com/edremix/Super-Mario-Land-2-DX-HD-PC-Port/actions/runs/48902333967. CI contains no game ROMs and does not prove graphical gameplay.

Graphical verification is incomplete: the first game's real startup through Launch.exe timed out without a usable game window or debug reply. A direct native startup attempt reached SDL initialization but did not prove rendering. The captured RecompLauncher UI did not reliably match its selected window, so no UI input was performed. Neither a real-game baseline without new arguments nor launcher-page setting application is claimed as passed. Real gameplay for the second game, RecompLauncher Developer-tab/setup/Play, Linux, macOS, Proton, Steam Deck and Android were not verified in this session. Contract tests use a fixture and cannot prove playability. The draft integration should receive a graphical smoke test before publishing 2.3.2.

## Things that would make the recomp better

- Zipped GB/GBC ROM inputs (medium): currently select an uncompressed matching ROM; ZIP reading would avoid manual extraction.
- Native Linux/macOS builds (large): currently Windows only; Steam Deck/Proton behavior is untested.
- ROM-free Android import/distribution and save-door support (medium/large): current local APKs contain ROMs and cannot be published; Android cloud saving is not declared.
- Controller-only setup, save pickers and quit verification (medium): SDL2 remapping exists, but an end-to-end couch/controller flow is not proven. SDL3 input migration is a separate medium change.
- RECOMPLAUNCHER_MODE/PAD integration (small): explicit Big Picture startup and controller-specific prompts are not implemented.
- portable.txt marker (small): --data-dir and RECOMPLAUNCHER_DATA support one portable data folder, but the marker itself is not recognized.
- Commented settings/defaults for every option (small/medium): human-readable INI files exist; complete user-facing comments and exposure of every runtime option remain incomplete.
- Rotating log history (small): Game.log keeps the latest run, not several sessions.
- Recomp Achievements (medium/large): absent; achievements, Beaten/Mastered progress and leaderboards require a separate integration: https://github.com/elripalda/RecompAchievements. RetroAchievements is not declared.
- Full playthrough/static-path coverage (large): existing experimental runtime limitations remain; this integration does not certify complete game compatibility.

## Uncertainties

Rendering/startup and actual RecompLauncher UI behavior remain unverified, as above. Catalog registration is not automatic for a repository that is not listed yet; submit each repository after a portable release is public. Existing attribution/licensing uncertainties from the project remain unchanged; no new license clearance is asserted. Public releases remain unchanged while this integration is in draft review.

## Make it yours on RecompLauncher

A free developer account at https://recomplauncher.com/dev (sign in with GitHub) lets you claim each recomp. Once approved, the page has the Verified developer badge; you can edit its page and artwork, see stats, read player reports with logs, and get new releases to players faster. Submit an unlisted project at https://recomplauncher.com/submit?platform=pc.
