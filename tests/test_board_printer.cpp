#include "check.hpp"
#include "chess/board/board_printer.hpp"
#include "chess/core/fen.hpp"

int main() {
    const auto* expected =
        "8 r n b q k b n r\n"
        "7 p p p p p p p p\n"
        "6 . . . . . . . .\n"
        "5 . . . . . . . .\n"
        "4 . . . . . . . .\n"
        "3 . . . . . . . .\n"
        "2 P P P P P P P P\n"
        "1 R N B Q K B N R\n"
        "  a b c d e f g h\n";
    CHECK(chess::board_diagram(chess::starting_position()) == expected);
}
