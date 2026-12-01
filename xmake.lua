-- DeepFit: code-driven SMP-Head lip / nose / throat bones for oral scenes
set_xmakever("3.0.0")

set_project("DeepFit")
set_version("1.2.0")
set_license("GPL-3.0")
set_languages("c++23")
set_warnings("allextra")
set_encodings("utf-8")

add_rules("mode.debug", "mode.releasedbg")

-- CommonLibSSE-NG is a git submodule (extern/CommonLibSSE-NG); it pulls in commonlib-shared,
-- spdlog and DirectXMath itself. SE + AE only, so the VR-only dependencies are never fetched.
set_config("skyrim_vr", false)
includes("extern/CommonLibSSE-NG")

target("DeepFit")
    add_deps("commonlibsse-ng")
    add_rules("commonlibsse-ng.plugin", {
        name = "DeepFit",
        author = "Nick",
        description = "Drives the SMP Head lip/nose/throat bones from the partner's schlong mesh (no physics)"
    })
    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_defines("NOMINMAX")
    add_includedirs("src")
    add_includedirs("extern/SKSEMenuFramework")
    set_pcxxheader("src/pch.h")
