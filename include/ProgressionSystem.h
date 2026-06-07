#pragma once

#include "Player.h"
#include "Match.h"
#include <vector>
#include <string>
#include <optional>

namespace metagame {

// A reward unlocked upon reaching a level.
struct Reward {
    uint32_t    atLevel;
    std::string description;   // e.g. "Icon: Veteran", "Emote: Celebrate"
};

// Encapsulates all XP and levelling rules.
// Keeping this logic separate makes it easy to tweak or unit-test in isolation.
class ProgressionSystem {
public:
    // XP required to reach level N  (quadratic curve: feels rewarding early, grindy late)
    [[nodiscard]] static uint32_t xpRequiredForLevel(uint32_t level) noexcept;

    // Apply a match result to a player; returns any newly unlocked rewards.
    [[nodiscard]] std::vector<Reward> applyMatch(Player& player, const MatchEntry& entry) const;

    // Query the reward list for a given level (empty optional = no reward at that level)
    [[nodiscard]] std::optional<Reward> rewardAt(uint32_t level) const noexcept;

    // Register a custom reward (called at startup to configure the reward table)
    void registerReward(Reward reward);

private:
    std::vector<Reward> rewards_;   // sorted by atLevel

    // Recompute level from raw XP; returns new level (may be unchanged)
    static uint32_t levelFromXp(uint32_t xp) noexcept;
};

} // namespace metagame
