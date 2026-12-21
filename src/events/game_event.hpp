#pragma once

#include "core/board.hpp"
#include "core/random_source.hpp"

#include <cstddef>
#include <cstdint>
#include <variant>

namespace monopoly {
    struct TurnContext {
        std::size_t player_id;
        std::uint64_t personal_turn;
        std::uint64_t global_turn;
        std::uint64_t round;
    };

    struct TurnStarted {
        TurnContext context;
    };

    struct DiceRolled {
        TurnContext context;
        DiceRoll dice;
    };

    struct PlayerMoved {
        TurnContext context;
        Movement movement;
    };

    struct StartPassed {
        TurnContext context;
        std::uint64_t crossings;
    };

    struct TurnFinished {
        TurnContext context;
    };

    using GameEvent = std::variant<TurnStarted, DiceRolled, PlayerMoved, StartPassed, TurnFinished>;
} // namespace monopoly
