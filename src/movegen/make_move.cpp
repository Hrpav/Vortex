#include "chess/movegen/make_move.hpp"

#include <cassert>

namespace chess {

namespace {

struct RookMove {
    Square from;
    Square to;
};

// Where the rook goes when the king castles to `king_to`.
RookMove castling_rook(Square king_to, MoveFlag flag) noexcept {
    if (flag == MoveFlag::KingCastle) {
        return {king_to + 1, king_to - 1};
    }
    return {king_to - 2, king_to + 1};
}

// The en passant victim is not on the destination square but one step behind it.
Square capture_square(Move move, Color mover) noexcept {
    if (move.flag() != MoveFlag::EnPassant) {
        return move.to();
    }
    return mover == Color::White ? move.to() - file_count : move.to() + file_count;
}

// Rights lost when a move starts or ends on this square.
std::uint8_t rights_lost(Square square) noexcept {
    switch (square) {
        case make_square(0, 0):
            return white_queen_side;
        case make_square(4, 0):
            return white_king_side | white_queen_side;
        case make_square(7, 0):
            return white_king_side;
        case make_square(0, 7):
            return black_queen_side;
        case make_square(4, 7):
            return black_king_side | black_queen_side;
        case make_square(7, 7):
            return black_king_side;
        default:
            return 0;
    }
}

void move_piece(Board& board, Square from, Square to) noexcept {
    const auto piece = board.piece_at(from);
    assert(piece);
    board.remove(from);
    board.put(to, *piece);  // NOLINT(bugprone-unchecked-optional-access)
}

}  // namespace

UndoState make_move(Position& position, Move move) noexcept {
    Board& board = position.board;
    const Color us = position.side_to_move;
    const auto moving = board.piece_at(move.from());
    assert(moving && moving->color == us);
    const bool pawn_move = moving && moving->type == PieceType::Pawn;

    const Square captured_on = capture_square(move, us);
    const UndoState undo{move.is_capture() ? board.piece_at(captured_on) : std::nullopt,
                         position.castling_rights, position.en_passant, position.halfmove_clock};

    if (move.is_capture()) {
        board.remove(captured_on);
    }
    move_piece(board, move.from(), move.to());
    if (const auto promotion = move.promotion()) {
        board.put(move.to(), {us, *promotion});
    }
    if (move.flag() == MoveFlag::KingCastle || move.flag() == MoveFlag::QueenCastle) {
        const auto rook = castling_rook(move.to(), move.flag());
        move_piece(board, rook.from, rook.to);
    }

    position.castling_rights &=
        static_cast<std::uint8_t>(~(rights_lost(move.from()) | rights_lost(move.to())));
    position.en_passant.reset();
    if (move.flag() == MoveFlag::DoublePush) {
        position.en_passant = (move.from() + move.to()) / 2;  // The square passed over.
    }
    position.halfmove_clock = pawn_move || move.is_capture() ? 0 : position.halfmove_clock + 1;
    if (us == Color::Black) {
        ++position.fullmove_number;
    }
    position.side_to_move = opposite(us);
    return undo;
}

void unmake_move(Position& position, Move move, const UndoState& undo) noexcept {
    Board& board = position.board;
    const Color us = opposite(position.side_to_move);  // The side that made the move.

    if (move.flag() == MoveFlag::KingCastle || move.flag() == MoveFlag::QueenCastle) {
        const auto rook = castling_rook(move.to(), move.flag());
        move_piece(board, rook.to, rook.from);
    }
    if (move.promotion()) {
        board.put(move.to(), {us, PieceType::Pawn});
    }
    move_piece(board, move.to(), move.from());
    if (undo.captured) {
        board.put(capture_square(move, us), *undo.captured);
    }

    position.castling_rights = undo.castling_rights;
    position.en_passant = undo.en_passant;
    position.halfmove_clock = undo.halfmove_clock;
    if (us == Color::Black) {
        --position.fullmove_number;
    }
    position.side_to_move = us;
}

}  // namespace chess
