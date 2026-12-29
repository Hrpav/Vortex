#include "check.hpp"
#include "chess/board/board.hpp"
#include "chess/core/fen.hpp"

namespace {

using namespace chess;

// The bitboards must describe exactly the same placement as the square lookup.
void check_consistent(const Board& board) {
    for (Square square = 0; square < square_count; ++square) {
        const auto piece = board.piece_at(square);
        for (const auto color : {Color::White, Color::Black}) {
            CHECK(test_bit(board.occupancy(color), square) == (piece && piece->color == color));
            for (int type = 0; type < piece_type_count; ++type) {
                const Piece wanted{color, static_cast<PieceType>(type)};
                CHECK(test_bit(board.pieces(color, wanted.type), square) == (piece == wanted));
            }
        }
        CHECK(test_bit(board.occupancy(), square) == piece.has_value());
    }
}

}  // namespace

int main() {
    const auto start = starting_position().board;
    check_consistent(start);
    CHECK(pop_count(start.occupancy()) == 32);
    CHECK(start.occupancy(Color::White) == 0x000000000000FFFFULL);
    CHECK(start.occupancy(Color::Black) == 0xFFFF000000000000ULL);
    CHECK(start.pieces(Color::White, PieceType::Pawn) == 0x000000000000FF00ULL);

    Board board;
    CHECK(board.occupancy() == empty_bitboard);
    board.put(12, {Color::White, PieceType::Knight});
    board.put(12, {Color::Black, PieceType::Queen});  // replaces the knight
    check_consistent(board);
    CHECK(board.pieces(Color::White, PieceType::Knight) == empty_bitboard);
    board.remove(12);
    board.remove(12);
    check_consistent(board);
    CHECK(board == Board{});
}
