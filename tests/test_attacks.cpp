#include <cstdlib>
#include <random>

#include "check.hpp"
#include "chess/board/attacks.hpp"
#include "chess/core/fen.hpp"

namespace {

using namespace chess;

// Independent reference: decide square by square from the geometry of the move.
bool path_is_clear(Square from, Square to, Bitboard occupied) {
    const int file_step = (file_of(to) > file_of(from)) - (file_of(to) < file_of(from));
    const int rank_step = (rank_of(to) > rank_of(from)) - (rank_of(to) < rank_of(from));
    for (Square s = from + rank_step * file_count + file_step; s != to;
         s += rank_step * file_count + file_step) {
        if (test_bit(occupied, s)) {
            return false;
        }
    }
    return true;
}

void check_square(Square from, Bitboard occupied) {
    for (Square to = 0; to < square_count; ++to) {
        const int df = file_of(to) - file_of(from);
        const int dr = rank_of(to) - rank_of(from);
        const int af = std::abs(df);
        const int ar = std::abs(dr);
        const bool moved = from != to;
        const bool diagonal = moved && af == ar && path_is_clear(from, to, occupied);
        const bool straight = moved && (af == 0 || ar == 0) && path_is_clear(from, to, occupied);

        CHECK(test_bit(knight_attacks(from), to) == (af * ar == 2));
        CHECK(test_bit(king_attacks(from), to) == (moved && af <= 1 && ar <= 1));
        CHECK(test_bit(pawn_attacks(Color::White, from), to) == (af == 1 && dr == 1));
        CHECK(test_bit(pawn_attacks(Color::Black, from), to) == (af == 1 && dr == -1));
        CHECK(test_bit(bishop_attacks(from, occupied), to) == diagonal);
        CHECK(test_bit(rook_attacks(from, occupied), to) == straight);
        CHECK(test_bit(queen_attacks(from, occupied), to) == (diagonal || straight));
    }
}

}  // namespace

int main() {
    std::mt19937_64 random{2026};  // Fixed seed, so failures are reproducible.
    for (Square from = 0; from < square_count; ++from) {
        check_square(from, empty_bitboard);
        check_square(from, ~empty_bitboard);
        for (int i = 0; i < 100; ++i) {
            check_square(from, random() & random());
        }
    }

    const auto board = starting_position().board;
    CHECK(is_square_attacked(board, *parse_square("f3"), Color::White));
    CHECK(!is_square_attacked(board, *parse_square("e4"), Color::White));
    CHECK(is_square_attacked(board, *parse_square("f6"), Color::Black));
    CHECK(!is_in_check(board, Color::White));
    const auto checked = parse_fen("4k3/8/8/8/1b6/8/8/4K3 w - - 0 1").position;
    CHECK(checked.has_value());
    CHECK(is_in_check(checked->board, Color::White));
    CHECK(!is_in_check(checked->board, Color::Black));

    CHECK(pop_count(queen_attacks(27, empty_bitboard)) == 27);  // d4
    CHECK(pop_count(knight_attacks(0)) == 2);                   // a1
}
