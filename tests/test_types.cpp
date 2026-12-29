#include "check.hpp"
#include "chess/core/constants.hpp"
#include "chess/core/types.hpp"

int main() {
    using namespace chess;

    CHECK(make_square(0, 0) == 0);
    CHECK(make_square(7, 7) == 63);
    CHECK(square_name(make_square(4, 3)) == "e4");
    for (Square square = 0; square < square_count; ++square) {
        CHECK(parse_square(square_name(square)) == square);
        CHECK(make_square(file_of(square), rank_of(square)) == square);
    }
    for (const auto* bad : {"", "e", "i1", "a0", "a9", "E4", "e44"}) {
        CHECK(!parse_square(bad));
    }

    for (const char letter : std::string_view{"PNBRQKpnbrqk"}) {
        const auto piece = piece_from_char(letter);
        CHECK(piece.has_value());
        CHECK(piece_to_char(*piece) == letter);
    }
    CHECK(!piece_from_char('x'));

    CHECK(opposite(Color::White) == Color::Black);
    CHECK(opposite(Color::Black) == Color::White);
    CHECK(piece_value(PieceType::Pawn) == 100);
    CHECK(piece_value(PieceType::Queen) > piece_value(PieceType::Rook));
}
