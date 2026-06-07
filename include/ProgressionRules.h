#pragma once

#include "Match.h"
#include <cstdint>

namespace metagame {

// XP awarded per match result
constexpr uint32_t XP_WIN  = 100;
constexpr uint32_t XP_LOSS =  20;
constexpr uint32_t XP_DRAW =  40;

// Returns the base XP awarded for a given match result
[[nodiscard]] uint32_t xpForResult(MatchResult result) noexcept;

} // namespace metagame