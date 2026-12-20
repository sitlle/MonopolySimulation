#pragma once

#include <cstdint>

namespace monopoly {
    struct Movement {
        std::uint32_t from;
        std::uint32_t to;
        std::uint64_t start_crossings;
    };

    class Board {
    public:
        explicit Board(std::uint32_t size);

        std::uint32_t size() const noexcept;

        Movement move_forward(std::uint32_t position, std::uint32_t steps) const;

    private:
        std::uint32_t size_;
    };
} // namespace monopoly
