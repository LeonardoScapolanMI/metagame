#include "Player.h"
#include <stdexcept>

namespace metagame {

// Player implementation

Player Player::create(std::string id, std::string name) {
    Player p;
    p.id   = std::move(id);
    p.name = std::move(name);
    return p;
}

float Player::winRate() const noexcept {
    if (totalGames() == 0) return 0.0f;
    return static_cast<float>(wins) / static_cast<float>(totalGames());
}

nlohmann::json Player::toJson() const {
    return {
        {"id",     id},
        {"name",   name},
        {"xp",     xp},
        {"level",  level},
        {"wins",   wins},
        {"losses", losses},
        {"draws",  draws}
    };
}

Player Player::fromJson(const nlohmann::json& j) {
    Player p;
    p.id     = j.at("id").get<std::string>();
    p.name   = j.at("name").get<std::string>();
    p.xp     = j.at("xp").get<uint32_t>();
    p.level  = j.at("level").get<uint32_t>();
    p.wins   = j.at("wins").get<uint32_t>();
    p.losses = j.at("losses").get<uint32_t>();
    p.draws  = j.at("draws").get<uint32_t>();
    return p;
}

} // namespace metagame
