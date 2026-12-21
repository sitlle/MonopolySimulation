#pragma once

#include <cstddef>
#include <cstdint>

namespace monopoly {
    struct GameConfig {
        std::uint32_t board_size = 40;
        std::size_t player_count = 6;
    };
} // namespace monopoly
