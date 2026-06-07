#include "ProgressionSystem.h"
#include "ProgressionRules.h"
#include <algorithm>
#include <cmath>
#include <cassert>

namespace metagame {

// XP curve: quadratic — level N requires N^2 * 80 XP total from zero.
// Examples: L2=320, L5=2000, L10=8000, L20=32000
uint32_t ProgressionSystem::xpRequiredForLevel(uint32_t level) noexcept {
    if (level <= 1) return 0;
    return (level - 1) * (level - 1) * 80;
}

uint32_t ProgressionSystem::levelFromXp(uint32_t xp) noexcept {
    // Invert the quadratic: level = floor(sqrt(xp / 80)) + 1
    if (xp == 0) return 1;
    auto level = static_cast<uint32_t>(std::sqrt(static_cast<double>(xp) / 80.0)) + 1;
    // Clamp: make sure we didn't overshoot due to floating point
    while (xpRequiredForLevel(level + 1) <= xp) ++level;
    while (level > 1 && xpRequiredForLevel(level) > xp) --level;
    return level;
}

std::vector<Reward> ProgressionSystem::applyMatch(Player& player, const MatchEntry& entry) const {
    // Sanity check: the entry should belong to this player.
    // Performed trough assert because this is a programming error, not a runtime error we expect to happen in production.
    // Change to exception or error code if this becomes available to external callers.
    assert(entry.playerId == player.id && "MatchEntry does not belong to this Player");

    player.xp += xpForResult(entry.result);

    switch (entry.result) {
        case MatchResult::Win:  ++player.wins;   break;
        case MatchResult::Loss: ++player.losses; break;
        case MatchResult::Draw: ++player.draws;  break;
    }

    const uint32_t oldLevel = player.level;
    player.level = levelFromXp(player.xp);

    // Collect any rewards for levels crossed during this match
    std::vector<Reward> unlocked;
    for (uint32_t lvl = oldLevel + 1; lvl <= player.level; ++lvl) {
        if (auto r = rewardAt(lvl); r.has_value()) {
            unlocked.push_back(*r);
        }
    }
    return unlocked;
}

std::optional<Reward> ProgressionSystem::rewardAt(uint32_t level) const noexcept {
    auto it = std::find_if(rewards_.begin(), rewards_.end(),
        [level](const Reward& r) { return r.atLevel == level; });
    if (it == rewards_.end()) return std::nullopt;
    return *it;
}

void ProgressionSystem::registerReward(Reward reward) {
    rewards_.push_back(std::move(reward));
    std::sort(rewards_.begin(), rewards_.end(),
        [](const Reward& a, const Reward& b) { return a.atLevel < b.atLevel; });
}

} // namespace metagame
