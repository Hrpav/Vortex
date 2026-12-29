#pragma once

#include <bit>
#include <cstdint>

#include "chess/core/types.hpp"

namespace chess {

// One bit per square: bit 0 is a1, bit 63 is h8.
using Bitboard = std::uint64_t;

inline constexpr Bitboard empty_bitboard = 0;

// The square must be on the board.
[[nodiscard]] constexpr Bitboard square_bit(Square square) noexcept {
    return Bitboard{1} << square;
}

[[nodiscard]] constexpr bool test_bit(Bitboard board, Square square) noexcept {
    return (board & square_bit(square)) != 0;
}

constexpr void set_bit(Bitboard& board, Square square) noexcept {
    board |= square_bit(square);
}

constexpr void clear_bit(Bitboard& board, Square square) noexcept {
    board &= ~square_bit(square);
}

[[nodiscard]] constexpr int pop_count(Bitboard board) noexcept {
    return std::popcount(board);
}

// Lowest occupied square. The bitboard must not be empty.
[[nodiscard]] constexpr Square lsb(Bitboard board) noexcept {
    return std::countr_zero(board);
}

// Removes the lowest occupied square and returns it. The bitboard must not be empty.
constexpr Square pop_lsb(Bitboard& board) noexcept {
    const Square square = lsb(board);
    board &= board - 1;
    return square;
}

}  // namespace chess
