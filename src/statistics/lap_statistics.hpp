#pragma once

#include "events/event_bus.hpp"

#include <optional>
#include <vector>

namespace monopoly {
    struct FirstLapFinish {
        std::uint64_t personal_turn;
        std::uint64_t global_turn;
        std::size_t finish_rank;
    };

    struct PlayerLapStatistics {
        std::uint64_t observed_personal_turns = 0;
        std::optional<FirstLapFinish> first_finish;
    };

    class LapStatistics final : public EventObserver {
    public:
        explicit LapStatistics(std::size_t player_count);

        void on_event(const GameEvent &event) override;

        [[nodiscard]] const std::vector<PlayerLapStatistics> &players() const noexcept;

        [[nodiscard]] const std::vector<std::size_t> &finish_order() const noexcept;

        [[nodiscard]] std::optional<std::size_t> first_player_id() const noexcept;

        [[nodiscard]] bool all_finished() const noexcept;

    private:
        std::vector<PlayerLapStatistics> players_;
        std::vector<std::size_t> finish_order_;
    };
} // namespace monopoly
