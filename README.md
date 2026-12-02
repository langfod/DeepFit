# DeepFit

**Dynamic mouths and maws (OStim and SexLab)** - an SKSE plugin for Skyrim SE / AE.

Oral scenes in Skyrim usually play a fixed mouth shape and hope the partner fits it. DeepFit reads the partner's real schlong mesh every frame (its size, bend and shape) and moves the receiver's lips, corners, jaw, tongue, cheeks and throat around it. There are no pre-made shapes and no physics: the plugin drives the head's lip and jaw bones and its face morphs directly from code, so it works the same in every OStim or SexLab animation.

It also gives High Poly Head heads a real inside to their mouths (gums, teeth and a choice of tongues) for human, Argonian and Khajiit men and women.

DeepFit only works on actors in an OStim or SexLab scene, so nobody else costs anything.

> This repository is the plugin's source. Players should download the release from Nexus Mods - it includes the head meshes, maws, DeepFit.esp, head profiles and translations the plugin needs.

## Features

### The mouth
- **Lips and corners** open round the shaft and close onto it: tight on a slim one, stretched on a thick one.
- **Jaw** opens as far as it needs to, using the head's own jaw-open shape plus DeepFit's jaw bones (snouts drop their whole lower jaw).
- **Tongue** lies under the shaft, rises to meet it and licks along it now and then.
- **Cheeks** fill and hollow. The **throat** swells along the shaft as it goes deeper and shows its shape (knots, flares, ridges).
- **Swallows, gags and chokes**, more likely the bigger the partner (TNG size). A deep finish ends with gulps, a choke, spitting or showing it, as set.
- **Eyes and brows** react to depth and to gags, eased smoothly.
- **Teeth** can be hidden for the scene or moved out of the way.
- **Werewolves** open with their own jaw bone.

### DeepFit's maws
- A full mouth inside for High Poly Head human, Argonian and Khajiit heads, men and women, built to each head and rigged to its lips and jaw.
- Seven tongues, ten teeth shapes with seventeen looks, mouth and tongue textures, colours, brightness and wetness.
- NPCs get maws too: pick any NPC's maw in the console (Selected NPC page), set a maw for each race (each Skyrim race starts with one close to its lore), and save maw presets.
- Shown only in scenes, or always.

### Beards
- Beards follow the mouth: moustaches stay on the upper lip, chin beards drop with the jaw, sides follow the corners.
- Solid parts (horns, tusks, barbels, spikes) move as one piece with the skin they grow from.
- Beard parts the game never animates are given their own expression file.
- Shave for the scene, or hide any single beard on any character during scenes.

### Settings
- A full in-game menu (SKSE Menu Framework), grouped by what each setting moves, with help on every slider.
- **Head profiles** (`Data/SKSE/Plugins/DeepFit/Heads/*.ini`): each head type has its own bones and settings. Add a head by copying a profile, with no compiling. DeepFit isn't tied to one head mod: High Poly Head is what it ships for today, and other heads can be added the same way.
- Subtle / Default / Extreme presets for any head, plus your own presets to save and share.
- Language picker: automatic (the game's language), English, or any file in `Data/SKSE/Plugins/DeepFit/Translations` (`en:` / `tr:` line pairs). Chinese is included.

### Integrations (optional, found at run time)
- **Anatomica** - schlong shapes, gags, gulps and finishes.
- **OStrands** - draws drool and cum where DeepFit places the lips (`OStrands_FaceStrand` export).
- **PPA** - DeepFit reads where PPA aims the schlong.
- **TNG** - partner size changes how often gags and chokes happen.
- **SkyrimNet** - `DeepFitNative.MawText` (for `{{ deepfit_maw(actorUUID) }}`) and `DeepFitSN_*` mod events when he gags, chokes, goes deep, swallows and so on.

## Requirements (to play)

- Skyrim SE 1.5.97, AE 1.6.x or 1.7.x (not VR)
- SKSE
- High Poly Head
- Mu Facial Expression Extended (MFEE) - DeepFit sends its mouth, throat and beard morphs through it
- OStim Standalone or SexLab
- TNG or SOS
- SKSE Menu Framework (for the in-game menu)

## Building

Requirements:
- Windows with Visual Studio 2022 or newer (MSVC, C++23)
- CMake 3.25 or newer and Ninja (both ship with Visual Studio)
- [vcpkg](https://github.com/microsoft/vcpkg), with the `VCPKG_ROOT` environment variable pointing at it

From a "x64 Native Tools" prompt (or run `build.cmd`):

```
cmake -S . --preset=release-msvc --fresh
cmake --build --preset release-msvc
```

CommonLibSSE-NG (v17.0.0) and its commonlib-shared dependency are built from the overlay ports in `vcpkg-ports/` (SE + AE, no VR); vcpkg fetches spdlog, DirectXTK, DirectXMath and rapidcsv. Dependencies are built into `build/vcpkg_installed` with the static `skyrim-x64-windows-release` triplet in `cmake/triplets`. SKSE Menu Framework's header is in extern/SKSEMenuFramework.

One DLL covers Skyrim SE 1.5.97, AE 1.6.x and 1.7.x (1.7.99+ uses the new Address Library format). VR is not built. Output: `DeepFit.dll` under `build/release-msvc/`.

## Source layout

| File | What it does |
|---|---|
| `src/main.cpp` | SKSE entry point, logging, plugin load |
| `src/DeepFit.cpp` / `.h` | Everything that runs in game: reading the partner's mesh, fitting the mouth bones and morphs, throat, tongue, gags and finishes, beards, maws (player, NPCs, races), SkyrimNet events |
| `src/Heads.cpp` / `.h` | Head profiles (`Heads/*.ini`): races, meshes, bones and per-head settings |
| `src/Config.cpp` / `.h` | Settings: `DeepFit.ini`, the women's set, head profile files, defaults |
| `src/Menu.cpp` / `.h` | The SKSE Menu Framework pages and translations |

## Debugging

Set `DebugLog = 1` in `DeepFit.ini`. DeepFit then writes what it found and did to `My Games/Skyrim Special Edition/SKSE/DeepFit.log` - include it with bug reports.

## Credits and sources

- Built on [CommonLibSSE-NG](https://github.com/alandtse/CommonLibSSE-NG) (alandtse, with spdlog) and the SKSE Menu Framework's header (`extern/SKSEMenuFramework`, unmodified).
- High Poly Head, Mu Facial Expression Extended, OStim, SexLab, OStrands, SkyrimNet, PPA, TNG and Anatomica belong to their authors. DeepFit calls them at run time and includes none of their code.
- The Nexus release's assets: High Poly Head meshes edited with DeepFit's mouth bones, DeepFit's own maws and textures, an optional modified OStrands build (GPL-3.0, by LeonVanWinkle (Saint), with contributions from crajjjj and Keevan2374) and an optional sound pack ([LecheryAmoreVA](https://lecheryamoreva.itch.io/nsfw-free-voice-pack-85-mins), [MonsterBox](https://monsterboxgames.itch.io/royalty-free-hentai-sfx-pack)).

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for every project, its source and its licence.

## Licence

DeepFit's source code is licensed under the [GNU General Public License v3.0](LICENSE). Third-party code and assets keep their own licences (see above).
