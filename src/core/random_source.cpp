#include "core/random_source.hpp"

namespace monopoly {
    MtRandomSource::MtRandomSource(std::uint64_t seed) : generator_(seed) {
    }

    DiceRoll MtRandomSource::roll_dice() {
        return {die_(generator_), die_(generator_)};
    }
} // namespace monopoly
