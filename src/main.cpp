#include <iostream>

#include "chess/board/board_printer.hpp"
#include "chess/core/engine_info.hpp"
#include "chess/core/fen.hpp"

// Usage: vortex ["<FEN>"]. Shows the starting position when no FEN is given.
int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "usage: vortex [\"<FEN>\"]\n";
        return 1;
    }

    auto position = chess::starting_position();
    if (argc == 2) {
        const auto result = chess::parse_fen(argv[1]);
        if (!result.position) {
            std::cerr << "invalid FEN: " << result.error << '\n';
            return 1;
        }
        position = *result.position;
    }

    std::cout << chess::startup_message() << "\n\n"
              << chess::board_diagram(position) << '\n'
              << "FEN: " << chess::to_fen(position) << '\n';
    return 0;
}
