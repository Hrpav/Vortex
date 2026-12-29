#include "chess/board/board.hpp"

namespace chess {

void Board::put(Square square, Piece piece) noexcept {
    remove(square);
    squares_[static_cast<std::size_t>(square)] = piece;
    set_bit(pieces_[index(piece.color)][static_cast<std::size_t>(piece.type)], square);
    set_bit(occupancy_[index(piece.color)], square);
}

void Board::remove(Square square) noexcept {
    auto& entry = squares_[static_cast<std::size_t>(square)];
    if (!entry) {
        return;
    }
    clear_bit(pieces_[index(entry->color)][static_cast<std::size_t>(entry->type)], square);
    clear_bit(occupancy_[index(entry->color)], square);
    entry.reset();
}

}  // namespace chess
