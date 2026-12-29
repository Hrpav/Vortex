#include "chess/board/board_printer.hpp"

namespace chess {

std::string board_diagram(const Position& position) {
    std::string out;
    for (int rank = rank_count - 1; rank >= 0; --rank) {
        out += std::to_string(rank + 1);
        for (int file = 0; file < file_count; ++file) {
            const auto piece = position.piece_at(make_square(file, rank));
            out += ' ';
            out += piece ? piece_to_char(*piece) : '.';
        }
        out += '\n';
    }
    out += "  a b c d e f g h\n";
    return out;
}

}  // namespace chess
