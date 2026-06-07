#pragma once

#include "Player.h"
#include <vector>
#include <functional>
#include <string>

namespace metagame {

enum class SortKey {
    WinRate,     // descending
    TotalXP,     // descending
    TotalGames,  // descending
    Name         // ascending (alphabetical)
};

// A read-only snapshot of ranked players.
// Created by Leaderboard::ranked(); does not own its data.
struct RankedEntry {
    uint32_t      rank;    // 1-indexed
    const Player* player;
};

// Computes and filters leaderboard views over a player roster.
class Leaderboard {
public:
    // Build from a roster of players (non-owning span equivalent via const ref vector)
    explicit Leaderboard(const std::vector<Player>& players);

    // Return top N players sorted by key. N=0 means all players.
    [[nodiscard]] std::vector<RankedEntry> ranked(SortKey key, uint32_t topN = 0) const;

    // Filter by minimum games played before ranking (avoids 1-game 100% win-rate outliers)
    void setMinGamesFilter(uint32_t minGames) noexcept { minGames_ = minGames; }

    // Pretty-print to stdout
    void print(std::ostream& out, SortKey key, uint32_t topN = 10) const;

private:
    const std::vector<Player>& players_;  // non-owning reference
    uint32_t                   minGames_ = 0;

    [[nodiscard]] std::function<bool(const Player*, const Player*)>
        comparatorFor(SortKey key) const noexcept;
};

std::string sortKeyName(SortKey key);

} // namespace metagame
