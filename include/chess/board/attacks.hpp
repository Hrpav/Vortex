#pragma once

#include "chess/board/bitboard.hpp"
#include "chess/core/types.hpp"

namespace chess {

// Squares attacked by a piece standing on `square`, which must be on the board.
// Attacks include the first blocker whatever its color; callers mask out their own pieces.

[[nodiscard]] Bitboard pawn_attacks(Color color, Square square) noexcept;
[[nodiscard]] Bitboard knight_attacks(Square square) noexcept;
[[nodiscard]] Bitboard king_attacks(Square square) noexcept;

// Sliding pieces. `occupied` holds every piece on the board.
[[nodiscard]] Bitboard bishop_attacks(Square square, Bitboard occupied) noexcept;
[[nodiscard]] Bitboard rook_attacks(Square square, Bitboard occupied) noexcept;
[[nodiscard]] Bitboard queen_attacks(Square square, Bitboard occupied) noexcept;

}  // namespace chess
