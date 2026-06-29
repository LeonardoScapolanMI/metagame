#include "MatchHistoryManager.h"
#include <algorithm>

namespace metagame {

MatchHistoryManager::MatchHistoryManager(MatchHistoryManager&& other)
    : matches_([&other]() {
          std::unique_lock lock(other.mutex_);
          return std::move(other.matches_);
      }())
{}

MatchHistoryManager& MatchHistoryManager::operator=(MatchHistoryManager&& other) {
    if (this == &other) return *this;   // self-assignment guard

    std::unique_lock<std::shared_mutex> lockThis(mutex_, std::defer_lock);
    std::unique_lock<std::shared_mutex> lockOther(other.mutex_, std::defer_lock);
    std::lock(lockThis, lockOther);     // acquires both, deadlock-free

    matches_ = std::move(other.matches_);
    return *this;
}

bool MatchHistoryManager::addMatch(Match match) {
    std::unique_lock lock(mutex_);
    
    // Reject duplicates
    if (findByIdUnlocked(match.id) != nullptr) return false;
    matches_.push_back(std::move(match));
    return true;
}

std::vector<Match> MatchHistoryManager::matchesForPlayer(const std::string& playerId) const {
    std::shared_lock lock(mutex_);

    std::vector<Match> result;
    for (const auto& m : matches_) {
        if (m.entryFor(playerId) != nullptr) {
            result.push_back(m);
        }
    }
    return result;
}

std::optional<Match> MatchHistoryManager::findById(const std::string& matchId) const {
    std::shared_lock lock(mutex_);

    const Match* m = findByIdUnlocked(matchId);
    return m ? std::optional<Match>(*m) : std::nullopt;
}

std::size_t MatchHistoryManager::size() const {
    std::shared_lock lock(mutex_);
    return matches_.size();
}

void MatchHistoryManager::clear() {
    std::unique_lock lock(mutex_);
    matches_.clear();
}

nlohmann::json MatchHistoryManager::toJson() const {
    std::shared_lock lock(mutex_);

    nlohmann::json j = nlohmann::json::array();
    for (const auto& m : matches_) {
        j.push_back(m.toJson());
    }
    return j;
}

MatchHistoryManager MatchHistoryManager::fromJson(const nlohmann::json& j) {
    MatchHistoryManager mgr;
    for (const auto& jm : j) {
        mgr.addMatch(Match::fromJson(jm));
    }
    return mgr;
}

const Match* MatchHistoryManager::findByIdUnlocked(const std::string& matchId) const noexcept {
    auto it = std::find_if(matches_.begin(), matches_.end(),
        [&matchId](const Match& m) { return m.id == matchId; });
    return it != matches_.end() ? &(*it) : nullptr;
}

} // namespace metagame
