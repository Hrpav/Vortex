#include <string>

#include "check.hpp"
#include "chess/core/constants.hpp"
#include "chess/core/fen.hpp"

int main() {
    using namespace chess;

    const auto start = starting_position();
    CHECK(to_fen(start) == start_fen);
    CHECK(start.side_to_move == Color::White);
    CHECK(start.castling_rights == 15);
    CHECK(!start.en_passant);
    CHECK((start.piece_at(*parse_square("e1")) == Piece{Color::White, PieceType::King}));
    CHECK((start.piece_at(*parse_square("d8")) == Piece{Color::Black, PieceType::Queen}));
    CHECK(!start.piece_at(*parse_square("e4")));

    // Round trips, including the standard perft test positions.
    for (const auto* fen : {
             "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
             "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
             "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1",
             "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8",
             "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1",
             "rnbqkbnr/ppp1pppp/8/3p4/8/8/PPPPPPPP/RNBQKBNR w KQkq d6 0 2",
             "4k3/8/8/8/8/8/8/4K3 b - - 99 120",
         }) {
        const auto result = parse_fen(fen);
        CHECK(result.position.has_value());
        CHECK(result.error.empty());
        CHECK(to_fen(*result.position) == fen);
    }

    const auto short_form = parse_fen("4k3/8/8/8/8/8/8/4K3 w - -");
    CHECK(short_form.position.has_value());
    CHECK(to_fen(*short_form.position) == "4k3/8/8/8/8/8/8/4K3 w - - 0 1");

    for (const auto* fen : {
             "",
             "4k3/8/8/8/8/8/8/4K3 w -",                  // too few fields
             "4k3/8/8/8/8/8/8/4K3 w - - 0",              // five fields
             "4k3/8/8/8/8/8/4K3 w - - 0 1",              // seven ranks
             "4k3/8/8/8/8/8/8/8/4K3 w - - 0 1",          // nine ranks
             "4k3/9/8/8/8/8/8/4K3 w - - 0 1",            // bad digit
             "4k3/44/8/8/8/8/8/4K3 w - - 0 1",           // consecutive digits
             "4k3/pppppppp1/8/8/8/8/8/4K3 w - - 0 1",    // rank too long
             "4k3/7/8/8/8/8/8/4K3 w - - 0 1",            // rank too short
             "4k3/8/8/8/8/8/8/4X3 w - - 0 1",            // unknown piece
             "8/8/8/8/8/8/8/4K3 w - - 0 1",              // missing king
             "4k3/8/8/8/8/8/8/3KK3 w - - 0 1",           // two white kings
             "P3k3/8/8/8/8/8/8/4K3 w - - 0 1",           // pawn on last rank
             "4k3/8/8/8/8/8/8/4K3 x - - 0 1",            // bad side
             "4k3/8/8/8/8/8/8/4K3 w K - 0 1",            // no rook to castle with
             "4k3/8/8/8/8/8/8/4K2R w KK - 0 1",          // repeated right
             "4k3/8/8/8/8/8/8/4K3 w - e6 0 1",           // no pawn behind square
             "4k3/8/8/4p3/8/8/8/4K3 w - e3 0 1",         // wrong rank
             "4k3/8/8/8/8/8/8/4K3 w - - -1 1",           // negative clock
             "4k3/8/8/8/8/8/8/4K3 w - - 0 0",            // move number zero
             "4k3/8/8/8/8/8/8/4K3 w - - 0 1x",           // trailing text
             "4k3/8/8/8/8/8/8/4K3 w - - 99999999999 1",  // overflow
             "4k3/8/8/8/8/8/8/4K3 w - - 0 100001",       // counter too large
             "4k3/8/8/8/1b6/8/8/4K3 b - - 0 1",          // side that moved is in check
             "8/8/8/3kK3/8/8/8/8 w - - 0 1",             // kings touching
             "4k3/8/8/8/8/P7/PPPPPPPP/4K3 w - - 0 1",    // nine pawns
             "4k3/8/8/8/8/8/PPPPPPPP/QQ2K3 w - - 0 1",   // extra queen with all pawns
             "QQQQQQQQ/QQ6/8/8/8/8/k7/7K w - - 0 1",     // ten queens
         }) {
        const auto result = parse_fen(fen);
        CHECK(!result.position.has_value());
        CHECK(!result.error.empty());
    }
}
