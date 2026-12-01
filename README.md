DeepFit

Dynamic mouths and maws for High Poly Head (OStim and SexLab) - an SKSE plugin for Skyrim SE / AE.

Oral scenes in Skyrim usually play a fixed mouth shape and hope the partner fits it. DeepFit reads the partner's real schlong mesh every frame (its size, bend and shape) and moves the receiver's lips, corners, jaw, tongue, cheeks and throat around it. There are no pre-made shapes and no physics: the plugin drives the head's lip and jaw bones and its face morphs directly from code, so it works the same in every OStim or SexLab animation.

It also gives High Poly Head heads a real inside to their mouths (gums, teeth and a choice of tongues) for human, Argonian and Khajiit men and women.

DeepFit only works on actors in an OStim or SexLab scene, so nobody else costs anything.

This repository is the plugin's source. Players should download the release from Nexus Mods - it includes the head meshes, maws, DeepFit.esp, head profiles and translations the plugin needs.

Features
The mouth
Lips and corners open round the shaft and close onto it: tight on a slim one, stretched on a thick one.
Jaw opens as far as it needs to, using the head's own jaw-open shape plus DeepFit's jaw bones (snouts drop their whole lower jaw).
Tongue lies under the shaft, rises to meet it and licks along it now and then.
Cheeks fill and hollow. The throat swells along the shaft as it goes deeper and shows its shape (knots, flares, ridges).
Swallows, gags and chokes, more likely the bigger the partner (TNG size). A deep finish ends with gulps, a choke, spitting or showing it, as set.
Eyes and brows react to depth and to gags, eased smoothly.
Teeth can be hidden for the scene or moved out of the way.
Werewolves open with their own jaw bone.
DeepFit's maws
A full mouth inside for High Poly Head human, Argonian and Khajiit heads, men and women, built to each head and rigged to its lips and jaw.
Seven tongues, ten teeth shapes with seventeen looks, mouth and tongue textures, colours, brightness and wetness.
NPCs get maws too: pick any NPC's maw in the console (Selected NPC page), set a maw for each race (each Skyrim race starts with one close to its lore), and save maw presets.
Shown only in scenes, or always.
Beards
Beards follow the mouth: moustaches stay on the upper lip, chin beards drop with the jaw, sides follow the corners.
Solid parts (horns, tusks, barbels, spikes) move as one piece with the skin they grow from.
Beard parts the game never animates are given their own expression file.
Shave for the scene, or hide any single beard on any character during scenes.
Settings
A full in-game menu (SKSE Menu Framework), grouped by what each setting moves, with help on every slider.
Head profiles (Data/SKSE/Plugins/DeepFit/Heads/*.ini): each head type has its own bones and settings. Add a head by copying a profile, with no compiling.
Subtle / Default / Extreme presets for any head, plus your own presets to save and share.
Language picker: automatic (the game's language), English, or any file in Data/SKSE/Plugins/DeepFit/Translations (en: / tr: line pairs). Chinese is included.
Integrations (optional, found at run time)
Anatomica - schlong shapes, gags, gulps and finishes.
OStrands - draws drool and cum where DeepFit places the lips (OStrands_FaceStrand export).
PPA - DeepFit reads where PPA aims the schlong.
TNG - partner size changes how often gags and chokes happen.
SkyrimNet - DeepFitNative.MawText (for {{ deepfit_maw(actorUUID) }}) and DeepFitSN_* mod events when he gags, chokes, goes deep, swallows and so on.
Requirements (to play)
Skyrim SE 1.5.97 or AE (not VR)
SKSE
High Poly Head
Mu Facial Expression Extended (MFEE) - DeepFit sends its mouth, throat and beard morphs through it
OStim Standalone or SexLab
TNG or SOS
SKSE Menu Framework (for the in-game menu)
Building

Requirements:

Windows with Visual Studio 2022 (MSVC, C++23)
xmake 3.0.0 or newer

CommonLibSSE-NG (v17.0.0) is a git submodule in extern/CommonLibSSE-NG (clone with --recurse-submodules, or run git submodule update --init); xmake fetches its other dependencies (commonlib-shared, spdlog, DirectXMath) itself. SKSE Menu Framework's header is in extern/SKSEMenuFramework.

xmake f -m releasedbg
xmake

The plugin is built for SE and AE (VR off). Output: DeepFit.dll and DeepFit.pdb under build/.

Source layout
File	What it does
src/main.cpp	SKSE entry point, logging, plugin load
src/DeepFit.cpp / .h	Everything that runs in game: reading the partner's mesh, fitting the mouth bones and morphs, throat, tongue, gags and finishes, beards, maws (player, NPCs, races), SkyrimNet events
src/Heads.cpp / .h	Head profiles (Heads/*.ini): races, meshes, bones and per-head settings
src/Config.cpp / .h	Settings: DeepFit.ini, the women's set, head profile files, defaults
src/Menu.cpp / .h	The SKSE Menu Framework pages and translations
Debugging

Set DebugLog = 1 in DeepFit.ini. DeepFit then writes what it found and did to My Games/Skyrim Special Edition/SKSE/DeepFit.log - include it with bug reports.

Credits
Built on CommonLibSSE-NG and the SKSE Menu Framework.
High Poly Head, Mu Facial Expression Extended, OStim, SexLab, OStrands, SkyrimNet, PPA, TNG and Anatomica belong to their authors - DeepFit works alongside them.
Licence

GPL-3.0.
