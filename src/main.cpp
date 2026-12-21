#include "core/game_engine.hpp"

#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {
    template <typename UInt>
    UInt parse_unsigned(std::string_view text, const char* name) {
        UInt value{};
        const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
        if (result.ec != std::errc{} || result.ptr != text.data() + text.size()) {
            throw std::invalid_argument(std::string("Invalid ") + name);
        }
        return value;
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc > 5) {
            throw std::invalid_argument("Too many arguments");
        }

        monopoly::GameConfig config;
        std::uint64_t turns = 100;
        std::uint64_t seed = 42;

        if (argc > 1) config.player_count = parse_unsigned<std::size_t>(argv[1], "player count");
        if (argc > 2) turns = parse_unsigned<std::uint64_t>(argv[2], "turn count");
        if (argc > 3) seed = parse_unsigned<std::uint64_t>(argv[3], "seed");
        if (argc > 4) config.board_size = parse_unsigned<std::uint32_t>(argv[4], "board size");

        monopoly::MtRandomSource random(seed);
        monopoly::GameEngine game(config, random);

        std::cout << "V0: players=" << config.player_count
                  << ", board=" << config.board_size << ", seed=" << seed << '\n';

        for (std::uint64_t i = 0; i < turns; ++i) {
            const auto turn = game.play_turn();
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

        std::cout << "\nFinal state:\n";
        for (const auto& player : game.state().players) {
            std::cout << "Player " << player.id << ": position=" << player.position
                      << ", turns=" << player.personal_turns
                      << ", laps=" << player.completed_laps << '\n';
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\nUsage: monopoly_simulation [players] [turns] [seed] [board_size]\n";
        return 1;
    }
}
