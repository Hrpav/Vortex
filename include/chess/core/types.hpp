#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace chess {

enum class Color : std::uint8_t { White, Black };

enum class PieceType : std::uint8_t { Pawn, Knight, Bishop, Rook, Queen, King };

struct Piece {
    Color color;
    PieceType type;

    friend bool operator==(const Piece&, const Piece&) = default;
};

// Little-endian rank-file mapping: a1 = 0, b1 = 1, ..., h1 = 7, a2 = 8, ..., h8 = 63.
// Files and ranks are numbered 0-7.
using Square = int;

inline constexpr int color_count = 2;
inline constexpr int piece_type_count = 6;
inline constexpr int file_count = 8;
inline constexpr int rank_count = 8;
inline constexpr int square_count = file_count * rank_count;

[[nodiscard]] constexpr Square make_square(int file, int rank) noexcept {
    return rank * file_count + file;
}

[[nodiscard]] constexpr int file_of(Square square) noexcept {
    return square % file_count;
}

[[nodiscard]] constexpr int rank_of(Square square) noexcept {
    return square / file_count;
}

[[nodiscard]] constexpr Color opposite(Color color) noexcept {
    return color == Color::White ? Color::Black : Color::White;
}

// Algebraic names such as "e4". The square passed to square_name must be on the board.
[[nodiscard]] std::string square_name(Square square);
[[nodiscard]] std::optional<Square> parse_square(std::string_view name) noexcept;

// FEN letters: uppercase for White, lowercase for Black.
[[nodiscard]] char piece_to_char(Piece piece) noexcept;
[[nodiscard]] std::optional<Piece> piece_from_char(char letter) noexcept;

}  // namespace chess
