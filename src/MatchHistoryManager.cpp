#include "MatchHistoryManager.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <stdexcept>

namespace metagame {

bool MatchHistoryManager::addMatch(Match match) {
    // Reject duplicates
    if (findById(match.id) != nullptr) return false;
    matches_.push_back(std::move(match));
    return true;
}

std::vector<const Match*> MatchHistoryManager::matchesForPlayer(const std::string& playerId) const {
    std::vector<const Match*> result;
    for (const auto& m : matches_) {
        if (m.entryFor(playerId) != nullptr) {
            result.push_back(&m);
        }
    }
    return result;
}

const Match* MatchHistoryManager::findById(const std::string& matchId) const noexcept {
    auto it = std::find_if(matches_.begin(), matches_.end(),
        [&matchId](const Match& m) { return m.id == matchId; });
    if (it == matches_.end()) return nullptr;
    return &(*it);
}

nlohmann::json MatchHistoryManager::toJson() const {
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

} // namespace metagame
