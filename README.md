# Metagame Progression Service

A C++17 backend system simulating the core metagame features found in online multiplayer games: match history tracking, XP-based player progression, reward unlocks, and ranked leaderboards.

Built as a focused demonstration of modern C++ system design: clean class boundaries, STL-idiomatic code, JSON persistence, and a full unit test suite.

---

## Features

- **Player model**: persistent state: XP, level, wins/losses/draws, derived win rate
- **Match history**: stores match records, queries by player, sorted via caller-supplied comparator
- **Progression system**: configurable XP curve, automatic level-up detection, reward unlocks
- **Progression rules**: XP constants and result-to-XP mapping isolated in a dedicated module
- **Leaderboard**: sort by XP, win rate, total games, or name; filter by minimum games played
- **Persistence**: JSON serialization via `toJson`/`fromJson` on all domain types; file I/O via `FileSystemUtils`
- **Unit tests**: tests across all subsystems (Catch2)

---

## Architecture

```
include/
  Player.h               - Player data model + serialization + factory
  Match.h                - Match + MatchEntry data model, serialization, sort comparators
  ProgressionRules.h     - XP constants and xpForResult() free function
  ProgressionSystem.h    - Levelling logic, reward registry (pure logic, no side effects)
  MatchHistoryManager.h  - Match store: add, query, JSON serialization
  Leaderboard.h          - Ranking and filtering views over a player roster
  FileSystemUtils.h      - readJsonFile / writeJsonFile free functions

src/
  *.cpp                  - Implementations
  main.cpp               - CLI simulation demo

tests/
  test_player.cpp
  test_progression.cpp
  test_leaderboard.cpp
  test_match_history.cpp
  test_filesystem_utils.cpp
```

---

## Build

**Requirements:** CMake ≥ 3.16, a C++17-capable compiler (GCC 9+, Clang 10+, MSVC 2019+), internet access for first build (FetchContent downloads nlohmann/json and Catch2).

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### Run the demo

```bash
./build/metagame                    # Linux / macOS
.\build\Release\metagame.exe        # Windows
```

### Run tests

```bash
cd build && ctest --output-on-failure
```

---

## Dependencies

| Library | Purpose | How included |
|---|---|---|
| [nlohmann/json](https://github.com/nlohmann/json) v3.11.3 | JSON serialization | FetchContent |
| [Catch2](https://github.com/catchorg/Catch2) v3.5.2 | Unit testing | FetchContent |

---

## Known limitations and future work

- `simulateMatch` in `main.cpp` is a monolithic function, that performs severeal operations with side effects. It needs to be split and improved.
- Concurrent match ingestion using a thread-safe queue
- `now()` in `main.cpp` should move to a `TimeUtils` module
- Match schedule in `main.cpp` uses raw player indices. Replace with named constants for readability
- `FileSystemUtils` could be extended into a `MatchHistorySerializer` class to support swappable storage backends (JSON, SQLite, binary)
- REST API layer (via [cpp-httplib](https://github.com/yhirose/cpp-httplib)) to expose match history and leaderboards as a real service
- SQLite persistence backend as an alternative to flat JSON
- Randomised match stats in the demo simulation (currently hardcoded)
