#include "chess/movegen/move.hpp"

namespace chess {

std::string to_uci(Move move) {
    std::string text = square_name(move.from()) + square_name(move.to());
    if (const auto promotion = move.promotion()) {
        text += piece_to_char({Color::Black, *promotion});  // UCI uses lowercase.
    }
    return text;
}

}  // namespace chess
