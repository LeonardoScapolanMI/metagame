#pragma once

#include "Match.h"
#include <vector>
#include <string>
#include <optional>
#include <filesystem>

namespace metagame {

// Stores and queries match records.
// Matches are kept in insertion order; queries return views (no copies of large vectors).
class MatchHistoryManager {
public:
    // Record a completed match. Returns false if a match with that id already exists.
    bool addMatch(Match match);

    // Retrieve all matches a player participated in, newest first.
    [[nodiscard]] std::vector<const Match*> matchesForPlayer(const std::string& playerId) const;

    // Retrieve a match by id.
    [[nodiscard]] const Match* findById(const std::string& matchId) const noexcept;

    // Total number of recorded matches.
    [[nodiscard]] std::size_t size() const noexcept { return matches_.size(); }

    // Persistence
    [[nodiscard]] nlohmann::json toJson() const;
    static MatchHistoryManager  fromJson(const nlohmann::json& j);
    void clear() noexcept { matches_.clear(); }

private:
    std::vector<Match> matches_;
};

} // namespace metagame
