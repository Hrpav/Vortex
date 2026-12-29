#include "check.hpp"
#include "chess/board/bitboard.hpp"

int main() {
    using namespace chess;

    CHECK(square_bit(0) == 1);
    CHECK(square_bit(63) == 0x8000000000000000ULL);

    Bitboard board = empty_bitboard;
    set_bit(board, 63);
    set_bit(board, 0);
    set_bit(board, 28);
    set_bit(board, 28);
    CHECK(pop_count(board) == 3);
    CHECK(test_bit(board, 28));
    CHECK(!test_bit(board, 27));
    CHECK(lsb(board) == 0);

    CHECK(pop_lsb(board) == 0);
    CHECK(pop_lsb(board) == 28);
    CHECK(pop_lsb(board) == 63);
    CHECK(board == empty_bitboard);

    set_bit(board, 5);
    clear_bit(board, 5);
    clear_bit(board, 5);
    CHECK(board == empty_bitboard);
    CHECK(pop_count(~empty_bitboard) == 64);
}
