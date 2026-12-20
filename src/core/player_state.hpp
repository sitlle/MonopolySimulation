#pragma once

#include <cstddef>
#include <cstdint>

namespace monopoly {
    struct PlayerState {
        std::size_t id; // starting from 1
        std::uint32_t position = 0;
        std::uint64_t personal_turns = 0;
        std::uint64_t completed_laps = 0;
    };
} // namespace monopoly
