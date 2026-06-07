#include "Match.h"
#include <stdexcept>
#include <algorithm>

namespace metagame {

// Free helpers

std::string resultToString(MatchResult r) {
    switch (r) {
        case MatchResult::Win:  return "win";
        case MatchResult::Loss: return "loss";
        case MatchResult::Draw: return "draw";
    }
    return "unknown"; // unreachable, silences compiler warning
}

MatchResult resultFromString(const std::string& s) {
    if (s == "win")  return MatchResult::Win;
    if (s == "loss") return MatchResult::Loss;
    if (s == "draw") return MatchResult::Draw;
    throw std::invalid_argument("Unknown MatchResult string: " + s);
}

bool byNewestFirst(const Match* a, const Match* b) noexcept {
    return a->timestampEpoch > b->timestampEpoch;
}

bool byOldestFirst(const Match* a, const Match* b) noexcept {
    return a->timestampEpoch < b->timestampEpoch;
}

// Match implementation

const MatchEntry* Match::entryFor(const std::string& playerId) const noexcept {
    auto it = std::find_if(entries.begin(), entries.end(),
        [&playerId](const MatchEntry& e) { return e.playerId == playerId; });
    return it != entries.end() ? &(*it) : nullptr;
}

nlohmann::json Match::toJson() const {
    nlohmann::json jEntries = nlohmann::json::array();
    for (const auto& e : entries) {
        jEntries.push_back({
            {"playerId",  e.playerId},
            {"result",    resultToString(e.result)},
            {"kills",     e.kills},
            {"deaths",    e.deaths},
            {"assists",   e.assists}
        });
    }
    return {
        {"id",             id},
        {"gameMode",       gameMode},
        {"entries",        jEntries},
        {"timestampEpoch", timestampEpoch}
    };
}

Match Match::fromJson(const nlohmann::json& j) {
    Match m;
    m.id             = j.at("id").get<std::string>();
    m.gameMode       = j.at("gameMode").get<std::string>();
    m.timestampEpoch = j.at("timestampEpoch").get<int64_t>();

    for (const auto& je : j.at("entries")) {
        MatchEntry e;
        e.playerId  = je.at("playerId").get<std::string>();
        e.result    = resultFromString(je.at("result").get<std::string>());
        e.kills     = je.at("kills").get<uint32_t>();
        e.deaths    = je.at("deaths").get<uint32_t>();
        e.assists   = je.at("assists").get<uint32_t>();
        m.entries.push_back(std::move(e));
    }
    return m;
}

} // namespace metagame
