#include "chess/movegen/movegen.hpp"

#include "chess/board/attacks.hpp"
#include "chess/movegen/make_move.hpp"

namespace chess {

namespace {

// Adds one pawn move, expanded into the four promotions on the last rank.
void add_pawn_move(MoveList& moves, Square from, Square to, bool capture) noexcept {
    if (rank_of(to) != 0 && rank_of(to) != rank_count - 1) {
        moves.add({from, to, capture ? MoveFlag::Capture : MoveFlag::Quiet});
        return;
    }
    const auto first = capture ? MoveFlag::KnightPromotionCapture : MoveFlag::KnightPromotion;
    for (int offset = 0; offset < 4; ++offset) {
        moves.add({from, to, static_cast<MoveFlag>(static_cast<int>(first) + offset)});
    }
}

void generate_pawn_moves(const Position& position, MoveList& moves) noexcept {
    const Board& board = position.board;
    const Color us = position.side_to_move;
    const int forward = us == Color::White ? file_count : -file_count;
    const int start_rank = us == Color::White ? 1 : rank_count - 2;
    const Bitboard occupied = board.occupancy();

    for (Bitboard pawns = board.pieces(us, PieceType::Pawn); pawns != 0;) {
        const Square from = pop_lsb(pawns);

        const Square one = from + forward;
        if (!test_bit(occupied, one)) {
            add_pawn_move(moves, from, one, false);
            if (rank_of(from) == start_rank && !test_bit(occupied, one + forward)) {
                moves.add({from, one + forward, MoveFlag::DoublePush});
            }
        }

        for (Bitboard targets = pawn_attacks(us, from) & board.occupancy(opposite(us));
             targets != 0;) {
            add_pawn_move(moves, from, pop_lsb(targets), true);
        }

        if (position.en_passant && test_bit(pawn_attacks(us, from), *position.en_passant)) {
            moves.add({from, *position.en_passant, MoveFlag::EnPassant});
        }
    }
}

Bitboard piece_attacks(PieceType type, Square square, Bitboard occupied) noexcept {
    switch (type) {
        case PieceType::Knight:
            return knight_attacks(square);
        case PieceType::Bishop:
            return bishop_attacks(square, occupied);
        case PieceType::Rook:
            return rook_attacks(square, occupied);
        case PieceType::Queen:
            return queen_attacks(square, occupied);
        case PieceType::King:
            return king_attacks(square);
        case PieceType::Pawn:  // Pawns are generated separately.
            break;
    }
    return empty_bitboard;
}

void generate_piece_moves(const Position& position, MoveList& moves) noexcept {
    const Board& board = position.board;
    const Color us = position.side_to_move;
    const Bitboard theirs = board.occupancy(opposite(us));

    for (const auto type : {PieceType::Knight, PieceType::Bishop, PieceType::Rook, PieceType::Queen,
                            PieceType::King}) {
        for (Bitboard pieces = board.pieces(us, type); pieces != 0;) {
            const Square from = pop_lsb(pieces);
            Bitboard targets = piece_attacks(type, from, board.occupancy()) & ~board.occupancy(us);
            while (targets != 0) {
                const Square to = pop_lsb(targets);
                moves.add({from, to, test_bit(theirs, to) ? MoveFlag::Capture : MoveFlag::Quiet});
            }
        }
    }
}

// A king may not castle out of or through check. Landing in check is rejected by the
// legality filter, like any other king move.
void generate_castling_moves(const Position& position, MoveList& moves) noexcept {
    const Board& board = position.board;
    const Color us = position.side_to_move;
    const Color them = opposite(us);
    const bool white = us == Color::White;
    const int rank = white ? 0 : rank_count - 1;
    const Square king = make_square(4, rank);

    if (board.piece_at(king) != Piece{us, PieceType::King} ||
        is_square_attacked(board, king, them)) {
        return;
    }

    const Piece rook{us, PieceType::Rook};
    const auto empty = [&](int file) { return !board.piece_at(make_square(file, rank)); };
    const auto safe = [&](int file) {
        return !is_square_attacked(board, make_square(file, rank), them);
    };

    if ((position.castling_rights & (white ? white_king_side : black_king_side)) != 0 &&
        board.piece_at(make_square(7, rank)) == rook && empty(5) && empty(6) && safe(5)) {
        moves.add({king, make_square(6, rank), MoveFlag::KingCastle});
    }
    if ((position.castling_rights & (white ? white_queen_side : black_queen_side)) != 0 &&
        board.piece_at(make_square(0, rank)) == rook && empty(1) && empty(2) && empty(3) &&
        safe(3)) {
        moves.add({king, make_square(2, rank), MoveFlag::QueenCastle});
    }
}

}  // namespace

MoveList generate_pseudo_legal_moves(const Position& position) noexcept {
    MoveList moves;
    generate_pawn_moves(position, moves);
    generate_piece_moves(position, moves);
    generate_castling_moves(position, moves);
    return moves;
}

// Plays each pseudo-legal move and keeps it if the king is safe afterwards. This covers
// pins, check evasions and the en passant discovered check with one rule. A pin-aware
// generator would be faster and can replace it later.
MoveList generate_legal_moves(const Position& position) noexcept {
    Position scratch = position;
    MoveList legal;
    for (const Move move : generate_pseudo_legal_moves(position)) {
        const auto undo = make_move(scratch, move);
        if (!is_in_check(scratch.board, position.side_to_move)) {
            legal.add(move);
        }
        unmake_move(scratch, move, undo);
    }
    return legal;
}

GameState game_state(const Position& position) noexcept {
    if (!generate_legal_moves(position).empty()) {
        return GameState::Ongoing;
    }
    return is_in_check(position.board, position.side_to_move) ? GameState::Checkmate
                                                              : GameState::Stalemate;
}

std::optional<Move> parse_uci_move(const Position& position, std::string_view text) {
    for (const Move move : generate_legal_moves(position)) {
        if (to_uci(move) == text) {
            return move;
        }
    }
    return std::nullopt;
}

}  // namespace chess
