#pragma once

#include <string>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace metagame {

// Represents the persistent state of a single player.
struct Player {
    std::string id;        // unique identifier (e.g. UUID or username)
    std::string name;
    uint32_t    xp      = 0;
    uint32_t    level   = 1;
    uint32_t    wins    = 0;
    uint32_t    losses  = 0;
    uint32_t    draws   = 0;

    // Factory method to create a Player with minimal boilerplate (id and name only).
    // Used instead of a constructor to allow for [[nodiscard]] and to keep the struct aggregate-initializable.
    [[nodiscard]] static Player create(std::string id, std::string name);


    // Derived stats — computed, never stored
    [[nodiscard]] uint32_t totalGames()  const noexcept { return wins + losses + draws; }
    [[nodiscard]] float    winRate()     const noexcept;

    // Serialization
    [[nodiscard]] nlohmann::json toJson()        const;
    static Player               fromJson(const nlohmann::json& j);

    // Equality is identity-based
    bool operator==(const Player& other) const noexcept { return id == other.id; }
    bool operator!=(const Player& other) const noexcept { return !(*this == other); }
};

// Helper to create a Player with minimal boilerplate (id and name only).
[[nodiscard]] Player makePlayer(std::string id, std::string name);

} // namespace metagame
