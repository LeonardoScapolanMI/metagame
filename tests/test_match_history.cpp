#include <catch2/catch_test_macros.hpp>
#include "MatchHistoryManager.h"
#include <filesystem>

using namespace metagame;

static Match makeMatch(std::string id, const std::string& playerId, MatchResult result) {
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

TEST_CASE("addMatch returns true for new match", "[MatchHistoryManager]") {
    MatchHistoryManager mgr;
    REQUIRE(mgr.addMatch(makeMatch("m1", "p1", MatchResult::Win)));
}

TEST_CASE("addMatch rejects duplicate id", "[MatchHistoryManager]") {
    MatchHistoryManager mgr;
    mgr.addMatch(makeMatch("m1", "p1", MatchResult::Win));
    REQUIRE_FALSE(mgr.addMatch(makeMatch("m1", "p2", MatchResult::Loss)));
    REQUIRE(mgr.size() == 1);
}

TEST_CASE("matchesForPlayer returns only relevant matches", "[MatchHistoryManager]") {
    MatchHistoryManager mgr;
    mgr.addMatch(makeMatch("m1", "p1", MatchResult::Win));
    mgr.addMatch(makeMatch("m2", "p2", MatchResult::Loss));
    mgr.addMatch(makeMatch("m3", "p1", MatchResult::Draw));

    auto p1Matches = mgr.matchesForPlayer("p1");
    REQUIRE(p1Matches.size() == 2);
    for (const auto* m : p1Matches) {
        REQUIRE(m->entryFor("p1") != nullptr);
    }
}

TEST_CASE("findById finds existing match", "[MatchHistoryManager]") {
    MatchHistoryManager mgr;
    mgr.addMatch(makeMatch("m1", "p1", MatchResult::Win));
    auto result = mgr.findById("m1");
    REQUIRE(result != nullptr);
    REQUIRE(result->id == "m1");
}

TEST_CASE("findById returns nullptr for missing match", "[MatchHistoryManager]") {
    MatchHistoryManager mgr;
    REQUIRE_FALSE(mgr.findById("nonexistent") != nullptr);
}

TEST_CASE("toJson and fromJson round-trip preserves all matches", "[MatchHistoryManager]") {
    MatchHistoryManager original;
    original.addMatch(makeMatch("m1", "p1", MatchResult::Win));
    original.addMatch(makeMatch("m2", "p2", MatchResult::Loss));

    auto reloaded = MatchHistoryManager::fromJson(original.toJson());

    REQUIRE(reloaded.size() == original.size());
    REQUIRE(reloaded.findById("m1") != nullptr);
    REQUIRE(reloaded.findById("m2") != nullptr);
}
