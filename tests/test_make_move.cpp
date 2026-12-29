#include <string_view>

#include "check.hpp"
#include "chess/core/fen.hpp"
#include "chess/movegen/make_move.hpp"

namespace {

using namespace chess;

Position load(std::string_view fen) {
    const auto result = parse_fen(fen);
    CHECK(result.position.has_value());
    return result.position.value();
}

// Plays the move, compares the result, then checks that undo restores everything.
void expect(std::string_view before, Move move, std::string_view after) {
    const Position original = load(before);
    Position position = original;
    const auto undo = make_move(position, move);
    CHECK(to_fen(position) == after);
    CHECK(position == load(after));
    unmake_move(position, move, undo);
    CHECK(position == original);
}

Move move(std::string_view from, std::string_view to, MoveFlag flag = MoveFlag::Quiet) {
    return {parse_square(from).value(), parse_square(to).value(), flag};
}

}  // namespace

int main() {
    const auto* start = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    const auto* castles = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";

    expect(start, move("e2", "e4", MoveFlag::DoublePush),
           "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1");
    expect("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1", move("g8", "f6"),
           "rnbqkb1r/pppppppp/5n2/8/4P3/8/PPPP1PPP/RNBQKBNR w KQkq - 1 2");

    expect(castles, move("e1", "g1", MoveFlag::KingCastle), "r3k2r/8/8/8/8/8/8/R4RK1 b kq - 1 1");
    expect(castles, move("e1", "c1", MoveFlag::QueenCastle), "r3k2r/8/8/8/8/8/8/2KR3R b kq - 1 1");
    expect("r3k2r/8/8/8/8/8/8/R4RK1 b kq - 1 1", move("e8", "c8", MoveFlag::QueenCastle),
           "2kr3r/8/8/8/8/8/8/R4RK1 w - - 2 2");
    expect("r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1", move("e8", "g8", MoveFlag::KingCastle),
           "r4rk1/8/8/8/8/8/8/R3K2R w KQ - 1 2");

    // A rook that moves, or is captured, takes its castling right with it.
    expect(castles, move("h1", "h2"), "r3k2r/8/8/8/8/8/7R/R3K3 b Qkq - 1 1");
    expect(castles, move("a1", "a8", MoveFlag::Capture), "R3k2r/8/8/8/8/8/8/4K2R b Kk - 0 1");

    expect("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 2", move("e5", "d6", MoveFlag::EnPassant),
           "4k3/8/3P4/8/8/8/8/4K3 b - - 0 2");
    expect("4k3/8/8/8/3Pp3/8/8/4K3 b - d3 0 2", move("e4", "d3", MoveFlag::EnPassant),
           "4k3/8/8/8/8/3p4/8/4K3 w - - 0 3");

    expect("3rk3/2P5/8/8/8/8/8/4K3 w - - 5 9", move("c7", "c8", MoveFlag::KnightPromotion),
           "2Nrk3/8/8/8/8/8/8/4K3 b - - 0 9");
    expect("3rk3/2P5/8/8/8/8/8/4K3 w - - 0 1", move("c7", "d8", MoveFlag::QueenPromotionCapture),
           "3Qk3/8/8/8/8/8/8/4K3 b - - 0 1");
}
