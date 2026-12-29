#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

#include "chess/core/types.hpp"

namespace chess {

// Bit flags for the castling moves that are still allowed.
enum CastlingRight : std::uint8_t {
    white_king_side = 1,
    white_queen_side = 2,
    black_king_side = 4,
    black_queen_side = 8,
};

// Everything a FEN string describes. A default Position is an empty board, White to move.
struct Position {
    std::array<std::optional<Piece>, square_count> board{};
    Color side_to_move = Color::White;
    std::uint8_t castling_rights = 0;
    std::optional<Square> en_passant;
    int halfmove_clock = 0;
    int fullmove_number = 1;

    // The square must be on the board.
    [[nodiscard]] std::optional<Piece> piece_at(Square square) const noexcept {
        return board[static_cast<std::size_t>(square)];
    }

    friend bool operator==(const Position&, const Position&) = default;
};

}  // namespace chess
