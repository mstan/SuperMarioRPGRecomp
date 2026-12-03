cmake_minimum_required(VERSION 3.20)
project(SuperMarioRPGSNESRecomp LANGUAGES C CXX)
set(SNESRECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/snesrecomp" CACHE PATH "snesrecomp checkout")
set(RECOMP_UI_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/recomp-ui" CACHE PATH "recomp-ui checkout")
include("${SNESRECOMP_ROOT}/cmake/SnesGame.cmake")
snesrecomp_add_game(SuperMarioRPGSNESRecomp TIER2
    SOURCES src/main.c src/smrpg_runtime.c src/smrpg_renderer.c
        src/mods/smrpg_widescreen_plugin.c src/mods/smrpg_coverage_plugin.c)
include(CTest)
if(BUILD_TESTING)
    add_executable(smrpg_renderer_test tests/renderer_test.c)
    target_include_directories(smrpg_renderer_test PRIVATE src ${SNESRECOMP_RUNNER_INCLUDE_DIRS})
    add_test(NAME smrpg_renderer COMMAND smrpg_renderer_test)
endif()
