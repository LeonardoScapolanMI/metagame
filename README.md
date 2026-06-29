# Metagame Progression Service

A C++17 backend system simulating the core metagame features found in online multiplayer games: match history tracking, XP-based player progression, reward unlocks, and ranked leaderboards.

Built as a focused demonstration of modern C++ system design: clean class boundaries, STL-idiomatic code, JSON persistence, thread-safe concurrent access, and a full unit test suite.

---

## Features

- **Player model**: persistent state: XP, level, wins/losses/draws, derived win rate
- **Match history**: thread-safe match store, queries by player, sorted via caller-supplied comparator
- **Progression system**: configurable XP curve, automatic level-up detection, reward unlocks
- **Progression rules**: XP constants and result-to-XP mapping isolated in a dedicated module
- **Leaderboard**: sort by XP, win rate, total games, or name; filter by minimum games played
- **Persistence**: JSON serialization via `toJson`/`fromJson` on all domain types; file I/O via `FileSystemUtils`
- **Concurrency**: `MatchHistoryManager` supports concurrent reads and writes via `std::shared_mutex`, verified by multi-threaded unit tests
- **Unit tests**: tests across all subsystems (Catch2), including dedicated concurrency tests

---

## Architecture

```
include/
  Player.h               - Player data model + serialization + factory
  Match.h                - Match + MatchEntry data model, serialization, sort comparators
  ProgressionRules.h     - XP constants and xpForResult() free function
  ProgressionSystem.h    - Levelling logic, reward registry (pure logic, no side effects)
  MatchHistoryManager.h  - Thread-safe match store: add, query, JSON serialization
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
  test_match_history_concurrency.cpp
```

---

## Thread safety

`MatchHistoryManager` is the one component in this codebase designed to be shared and accessed concurrently, so it is built around `std::shared_mutex`: multiple threads may read at once (`std::shared_lock`), while writes (`addMatch`, `clear`) take an exclusive lock (`std::unique_lock`). Correctness is exercised directly by `test_match_history_concurrency.cpp`, which spins up real threads to check for lost writes, duplicate races, and crashes under mixed concurrent read/write load.

Making the class thread-safe changed its public contract in two ways worth calling out explicitly, since both are common, easy-to-miss pitfalls when retrofitting thread safety onto a previously single-threaded class:

- **Reads return copies, not references or pointers.** Earlier versions of `matchesForPlayer` and `findById` returned `const Match*`/pointers into the internal vector. Under concurrent access this is unsafe: a pointer handed to a caller can be invalidated the moment another thread calls `addMatch` and the internal `std::vector` reallocates, even if the read lock has already been released. Returning `std::vector<Match>` and `std::optional<Match>` by value trades a small copy cost for a safety guarantee that holds regardless of what the caller does with the result afterward.
- **`noexcept` was removed from the read methods.** Acquiring a lock (`std::shared_lock`/`std::unique_lock` construction) can in principle throw `std::system_error`, and constructing the returned `Match` copies internally-held `std::string` data, which can throw `std::bad_alloc`. Neither is true of the original pointer-returning, lock-free versions. This is an accepted, deliberate loss of a guarantee in exchange for correctness under concurrency — exceedingly unlikely to trigger in practice, but no longer something the signature can promise.
- **`MatchHistoryManager` is non-copyable, move-only.** Owning a `std::shared_mutex` (itself non-copyable and non-movable) means the class cannot be copy-constructed or copy-assigned. The move constructor/assignment operator are hand-written rather than `= default`-ed: a defaulted move would try to move `mutex_` too, which silently deletes the implicit move operations entirely. The hand-written versions move only `matches_` and let each instance's `mutex_` default-construct independently, since a mutex only ever needs to protect its own instance's data.

**Known gap:** `Leaderboard` is *not* thread-safe, and this is a deliberate scope boundary rather than an oversight. `Leaderboard` holds a non-owning `const std::vector<Player>&` — it never owns the player roster, so locking inside `Leaderboard` would protect nothing, since the actual data lives and can be mutated elsewhere. Thread safety for player data needs to live at the source of truth (a future `PlayerRegistry`, see below), not in a class that only ever borrows a reference to it.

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

- **`PlayerRegistry` needed for thread-safe player access.** `Leaderboard` and any future multiplayer session code read and write `Player` data, but no thread-safe owner of that data exists yet. A `PlayerRegistry` (likely `std::shared_mutex`-protected, following the same pattern as `MatchHistoryManager`) would be the natural next step, with `Leaderboard` continuing to borrow a snapshot rather than owning data itself.
- `simulateMatch` in `main.cpp` is a monolithic function that performs several operations with side effects. It needs to be split and improved.
- Concurrent match ingestion using a thread-safe queue.
- `now()` in `main.cpp` should move to a `TimeUtils` module.
- Match schedule in `main.cpp` uses raw player indices. Replace with named constants for readability.
- `FileSystemUtils` could be extended into a `MatchHistorySerializer` class to support swappable storage backends (JSON, SQLite, binary).
- REST API layer (via [cpp-httplib](https://github.com/yhirose/cpp-httplib)) to expose match history and leaderboards as a real service.
- SQLite persistence backend as an alternative to flat JSON.
- Randomised match stats in the demo simulation (currently hardcoded).
