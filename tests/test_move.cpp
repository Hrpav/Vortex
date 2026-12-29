#include "check.hpp"
#include "chess/movegen/move.hpp"
#include "chess/movegen/move_list.hpp"

int main() {
    using namespace chess;

    // Every from, to and flag survives packing and unpacking.
    for (Square from = 0; from < square_count; ++from) {
        for (Square to = 0; to < square_count; ++to) {
            for (const int value : {0, 1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15}) {
                const Move move{from, to, static_cast<MoveFlag>(value)};
                CHECK(move.from() == from);
                CHECK(move.to() == to);
                CHECK(move.flag() == static_cast<MoveFlag>(value));
                CHECK(Move::from_raw(move.raw()) == move);
                CHECK(move.is_capture() == ((value & 4) != 0));
                CHECK(move.promotion().has_value() == (value >= 8));
            }
        }
    }

    CHECK(to_uci(Move{12, 28, MoveFlag::DoublePush}) == "e2e4");
    CHECK(to_uci(Move{52, 60, MoveFlag::QueenPromotion}) == "e7e8q");
    CHECK(to_uci(Move{8, 1, MoveFlag::KnightPromotionCapture}) == "a2b1n");
    CHECK((Move{8, 0, MoveFlag::RookPromotion}.promotion() == PieceType::Rook));

    MoveList list;
    CHECK(list.empty());
    list.add(Move{12, 28});
    list.add(Move{6, 21});
    CHECK(list.size() == 2);
    CHECK(*list.begin() == (Move{12, 28}));
}
