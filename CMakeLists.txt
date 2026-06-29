cmake_minimum_required(VERSION 3.16)
project(metagame VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# needed to apply warning as error only to this project code, and not external libraries
if(MSVC)
    set(PROJECT_WARNING_FLAGS /W4 /WX)
else()
    set(PROJECT_WARNING_FLAGS -Wall -Wextra -Wpedantic -Werror)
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

find_package(Threads REQUIRED)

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

target_link_libraries(metagame_lib
    PUBLIC
        Threads::Threads
)

# ── Executable ────────────────────────────────────────────────────────────────

add_executable(metagame src/main.cpp)
target_link_libraries(metagame 
    PRIVATE 
        metagame_lib)

# ── Tests ─────────────────────────────────────────────────────────────────────

enable_testing()

add_executable(metagame_tests
    tests/test_player.cpp
    tests/test_progression.cpp
    tests/test_leaderboard.cpp
    tests/test_match_history.cpp
    tests/test_file_system_utils.cpp
    tests/test_match_history_concurrency.cpp
)

target_link_libraries(metagame_tests
    PRIVATE
        metagame_lib
        Catch2::Catch2WithMain
        Threads::Threads
)

target_compile_options(metagame_lib PRIVATE ${PROJECT_WARNING_FLAGS})
target_compile_options(metagame PRIVATE ${PROJECT_WARNING_FLAGS})
target_compile_options(metagame_tests PRIVATE ${PROJECT_WARNING_FLAGS})

include(CTest)
include(Catch)
catch_discover_tests(metagame_tests)
