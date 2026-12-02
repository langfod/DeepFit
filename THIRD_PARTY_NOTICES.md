# Third-party notices

DeepFit's own source code (everything in `src/`) is licensed under the GNU General Public License v3.0 - see `LICENSE`.

DeepFit is built with, or works alongside, the projects below. Each belongs to its authors and keeps its own licence.

## Used to build the plugin

| Project | Used for | Source | Licence |
|---|---|---|---|
| CommonLibSSE-NG (alandtse) | Skyrim SE / AE reverse-engineered library the plugin is built on - one DLL for 1.5.97, 1.6.x and 1.7.x (built by vcpkg from the overlay port in `vcpkg-ports/commonlibsse-ng`, tag v17.0.0, not stored in this repository) | https://github.com/alandtse/CommonLibSSE-NG | GPL-3.0-or-later with its modding and linking exceptions (see its repository); statically linked, which DeepFit's GPL-3.0 licence allows |
| spdlog, commonlib-shared, DirectXMath, DirectXTK, rapidcsv, MinHook (hde64 decoder) | Logging and support libraries pulled in by CommonLibSSE-NG's build | https://github.com/gabime/spdlog, https://github.com/libxse/commonlib-shared and the CommonLibSSE-NG repository | MIT / see each project |
| SKSE Menu Framework | The in-game menu. Its public header is included in `extern/SKSEMenuFramework` so the plugin can call the framework's DLL at run time | Nexus Mods (SKSE Menu Framework) and its author's GitHub | See the author's page - the header is unmodified |

## Called at run time (not included, not modified)

DeepFit looks for these when the game runs and uses them if they are installed. None of their code is in this repository.

- SKSE
- Mu Facial Expression Extended (MFEE) - DeepFit sends its morphs through MFEE's Papyrus functions
- OStim Standalone / SexLab - DeepFit reads which actors are in a scene
- Anatomica - schlong shapes, gags, gulps and finishes (its SKSE plugin's exports)
- OStrands - `OStrands_FaceStrand` export, to draw drool and cum at the lips
- PPA, TNG, SkyrimNet, RaceMenu

## In the Nexus release (not in this repository)

The Nexus download also contains game assets. Their sources and permissions are listed on the Nexus page and in the release's readme:

- **High Poly Head head meshes**, edited to add DeepFit's mouth bones (High Poly Head by its author - used with the permissions on its Nexus page).
- **DeepFit's maws** (mouth inside, gums, teeth, tongues) and their textures - made for DeepFit.
- **Optional OStrands build** - a modified OStrands by LeonVanWinkle (Saint), with contributions from crajjjj and Keevan2374. GPL-3.0; its licence, notice and source link ship with it.
- **Optional sound pack** - gags from "NSFW Free Voice Pack" by LecheryAmoreVA (https://lecheryamoreva.itch.io/nsfw-free-voice-pack-85-mins), knot sounds from "Royalty Free Hentai SFX Pack" by MonsterBox (https://monsterboxgames.itch.io/royalty-free-hentai-sfx-pack). Used under their creators' free-use terms.
