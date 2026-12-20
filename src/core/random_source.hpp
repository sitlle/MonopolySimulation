#pragma once

#include <cstdint>
#include <random>

namespace monopoly {
    struct DiceRoll {
        std::uint32_t first;
        std::uint32_t second;

        [[nodiscard]] std::uint32_t sum() const noexcept {
            return first + second;
        }

        [[nodiscard]] bool is_double() const noexcept {
            return first == second;
        }

        [[nodiscard]] bool is_valid() const noexcept {
            return first >= 1 && first <= 6 && second >= 1 && second <= 6;
        }
    };

    class RandomSource {
    public:
        virtual ~RandomSource() = default;

        virtual DiceRoll roll_dice() = 0;
    };

    class MtRandomSource final : public RandomSource {
    public:
        explicit MtRandomSource(std::uint64_t seed);

        DiceRoll roll_dice() override;

    private:
        std::mt19937_64 generator_;
        std::uniform_int_distribution<std::uint32_t> die_{1, 6};
    };
} // namespace monopoly
