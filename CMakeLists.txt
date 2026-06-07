cmake_minimum_required(VERSION 3.16)
project(metagame VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings — treat your code seriously
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# ── Dependencies ─────────────────────────────────────────────────────────────

include(FetchContent)

# nlohmann/json — single-header JSON serialization
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/include.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

# Catch2 — unit testing framework
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.5.2
)
FetchContent_MakeAvailable(Catch2)

# ── Library target ────────────────────────────────────────────────────────────

add_library(metagame_lib
    src/Player.cpp
    src/Match.cpp
    src/MatchHistoryManager.cpp
    src/ProgressionSystem.cpp
    src/ProgressionRules.cpp
    src/Leaderboard.cpp
    src/FileSystemUtils.cpp
)

target_include_directories(metagame_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${nlohmann_json_SOURCE_DIR}/single_include
)

# ── Executable ────────────────────────────────────────────────────────────────

add_executable(metagame src/main.cpp)
target_link_libraries(metagame PRIVATE metagame_lib)

# ── Tests ─────────────────────────────────────────────────────────────────────

enable_testing()

add_executable(metagame_tests
    tests/test_player.cpp
    tests/test_progression.cpp
    tests/test_leaderboard.cpp
    tests/test_match_history.cpp
    tests/test_file_system_utils.cpp
)

target_link_libraries(metagame_tests
    PRIVATE
        metagame_lib
        Catch2::Catch2WithMain
)

include(CTest)
include(Catch)
catch_discover_tests(metagame_tests)
