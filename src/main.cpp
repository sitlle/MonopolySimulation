#include "core/game_engine.hpp"
#include "statistics/lap_csv.hpp"
#include "statistics/lap_statistics.hpp"

#include <charconv>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {
    struct RunOptions {
        std::string version = "V0";
        monopoly::GameConfig config;
        std::optional<std::uint64_t> turn_limit = 100;
        std::uint64_t seed = 42;
        std::optional<std::string> csv_path;
    };

    template<typename UInt>
    UInt parse_unsigned(std::string_view text, const char *name) {
        UInt value{};
        const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
        if (result.ec != std::errc{} || result.ptr != text.data() + text.size()) {
            throw std::invalid_argument(std::string("Invalid ") + name);
        }
        return value;
    }

    RunOptions parse_arguments(int argc, char *argv[]) {
        RunOptions options;
        int arg = 1;
        if (arg < argc && std::string_view(argv[arg]).starts_with("V")) {
            options.version = argv[arg++];
            if (options.version != "V0") {
                throw std::invalid_argument("Unsupported version: " + options.version);
            }
        }
        if (argc - arg > 5) {
            throw std::invalid_argument("Too many arguments");
        }

        if (arg < argc) {
            options.config.player_count = parse_unsigned<std::size_t>(argv[arg++], "player count");
        }
        if (arg < argc) {
            const std::string_view turn_limit = argv[arg++];
            if (turn_limit == "all") {
                options.turn_limit.reset();
            } else {
                options.turn_limit = parse_unsigned<std::uint64_t>(turn_limit, "turn count");
            }
        }
        if (arg < argc) {
            options.seed = parse_unsigned<std::uint64_t>(argv[arg++], "seed");
        }
        if (arg < argc) {
            options.config.board_size = parse_unsigned<std::uint32_t>(argv[arg++], "board size");
        }
        if (arg < argc) {
            options.csv_path = argv[arg];
        }
        return options;
    }

    void print_turn(const monopoly::TurnResult &turn) {
        std::cout << "Turn " << turn.global_turn << " (round " << turn.round
                << "): player " << turn.player_id << " / personal turn "
                << turn.personal_turn << ", dice=" << turn.dice.first << '+'
                << turn.dice.second << ", " << turn.movement.from << " -> "
                << turn.movement.to;
        if (turn.movement.start_crossings != 0) {
            std::cout << ", start crossings=" << turn.movement.start_crossings;
        }
        std::cout << '\n';
    }

    void play_game(monopoly::GameEngine &game, const monopoly::LapStatistics &statistics,
                   std::optional<std::uint64_t> turn_limit) {
        while (turn_limit ? game.state().completed_turns < *turn_limit : !statistics.all_finished()) {
            print_turn(game.play_turn());
        }
    }

    void print_final_state(const monopoly::GameState &state) {
        std::cout << "\nFinal state:\n";
        for (const auto &player: state.players) {
            std::cout << "Player " << player.id << ": position=" << player.position
                    << ", turns=" << player.personal_turns
                    << ", laps=" << player.completed_laps << '\n';
        }
    }

    void print_lap_statistics(const monopoly::LapStatistics &statistics) {
        std::cout << "\nFirst lap:\n";
        for (std::size_t i = 0; i < statistics.players().size(); ++i) {
            const auto &player = statistics.players()[i];
            std::cout << "Player " << i + 1 << ": ";
            if (player.first_finish) {
                const auto &finish = *player.first_finish;
                std::cout << "T=" << finish.personal_turn << ", global turn=" << finish.global_turn
                        << ", rank=" << finish.finish_rank << '\n';
            } else {
                std::cout << "not finished after " << player.observed_personal_turns << " personal turns\n";
            }
        }
        if (const auto first = statistics.first_player_id()) {
            std::cout << "First player to complete a lap: " << *first << '\n';
        }
    }

    void save_csv(const std::string &path, const monopoly::LapCsvMetadata &metadata,
                  const monopoly::LapStatistics &statistics) {
        std::ofstream output(path);
        if (!output) {
            throw std::runtime_error("Cannot open CSV output");
        }
        monopoly::write_lap_csv_header(output);
        monopoly::write_lap_csv_rows(output, metadata, statistics);
        output.close();
        if (!output) {
            throw std::runtime_error("Failed to close CSV output");
        }
        std::cout << "CSV saved to " << path << '\n';
    }

    void run_simulation(const RunOptions &options) {
        monopoly::MtRandomSource random(options.seed);
        monopoly::LapStatistics statistics(options.config.player_count);
        monopoly::EventBus events;
        events.subscribe(statistics);
        monopoly::GameEngine game(options.config, random, &events);

        std::cout << options.version << ": players=" << options.config.player_count
                << ", board=" << options.config.board_size << ", seed=" << options.seed << '\n';
        play_game(game, statistics, options.turn_limit);
        print_final_state(game.state());
        print_lap_statistics(statistics);
        if (options.csv_path) {
            save_csv(*options.csv_path, {options.version, options.config.board_size, options.seed, 1}, statistics);
        }
    }
}

int main(int argc, char *argv[]) {
    try {
        run_simulation(parse_arguments(argc, argv));
        return 0;
    } catch (const std::exception &error) {
        std::cerr << error.what()
                << "\nUsage: monopoly_simulation [version] [players] [turns|all] [seed] [board_size] [csv_path]\n";
        return 1;
    }
}
