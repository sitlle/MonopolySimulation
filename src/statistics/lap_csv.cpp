#include "statistics/lap_csv.hpp"

#include <ostream>
#include <stdexcept>

namespace monopoly {
    namespace {
        void write_csv_text(std::ostream &output, std::string_view value) {
            if (value.find_first_of(",\"\r\n") == std::string_view::npos) {
                output << value;
                return;
            }
            output << '"';
            for (const char ch: value) {
                if (ch == '"') {
                    output << '"';
                }
                output << ch;
            }
            output << '"';
        }
    }

    void write_lap_csv_header(std::ostream &output) {
        output << "version,player_count,board_size,seed,trial_id,player_id,observed_personal_turns,"
                "finished,personal_turn,global_turn,finish_rank,first_player_id\n";
        if (!output) {
            throw std::runtime_error("Failed to write CSV header");
        }
    }

    void write_lap_csv_rows(std::ostream &output, const LapCsvMetadata &metadata,
                            const LapStatistics &statistics) {
        const auto &players = statistics.players();
        const auto first_player_id = statistics.first_player_id();
        for (std::size_t i = 0; i < players.size(); ++i) {
            const auto &player = players[i];
            write_csv_text(output, metadata.version);
            output << ',' << players.size() << ',' << metadata.board_size << ','
                    << metadata.seed << ',' << metadata.trial_id << ',' << i + 1 << ','
                    << player.observed_personal_turns << ',' << (player.first_finish ? 1 : 0) << ',';
            if (player.first_finish) {
                const auto &finish = *player.first_finish;
                output << finish.personal_turn << ',' << finish.global_turn << ',' << finish.finish_rank;
            } else {
                output << ",,";
            }
            output << ',';
            if (first_player_id) {
                output << *first_player_id;
            }
            output << '\n';
        }
        if (!output) {
            throw std::runtime_error("Failed to write CSV rows");
        }
    }
} // namespace monopoly
