#include <iostream>

#include "chess/board/attacks.hpp"
#include "chess/board/board_printer.hpp"
#include "chess/core/engine_info.hpp"
#include "chess/core/fen.hpp"
#include "chess/movegen/movegen.hpp"

namespace {

void print_status(const chess::Position& position) {
    switch (chess::game_state(position)) {
        case chess::GameState::Checkmate:
            std::cout << "Checkmate\n";
            return;
        case chess::GameState::Stalemate:
            std::cout << "Stalemate\n";
            return;
        case chess::GameState::Ongoing:
            break;
    }
    if (chess::is_in_check(position.board, position.side_to_move)) {
        std::cout << "Check\n";
    }
    const auto moves = chess::generate_legal_moves(position);
    std::cout << "Legal moves (" << moves.size() << "):";
    for (const auto move : moves) {
        std::cout << ' ' << chess::to_uci(move);
    }
    std::cout << '\n';
}

}  // namespace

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
    print_status(position);
    return 0;
}
