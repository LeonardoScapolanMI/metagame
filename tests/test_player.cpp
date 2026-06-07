#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "Player.h"

using namespace metagame;
using Catch::Matchers::WithinAbs;

TEST_CASE("Player default state", "[Player]") {
    Player p;
    REQUIRE(p.xp      == 0);
    REQUIRE(p.level   == 1);
    REQUIRE(p.wins    == 0);
    REQUIRE(p.losses  == 0);
    REQUIRE(p.draws   == 0);
    REQUIRE(p.totalGames() == 0);
}

TEST_CASE("Player::winRate returns 0 when no games played", "[Player]") {
    Player p;
    REQUIRE_THAT(p.winRate(), WithinAbs(0.0f, 1e-5f));
}

TEST_CASE("Player::winRate computes correctly", "[Player]") {
    Player p;
    p.wins   = 3;
    p.losses = 1;
    p.draws  = 0;
    REQUIRE_THAT(p.winRate(), WithinAbs(0.75f, 1e-5f));
}

TEST_CASE("Player::totalGames sums all results", "[Player]") {
    Player p;
    p.wins = 5; p.losses = 3; p.draws = 2;
    REQUIRE(p.totalGames() == 10);
}

TEST_CASE("Player JSON round-trip", "[Player]") {
    Player original;
    original.id     = "test-id";
    original.name   = "TestPlayer";
    original.xp     = 500;
    original.level  = 3;
    original.wins   = 4;
    original.losses = 2;
    original.draws  = 1;

    const auto json     = original.toJson();
    const auto restored = Player::fromJson(json);

    REQUIRE(restored.id      == original.id);
    REQUIRE(restored.name    == original.name);
    REQUIRE(restored.xp      == original.xp);
    REQUIRE(restored.level   == original.level);
    REQUIRE(restored.wins    == original.wins);
    REQUIRE(restored.losses  == original.losses);
    REQUIRE(restored.draws   == original.draws);
}

TEST_CASE("Player equality is identity-based", "[Player]") {
    Player a, b;
    a.id = "abc"; b.id = "abc";
    REQUIRE(a == b);
    b.id = "xyz";
    REQUIRE(a != b);
}
