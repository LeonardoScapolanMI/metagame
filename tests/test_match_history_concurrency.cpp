#include <catch2/catch_test_macros.hpp>
#include "MatchHistoryManager.h"
#include <thread>
#include <vector>
#include <atomic>

using namespace metagame;

namespace {
    Match makeMatch(std::string id, const std::string& playerId, MatchResult result) {
        Match m;
        m.id             = std::move(id);
        m.gameMode       = "ranked";
        m.timestampEpoch = 1000;
        MatchEntry e;
        e.playerId = playerId;
        e.result   = result;
        m.entries  = { e };
        return m;
    }
}

TEST_CASE("Concurrent addMatch calls all succeed without data loss", "[MatchHistoryManager][concurrency]") {
    MatchHistoryManager mgr;
    constexpr int numThreads       = 8;
    constexpr int matchesPerThread = 100;

    std::vector<std::thread> threads;
    threads.reserve(numThreads);

    for (int t = 0; t < numThreads; ++t) {
        threads.emplace_back([&mgr, t, matchesPerThread]() {
            for (int i = 0; i < matchesPerThread; ++i) {
                std::string id = "t" + std::to_string(t) + "-m" + std::to_string(i);
                mgr.addMatch(makeMatch(id, "p1", MatchResult::Win));
            }
        });
    }

    for (auto& th : threads) th.join();

    // Every match had a unique id, so all numThreads * matchesPerThread should be present
    REQUIRE(mgr.size() == static_cast<std::size_t>(numThreads * matchesPerThread));
}

TEST_CASE("Concurrent duplicate addMatch only succeeds once", "[MatchHistoryManager][concurrency]") {
    MatchHistoryManager mgr;
    constexpr int numThreads = 16;

    std::atomic<int> successCount{0};
    std::vector<std::thread> threads;
    threads.reserve(numThreads);

    // All threads race to add a match with the SAME id
    for (int t = 0; t < numThreads; ++t) {
        threads.emplace_back([&mgr, &successCount]() {
            if (mgr.addMatch(makeMatch("same-id", "p1", MatchResult::Win))) {
                ++successCount;
            }
        });
    }

    for (auto& th : threads) th.join();

    // Exactly one thread should have won the race
    REQUIRE(successCount.load() == 1);
    REQUIRE(mgr.size() == 1);
}

TEST_CASE("Concurrent reads and writes do not crash or corrupt state", "[MatchHistoryManager][concurrency]") {
    MatchHistoryManager mgr;

    // Seed some initial data
    for (int i = 0; i < 50; ++i) {
        mgr.addMatch(makeMatch("seed-" + std::to_string(i), "p1", MatchResult::Win));
    }

    std::atomic<bool> stop{false};
    std::vector<std::thread> threads;

    // Writer threads
    for (int t = 0; t < 4; ++t) {
        threads.emplace_back([&mgr, &stop, t]() {
            int i = 0;
            while (!stop.load()) {
                mgr.addMatch(makeMatch(
                    "writer" + std::to_string(t) + "-" + std::to_string(i++),
                    "p2", MatchResult::Loss));
            }
        });
    }

    // Reader threads — exercise every read path
    for (int t = 0; t < 4; ++t) {
        threads.emplace_back([&mgr, &stop]() {
            while (!stop.load()) {
                auto matches = mgr.matchesForPlayer("p1");   // copy-based read
                auto found   = mgr.findById("seed-0");
                auto count   = mgr.size();
                auto json    = mgr.toJson();
                (void)matches; (void)found; (void)count; (void)json;
            }
        });
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    stop.store(true);
    for (auto& th : threads) th.join();

    // If we get here without a crash or sanitizer complaint, the locking is sound.
    // Seed matches must still all be present and findable.
    REQUIRE(mgr.findById("seed-0").has_value());
    REQUIRE(mgr.findById("seed-49").has_value());
}
