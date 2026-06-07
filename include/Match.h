#pragma once

#include <string>
#include <vector>
#include <chrono>
#include <nlohmann/json.hpp>

namespace metagame {

enum class MatchResult { Win, Loss, Draw };

// Snapshot of one player's participation in a match.
struct MatchEntry {
    std::string playerId;
    MatchResult result;
    uint32_t    kills     = 0;
    uint32_t    deaths    = 0;
    uint32_t    assists   = 0;
};

// A single completed match record.
struct Match {
    std::string              id;
    std::string              gameMode;       // e.g. "ranked", "normal", "aram"
    std::vector<MatchEntry>  entries;
    int64_t                  timestampEpoch = 0;  // Unix timestamp (seconds)

    // Serialization
    [[nodiscard]] nlohmann::json toJson()        const;
    static Match                fromJson(const nlohmann::json& j);

    // Convenience: find entry for a specific player, returns nullptr if absent
    [[nodiscard]] const MatchEntry* entryFor(const std::string& playerId) const noexcept;
};

// Helpers for result serialization
std::string     resultToString(MatchResult r);
MatchResult     resultFromString(const std::string& s);

// Comparators for sorting match collections
[[nodiscard]] bool byNewestFirst(const Match* a, const Match* b) noexcept;
[[nodiscard]] bool byOldestFirst(const Match* a, const Match* b) noexcept;

} // namespace metagame
