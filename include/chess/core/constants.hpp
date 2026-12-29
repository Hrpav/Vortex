#pragma once

#include <string_view>

#include "chess/core/types.hpp"

namespace chess {

inline constexpr std::string_view start_fen =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

// Material value in centipawns. The king is never traded, so it has no material value.
[[nodiscard]] constexpr int piece_value(PieceType type) noexcept {
    switch (type) {
        case PieceType::Pawn:
            return 100;
        case PieceType::Knight:
            return 320;
        case PieceType::Bishop:
            return 330;
        case PieceType::Rook:
            return 500;
        case PieceType::Queen:
            return 900;
        case PieceType::King:
            return 0;
    }
    return 0;
}

}  // namespace chess
