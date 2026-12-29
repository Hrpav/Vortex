#include "chess/board/attacks.hpp"

#include <array>
#include <cstddef>

namespace chess {

namespace {

struct Step {
    int file;
    int rank;
};

using Table = std::array<Bitboard, square_count>;

constexpr bool on_board(int file, int rank) noexcept {
    return file >= 0 && file < file_count && rank >= 0 && rank < rank_count;
}

// Attacks of a piece that jumps: one step in each direction, if it stays on the board.
template <std::size_t N>
constexpr Table leaper_table(const std::array<Step, N>& steps) noexcept {
    Table table{};
    for (Square square = 0; square < square_count; ++square) {
        for (const auto& step : steps) {
            const int file = file_of(square) + step.file;
            const int rank = rank_of(square) + step.rank;
            if (on_board(file, rank)) {
                set_bit(table[static_cast<std::size_t>(square)], make_square(file, rank));
            }
        }
    }
    return table;
}

constexpr Table knight_table = leaper_table(
    std::array<Step, 8>{{{1, 2}, {2, 1}, {2, -1}, {1, -2}, {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}}});
constexpr Table king_table = leaper_table(
    std::array<Step, 8>{{{0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}}});
constexpr Table white_pawn_table = leaper_table(std::array<Step, 2>{{{-1, 1}, {1, 1}}});
constexpr Table black_pawn_table = leaper_table(std::array<Step, 2>{{{-1, -1}, {1, -1}}});

// Walks each ray until it leaves the board or hits a piece. Simple and correct;
// magic bitboards can replace it once there are perft tests to check them against.
Bitboard ray_attacks(Square square, Bitboard occupied, const std::array<Step, 4>& steps) noexcept {
    Bitboard attacks = empty_bitboard;
    for (const auto& step : steps) {
        int file = file_of(square) + step.file;
        int rank = rank_of(square) + step.rank;
        while (on_board(file, rank)) {
            const Square target = make_square(file, rank);
            set_bit(attacks, target);
            if (test_bit(occupied, target)) {
                break;
            }
            file += step.file;
            rank += step.rank;
        }
    }
    return attacks;
}

}  // namespace

Bitboard pawn_attacks(Color color, Square square) noexcept {
    const auto& table = color == Color::White ? white_pawn_table : black_pawn_table;
    return table[static_cast<std::size_t>(square)];
}

Bitboard knight_attacks(Square square) noexcept {
    return knight_table[static_cast<std::size_t>(square)];
}

Bitboard king_attacks(Square square) noexcept {
    return king_table[static_cast<std::size_t>(square)];
}

Bitboard bishop_attacks(Square square, Bitboard occupied) noexcept {
    return ray_attacks(square, occupied, {{{1, 1}, {1, -1}, {-1, -1}, {-1, 1}}});
}

Bitboard rook_attacks(Square square, Bitboard occupied) noexcept {
    return ray_attacks(square, occupied, {{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}});
}

Bitboard queen_attacks(Square square, Bitboard occupied) noexcept {
    return bishop_attacks(square, occupied) | rook_attacks(square, occupied);
}

bool is_square_attacked(const Board& board, Square square, Color attacker) noexcept {
    const auto pieces = [&](PieceType type) { return board.pieces(attacker, type); };
    const Bitboard queens = pieces(PieceType::Queen);
    const Bitboard occupied = board.occupancy();

    // A pawn attacks this square if a pawn of the other color standing here would attack it.
    return (pawn_attacks(opposite(attacker), square) & pieces(PieceType::Pawn)) != 0 ||
           (knight_attacks(square) & pieces(PieceType::Knight)) != 0 ||
           (king_attacks(square) & pieces(PieceType::King)) != 0 ||
           (bishop_attacks(square, occupied) & (pieces(PieceType::Bishop) | queens)) != 0 ||
           (rook_attacks(square, occupied) & (pieces(PieceType::Rook) | queens)) != 0;
}

bool is_in_check(const Board& board, Color color) noexcept {
    const Square king = lsb(board.pieces(color, PieceType::King));
    return is_square_attacked(board, king, opposite(color));
}

}  // namespace chess
