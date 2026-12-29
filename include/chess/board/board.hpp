#pragma once

#include <array>
#include <cstddef>
#include <optional>

#include "chess/board/bitboard.hpp"
#include "chess/core/types.hpp"

namespace chess {

// Piece placement, held both as bitboards (for set operations) and as one entry per square
// (for fast lookup). put() and remove() are the only mutators, so the two cannot disagree.
class Board {
public:
    // Places a piece, replacing whatever was on the square. The square must be on the board.
    void put(Square square, Piece piece) noexcept;

    // Empties a square. Does nothing if it is already empty.
    void remove(Square square) noexcept;

    [[nodiscard]] std::optional<Piece> piece_at(Square square) const noexcept {
        return squares_[static_cast<std::size_t>(square)];
    }

    [[nodiscard]] Bitboard pieces(Color color, PieceType type) const noexcept {
        return pieces_[index(color)][static_cast<std::size_t>(type)];
    }

    [[nodiscard]] Bitboard occupancy(Color color) const noexcept {
        return occupancy_[index(color)];
    }

    [[nodiscard]] Bitboard occupancy() const noexcept {
        return occupancy_[0] | occupancy_[1];
    }

    friend bool operator==(const Board&, const Board&) = default;

private:
    [[nodiscard]] static std::size_t index(Color color) noexcept {
        return static_cast<std::size_t>(color);
    }

    std::array<std::optional<Piece>, square_count> squares_{};
    std::array<std::array<Bitboard, piece_type_count>, color_count> pieces_{};
    std::array<Bitboard, color_count> occupancy_{};
};

}  // namespace chess
