#include "core/board.hpp"

#include <stdexcept>

namespace monopoly {
    Board::Board(std::uint32_t size) : size_(size) {
        if (size == 0) {
            throw std::invalid_argument("Board size must be positive");
        }
    }

    std::uint32_t Board::size() const noexcept {
        return size_;
    }

    Movement Board::move_forward(std::uint32_t position, std::uint32_t steps) const {
        if (position >= size_) {
            throw std::out_of_range("Position is outside the board");
        }

        const auto distance = static_cast<std::uint64_t>(position) + steps;
        return {
            .from = position,
            .to = static_cast<std::uint32_t>(distance % size_),
            .start_crossings = distance / size_
        };
    }
} // namespace monopoly
