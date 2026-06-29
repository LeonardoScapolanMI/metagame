#pragma once

#include "Match.h"
#include <vector>
#include <string>
#include <optional>
#include <shared_mutex>
#include <nlohmann/json.hpp>

namespace metagame {

// Stores and queries match records.
// Matches are kept in insertion order.
// Thread safe.
// Queries return copies, not references, to ensure actions by callers don't compromise thread safety
class MatchHistoryManager {
public:
    MatchHistoryManager() = default;

    MatchHistoryManager(const MatchHistoryManager&)            = delete;
    MatchHistoryManager& operator=(const MatchHistoryManager&) = delete;

    // Not marked noexcept: lock acquisition can theoretically throw std::system_error,
    // though this is exceedingly rare in practice
    MatchHistoryManager(MatchHistoryManager&& other);
    
    // Not marked noexcept: lock acquisition can theoretically throw std::system_error,
    // though this is exceedingly rare in practice
    MatchHistoryManager& operator=(MatchHistoryManager&& other);

    // Record a completed match. Returns false if a match with that id already exists.
    bool addMatch(Match match);

    // Retrieve all matches a player participated in, newest first.
    [[nodiscard]] std::vector<Match> matchesForPlayer(const std::string& playerId) const;

    // Retrieve a match by id.
    [[nodiscard]] std::optional<Match> findById(const std::string& matchId) const;

    // Total number of recorded matches.
    [[nodiscard]] std::size_t size() const;

    void clear();

    // Persistence
    [[nodiscard]] nlohmann::json toJson() const;
    static MatchHistoryManager  fromJson(const nlohmann::json& j);

private:
    std::vector<Match> matches_;
    mutable std::shared_mutex   mutex_;
    
    // Assumes caller already holds an appropriate lock
    [[nodiscard]] const Match* findByIdUnlocked(const std::string& matchId) const noexcept;
};

} // namespace metagame
