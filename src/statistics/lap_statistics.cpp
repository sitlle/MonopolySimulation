#include "statistics/lap_statistics.hpp"

#include <stdexcept>

namespace monopoly {
    LapStatistics::LapStatistics(std::size_t player_count) : players_(player_count) {
        if (player_count == 0) {
            throw std::invalid_argument("Player count must be > 0");
        }
        finish_order_.reserve(player_count);
    }

    void LapStatistics::on_event(const GameEvent &event) {
        if (const auto *passed = std::get_if<StartPassed>(&event)) {
            auto &player = players_.at(passed->context.player_id - 1);
            if (passed->crossings > 0 && !player.first_finish) {
                finish_order_.push_back(passed->context.player_id);
                player.first_finish = FirstLapFinish{
                    passed->context.personal_turn,
                    passed->context.global_turn,
                    finish_order_.size()
                };
            }
        } else if (const auto *finished = std::get_if<TurnFinished>(&event)) {
            players_.at(finished->context.player_id - 1).observed_personal_turns =
                    finished->context.personal_turn;
        }
    }

    const std::vector<PlayerLapStatistics> &LapStatistics::players() const noexcept {
        return players_;
    }

    const std::vector<std::size_t> &LapStatistics::finish_order() const noexcept {
        return finish_order_;
    }

    std::optional<std::size_t> LapStatistics::first_player_id() const noexcept {
        if (finish_order_.empty()) {
            return std::nullopt;
        }
        return finish_order_.front();
    }

    bool LapStatistics::all_finished() const noexcept {
        return finish_order_.size() == players_.size();
    }
} // namespace monopoly
