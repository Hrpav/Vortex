#pragma once

#include <cstdint>
#include <optional>

#include "chess/core/position.hpp"
#include "chess/movegen/move.hpp"

namespace chess {

// What make_move overwrites and unmake_move cannot work out from the move itself.
struct UndoState {
    std::optional<Piece> captured;
    std::uint8_t castling_rights = 0;
    std::optional<Square> en_passant;
    int halfmove_clock = 0;
};

// Plays a move in place. The move must have been generated for this position.
[[nodiscard]] UndoState make_move(Position& position, Move move) noexcept;

// Takes back the last move, given the value make_move returned for it.
void unmake_move(Position& position, Move move, const UndoState& undo) noexcept;

}  // namespace chess
