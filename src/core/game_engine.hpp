#pragma once

#include "core/board.hpp"
#include "core/game_config.hpp"
#include "core/game_state.hpp"
#include "core/random_source.hpp"
#include "events/event_bus.hpp"

namespace monopoly {
    // Snapshot of one complete V0 personal turn. All turn numbers are 1-based.
    struct TurnResult {
        std::size_t player_id;
        std::uint64_t personal_turn;
        std::uint64_t global_turn;
        std::uint64_t round;
        DiceRoll dice;
        Movement movement;
    };

    class GameEngine {
    public:
        // The injected random source and optional event bus must outlive this engine.
        GameEngine(GameConfig config, RandomSource &random, EventBus *events = nullptr);

        GameEngine(const GameEngine &) = delete;

        GameEngine &operator=(const GameEngine &) = delete;

        const GameConfig &config() const noexcept;

        const GameState &state() const noexcept;

        // Execute one personal turn; V0 always consists of exactly one roll.
        TurnResult play_turn();

    private:
        void advance_turn() noexcept;

        GameConfig config_;
        Board board_;
        RandomSource &random_;
        EventBus *events_;
        GameState state_;
    };
} // namespace monopoly
