#include "core/game_engine.hpp"

#include <stdexcept>

namespace monopoly {
    GameEngine::GameEngine(GameConfig config, RandomSource &random, EventBus *events)
        : config_(config), board_(config.board_size), random_(random), events_(events) {
        if (config_.player_count == 0) {
            throw std::invalid_argument("Player count must be > 0");
        }

        state_.players.reserve(config_.player_count);
        for (std::size_t i = 0; i < config_.player_count; ++i) {
            state_.players.push_back(PlayerState{i + 1});
        }
    }

    const GameConfig &GameEngine::config() const noexcept {
        return config_;
    }

    const GameState &GameEngine::state() const noexcept {
        return state_;
    }

    TurnResult GameEngine::play_turn() {
        auto &player = state_.players[state_.current_player_index];
        const auto dice = random_.roll_dice();
        if (!dice.is_valid()) {
            throw std::logic_error("Random source returned invalid dice");
        }

        const auto movement = board_.move_forward(player.position, dice.sum());
        const TurnResult result{
            player.id,
            player.personal_turns + 1,
            state_.completed_turns + 1,
            state_.completed_rounds + 1,
            dice,
            movement
        };

        player.position = movement.to;
        player.completed_laps += movement.start_crossings;
        ++player.personal_turns;
        advance_turn();

        if (events_) {
            const TurnContext context{result.player_id, result.personal_turn, result.global_turn, result.round};
            events_->publish(TurnStarted{context});
            events_->publish(DiceRolled{context, dice});
            events_->publish(PlayerMoved{context, movement});
            if (movement.start_crossings > 0) {
                events_->publish(StartPassed{context, movement.start_crossings});
            }
            events_->publish(TurnFinished{context});
        }
        return result;
    }

    void GameEngine::advance_turn() noexcept {
        ++state_.completed_turns;
        ++state_.current_player_index;
        if (state_.current_player_index == state_.players.size()) {
            state_.current_player_index = 0;
            ++state_.completed_rounds;
        }
    }
} // namespace monopoly
