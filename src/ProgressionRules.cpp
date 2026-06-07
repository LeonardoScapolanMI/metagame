#include "ProgressionRules.h"

namespace metagame {

uint32_t xpForResult(MatchResult result) noexcept {
    switch (result) {
        case MatchResult::Win:  return XP_WIN;
        case MatchResult::Loss: return XP_LOSS;
        case MatchResult::Draw: return XP_DRAW;
    }
    return 0; // unreachable, silences compiler warning
}

} // namespace metagame