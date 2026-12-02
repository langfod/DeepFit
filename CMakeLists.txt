cmake_minimum_required(VERSION 3.25)

project(
    DeepFit
    VERSION 1.3.0
    DESCRIPTION "Fits the mouth (lips, jaw, tongue, throat) to the partner in oral scenes"
    LANGUAGES CXX
)



# Define BUILD_ROOT for external dependency builds shared across all presets
# Use the top-level build directory to ensure external deps are built once and reused
set(BUILD_ROOT "${CMAKE_SOURCE_DIR}/build")

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(CompilerFlags)

find_package(CommonLibSSE CONFIG REQUIRED)


include_directories(${CMAKE_SOURCE_DIR}/extern/SKSEMenuFramework)
include_directories(${CMAKE_SOURCE_DIR}/src)

# Address Library-based NG build: one DLL for SE 1.5.97, AE 1.6.x and 1.7.x (VR is not built)
add_commonlibsse_plugin(
    ${PROJECT_NAME}
    NAME ${PROJECT_NAME}
    AUTHOR "riotguards"
    VERSION ${PROJECT_VERSION}
    USE_ADDRESS_LIBRARY
    MINIMUM_SKSE_VERSION "2.0.1.04"
    SOURCES
    src/main.cpp
    src/Config.cpp
    src/DeepFit.cpp
    src/Heads.cpp
    src/Menu.cpp
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_precompile_headers(${PROJECT_NAME} PRIVATE src/pch.h)
target_compile_definitions(${PROJECT_NAME} PRIVATE NOMINMAX SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_TRACE)
enable_lto_for_target(${PROJECT_NAME})
enable_release_pdb_for_target(${PROJECT_NAME})

target_link_libraries(${PROJECT_NAME} PRIVATE CommonLibSSE::CommonLibSSE)


set(dist_folder "${CMAKE_SOURCE_DIR}/dist/${PROJECT_NAME}_${PROJECT_VERSION}")
add_custom_command(
    TARGET "${PROJECT_NAME}"
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${dist_folder}/SKSE/Plugins"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:${PROJECT_NAME}>" "${dist_folder}/SKSE/Plugins/$<TARGET_FILE_NAME:${PROJECT_NAME}>"
    # only copy pdb if exists
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_PDB_FILE:${PROJECT_NAME}>" "${dist_folder}/SKSE/Plugins/$<TARGET_PDB_FILE_NAME:${PROJECT_NAME}>"
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/mod/SKSE/Plugins" "${dist_folder}/SKSE/Plugins"
)