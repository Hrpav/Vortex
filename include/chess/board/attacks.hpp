#pragma once

#include "chess/board/bitboard.hpp"
#include "chess/board/board.hpp"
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

// True if any piece of color `attacker` attacks the square.
[[nodiscard]] bool is_square_attacked(const Board& board, Square square, Color attacker) noexcept;

// True if the king of this color is attacked. The board must hold exactly one such king.
[[nodiscard]] bool is_in_check(const Board& board, Color color) noexcept;

}  // namespace chess
