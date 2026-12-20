#pragma once

#include "core/player_state.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace monopoly {
    struct GameState {
        std::vector<PlayerState> players;
        std::size_t current_player_index = 0;
        std::uint64_t completed_turns = 0;
        std::uint64_t completed_rounds = 0;
    };
} // namespace monopoly
