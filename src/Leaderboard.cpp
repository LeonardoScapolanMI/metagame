#include "Leaderboard.h"
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <sstream>

namespace metagame {

Leaderboard::Leaderboard(const std::vector<Player>& players)
    : players_(players) {}

std::function<bool(const Player*, const Player*)>
Leaderboard::comparatorFor(SortKey key) const noexcept {
    switch (key) {
        case SortKey::WinRate:
            return [](const Player* a, const Player* b) {
                return a->winRate() > b->winRate();
            };
        case SortKey::TotalXP:
            return [](const Player* a, const Player* b) {
                return a->xp > b->xp;
            };
        case SortKey::TotalGames:
            return [](const Player* a, const Player* b) {
                return a->totalGames() > b->totalGames();
            };
        case SortKey::Name:
            return [](const Player* a, const Player* b) {
                return a->name < b->name;
            };
    }
    return {}; // unreachable
}

std::vector<RankedEntry> Leaderboard::ranked(SortKey key, uint32_t topN) const {
    // Collect eligible players (non-owning pointers)
    std::vector<const Player*> ptrs;
    ptrs.reserve(players_.size());
    for (const auto& p : players_) {
        if (p.totalGames() >= minGames_) {
            ptrs.push_back(&p);
        }
    }

    std::sort(ptrs.begin(), ptrs.end(), comparatorFor(key));

    const std::size_t count = (topN == 0)
        ? ptrs.size()
        : std::min(static_cast<std::size_t>(topN), ptrs.size());

    std::vector<RankedEntry> result;
    result.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        result.push_back({ static_cast<uint32_t>(i + 1), ptrs[i] });
    }
    return result;
}

void Leaderboard::print(std::ostream& out,SortKey key, uint32_t topN) const {
    auto entries = ranked(key, topN);

    out << "\n** Leaderboard: " << sortKeyName(key) << " **\n";
    out << std::left
              << std::setw(5)  << "Rank"
              << std::setw(20) << "Name"
              << std::setw(8)  << "Level"
              << std::setw(10) << "XP"
              << std::setw(10) << "W/L/D"
              << std::setw(10) << "Win%"
              << "\n";
    out << std::string(63, '-') << "\n";

    for (const auto& e : entries) {
        const Player& p = *e.player;
        std::ostringstream wld;
        wld << p.wins << "/" << p.losses << "/" << p.draws;

        out << std::left
                  << std::setw(5)  << e.rank
                  << std::setw(20) << p.name
                  << std::setw(8)  << p.level
                  << std::setw(10) << p.xp
                  << std::setw(10) << wld.str()
                  << std::fixed << std::setprecision(1)
                  << (p.winRate() * 100.0f) << "%\n";
    }
    out << "\n";
}

std::string sortKeyName(SortKey key) {
    switch (key) {
        case SortKey::WinRate:    return "Win Rate";
        case SortKey::TotalXP:    return "Total XP";
        case SortKey::TotalGames: return "Total Games";
        case SortKey::Name:       return "Name";
    }
    return "";
}

} // namespace metagame
