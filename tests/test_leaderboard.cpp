#include <catch2/catch_test_macros.hpp>
#include "Leaderboard.h"

using namespace metagame;

static Player makePlayer(std::string id, std::string name,
                         uint32_t xp, uint32_t wins, uint32_t losses) {
    Player p;
    p.id = std::move(id); p.name = std::move(name);
    p.xp = xp; p.wins = wins; p.losses = losses;
    p.level = 1;
    return p;
}

TEST_CASE("Leaderboard sorts by XP descending", "[Leaderboard]") {
    std::vector<Player> players = {
        makePlayer("p1", "Alpha", 300, 3, 1),
        makePlayer("p2", "Beta",  500, 5, 2),
        makePlayer("p3", "Gamma", 100, 1, 3),
    };
    Leaderboard lb(players);
    auto entries = lb.ranked(SortKey::TotalXP);

    REQUIRE(entries[0].player->name == "Beta");
    REQUIRE(entries[1].player->name == "Alpha");
    REQUIRE(entries[2].player->name == "Gamma");
}

TEST_CASE("Leaderboard sorts by win rate descending", "[Leaderboard]") {
    std::vector<Player> players = {
        makePlayer("p1", "Alpha", 0, 1, 3),   // 25%
        makePlayer("p2", "Beta",  0, 3, 1),   // 75%
        makePlayer("p3", "Gamma", 0, 2, 2),   // 50%
    };
    Leaderboard lb(players);
    auto entries = lb.ranked(SortKey::WinRate);

    REQUIRE(entries[0].player->name == "Beta");
    REQUIRE(entries[1].player->name == "Gamma");
    REQUIRE(entries[2].player->name == "Alpha");
}

TEST_CASE("Leaderboard topN limits results", "[Leaderboard]") {
    std::vector<Player> players = {
        makePlayer("p1", "A", 300, 3, 1),
        makePlayer("p2", "B", 500, 5, 2),
        makePlayer("p3", "C", 100, 1, 3),
    };
    Leaderboard lb(players);
    auto entries = lb.ranked(SortKey::TotalXP, 2);
    REQUIRE(entries.size() == 2);
}

TEST_CASE("Leaderboard rank numbers are 1-indexed and sequential", "[Leaderboard]") {
    std::vector<Player> players = {
        makePlayer("p1", "A", 300, 3, 1),
        makePlayer("p2", "B", 500, 5, 2),
    };
    Leaderboard lb(players);
    auto entries = lb.ranked(SortKey::TotalXP);
    REQUIRE(entries[0].rank == 1);
    REQUIRE(entries[1].rank == 2);
}

TEST_CASE("Leaderboard minGames filter excludes players", "[Leaderboard]") {
    std::vector<Player> players = {
        makePlayer("p1", "A", 300, 3, 1),   // 4 games
        makePlayer("p2", "B", 500, 0, 0),   // 0 games
    };
    Leaderboard lb(players);
    lb.setMinGamesFilter(1);
    auto entries = lb.ranked(SortKey::TotalXP);
    REQUIRE(entries.size() == 1);
    REQUIRE(entries[0].player->name == "A");
}
