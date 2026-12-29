#include "chess/core/types.hpp"

#include <cstddef>

namespace chess {

namespace {

// Indexed by PieceType; Black letters follow the White ones.
constexpr std::string_view piece_letters = "PNBRQKpnbrqk";
constexpr auto type_count = static_cast<std::size_t>(piece_type_count);

}  // namespace

std::string square_name(Square square) {
    return {static_cast<char>('a' + file_of(square)), static_cast<char>('1' + rank_of(square))};
}

std::optional<Square> parse_square(std::string_view name) noexcept {
    if (name.size() != 2 || name[0] < 'a' || name[0] > 'h' || name[1] < '1' || name[1] > '8') {
        return std::nullopt;
    }
    return make_square(name[0] - 'a', name[1] - '1');
}

char piece_to_char(Piece piece) noexcept {
    const auto offset = piece.color == Color::White ? std::size_t{0} : type_count;
    return piece_letters[offset + static_cast<std::size_t>(piece.type)];
}

std::optional<Piece> piece_from_char(char letter) noexcept {
    const auto index = piece_letters.find(letter);
    if (index == std::string_view::npos) {
        return std::nullopt;
    }
    const auto color = index < type_count ? Color::White : Color::Black;
    return Piece{color, static_cast<PieceType>(index % type_count)};
}

}  // namespace chess
