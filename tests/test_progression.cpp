#include <catch2/catch_test_macros.hpp>
#include "ProgressionSystem.h"
#include "ProgressionRules.h"
#include <tuple>

using namespace metagame;

TEST_CASE("Level 1 requires 0 XP", "[ProgressionSystem]") {
    REQUIRE(ProgressionSystem::xpRequiredForLevel(1) == 0);
}

TEST_CASE("XP requirement increases with level", "[ProgressionSystem]") {
    for (uint32_t lvl = 2; lvl <= 10; ++lvl) {
        REQUIRE(ProgressionSystem::xpRequiredForLevel(lvl) >
                ProgressionSystem::xpRequiredForLevel(lvl - 1));
    }
}

TEST_CASE("Win grants XP_WIN, updates wins counter", "[ProgressionSystem]") {
    ProgressionSystem ps;
    Player p; p.id = "p1";

    MatchEntry e;
    e.playerId = "p1";
    e.result   = MatchResult::Win;

    std::ignore = ps.applyMatch(p, e);

    REQUIRE(p.xp    == XP_WIN);
    REQUIRE(p.wins  == 1);
    REQUIRE(p.losses == 0);
}

TEST_CASE("Loss grants XP_LOSS, updates losses counter", "[ProgressionSystem]") {
    ProgressionSystem ps;
    Player p; p.id = "p1";

    MatchEntry e;
    e.playerId = "p1";
    e.result   = MatchResult::Loss;

    std::ignore = ps.applyMatch(p, e);

    REQUIRE(p.xp     == XP_LOSS);
    REQUIRE(p.losses == 1);
    REQUIRE(p.wins   == 0);
}

TEST_CASE("Level-up detected correctly", "[ProgressionSystem]") {
    ProgressionSystem ps;
    Player p; p.id = "p1";

    const uint32_t xpForL2    = ProgressionSystem::xpRequiredForLevel(2);
    const uint32_t matchCount = (xpForL2 + XP_WIN - 1) / XP_WIN;  // ceiling division

    for (uint32_t i = 0; i < matchCount; ++i) {
        MatchEntry e;
        e.playerId = p.id;
        e.result   = MatchResult::Win;
        std::ignore = ps.applyMatch(p, e);
    }

    REQUIRE(p.level == 2);
}

TEST_CASE("Reward returned on level-up", "[ProgressionSystem]") {
    ProgressionSystem ps;
    ps.registerReward({ 2, "Icon: Rookie" });

    Player p; p.id = "p1";

    const uint32_t xpForL2    = ProgressionSystem::xpRequiredForLevel(2);
    const uint32_t matchCount = (xpForL2 + XP_WIN - 1) / XP_WIN;

    for (uint32_t i = 0; i < matchCount - 1; ++i) {
        MatchEntry e; e.playerId = p.id; e.result = MatchResult::Win;
        REQUIRE(ps.applyMatch(p, e).empty());  // no rewards before the level-up match
    }

    // Final match triggers level-up
    MatchEntry last; last.playerId = p.id; last.result = MatchResult::Win;
    auto rewards = ps.applyMatch(p, last);
    REQUIRE(rewards.size() == 1);
    REQUIRE(rewards[0].description == "Icon: Rookie");
}

TEST_CASE("No reward when level unchanged", "[ProgressionSystem]") {
    ProgressionSystem ps;
    ps.registerReward({ 5, "Emote: Flex" });

    Player p; p.id = "p1";

    // Play one match — not enough XP to reach level 2
    MatchEntry e;
    e.playerId = p.id;
    e.result   = MatchResult::Win;
    auto rewards = ps.applyMatch(p, e);

    REQUIRE(p.level == 1);
    REQUIRE(rewards.empty());
}

TEST_CASE("rewardAt returns nullopt for unlisted level", "[ProgressionSystem]") {
    ProgressionSystem ps;
    ps.registerReward({ 5, "Emote: Flex" });
    REQUIRE_FALSE(ps.rewardAt(3).has_value());
    REQUIRE(ps.rewardAt(5).has_value());
}
