#include "Player.h"
#include "Match.h"
#include "MatchHistoryManager.h"
#include "ProgressionSystem.h"
#include "Leaderboard.h"
#include "FileSystemUtils.h"

#include <iostream>
#include <vector>
#include <chrono>
#include <string>
#include <sstream>
#include <iomanip>

using namespace metagame;

namespace {

int64_t now() {
    return std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

// Simulate a ranked match between two players
Match simulateMatch(
    const std::string& matchId,
    Player& winner,
    Player& loser,
    const ProgressionSystem& progression)
{
    // Build entries before applying so XP is computed first
    MatchEntry winEntry;
    winEntry.playerId = winner.id;
    winEntry.result   = MatchResult::Win;
    winEntry.kills    = 8; winEntry.deaths = 2; winEntry.assists = 5;

    MatchEntry lossEntry;
    lossEntry.playerId = loser.id;
    lossEntry.result   = MatchResult::Loss;
    lossEntry.kills    = 3; lossEntry.deaths = 8; lossEntry.assists = 2;

    auto winRewards  = progression.applyMatch(winner, winEntry);
    auto lossRewards = progression.applyMatch(loser,  lossEntry);

    for (const auto& r : winRewards)
        std::cout << "REWARD: " << winner.name << " unlocked: " << r.description << "\n";
    for (const auto& r : lossRewards)
        std::cout << "REWARD: " << loser.name  << " unlocked: " << r.description << "\n";

    Match match;
    match.id             = matchId;
    match.gameMode       = "ranked";
    match.timestampEpoch = now();
    match.entries        = { winEntry, lossEntry };
    return match;
}

} // anonymous namespace

int main() {
    std::cout << "***************************************\n";
    std::cout << "   Metagame Progression Service  v1.0  \n";
    std::cout << "***************************************\n\n";

    // Set up progression rewards
    ProgressionSystem progression;
    progression.registerReward({ 2,  "Icon: Beginner"       });
    progression.registerReward({ 5,  "Emote: Celebrate"        });
    progression.registerReward({ 10, "Icon: Expert"      });
    progression.registerReward({ 15, "Emote: Dab"   });
    progression.registerReward({ 20, "Icon: Legend"       });

    // Create roster
    std::vector<Player> players = {
        Player::create("p1", "Ahri_Main"),
        Player::create("p2", "JungleGod"),
        Player::create("p3", "SupportLife"),
        Player::create("p4", "ADCarry99"),
        Player::create("p5", "TopOrFeed"),
    };

    MatchHistoryManager history;

    // Simulate a series of matches
    std::cout << "** Simulating matches **\n\n";

    const std::vector<std::pair<int,int>> schedule = {
        {0,1},{2,3},{0,4},{1,2},{3,4},{0,2},{1,3},{0,3},{2,4},{1,4},
        {0,1},{0,2},{0,3},{0,4},{1,2}   // extra games for Ahri_Main to level up
    };

    int matchNum = 1;
    for (auto [wi, li] : schedule) {
        std::ostringstream mid;
        mid << "match-" << std::setfill('0') << std::setw(3) << matchNum++;
        auto match = simulateMatch(mid.str(), players[wi], players[li], progression);
        history.addMatch(std::move(match));
    }

    // Show match history for top player
    std::cout << "\n** Match history: " << players[0].name << " **\n";
    auto p0Matches = history.matchesForPlayer(players[0].id);
    std::sort(p0Matches.begin(), p0Matches.end(), byNewestFirst);
    std::cout << "  " << p0Matches.size() << " matches found\n";
    for (const auto* m : p0Matches) {
        const auto* e = m->entryFor(players[0].id);
        std::cout << "  [" << m->id << "] " << m->gameMode
                  << "  result=" << resultToString(e->result) << "\n";
    }

    // Print leaderboards
    Leaderboard lb(players);
    lb.setMinGamesFilter(1);
    lb.print(std::cout, SortKey::TotalXP);
    lb.print(std::cout, SortKey::WinRate);

    // Persist and reload
    // Save
    const std::filesystem::path savePath = "match_history.json";
    writeJsonFile(history.toJson(), savePath);
    std::cout << "** Saved " << history.size() << " matches to " << savePath << "\n";

    // Load
    auto reloaded = MatchHistoryManager::fromJson(readJsonFile(savePath));
    std::cout << "** Reloaded " << reloaded.size() << " matches from disk ✓\n\n";

    return 0;
}
