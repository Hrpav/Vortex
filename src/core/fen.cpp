#include "chess/core/fen.hpp"

#include <array>
#include <charconv>
#include <cstddef>
#include <sstream>
#include <system_error>
#include <utility>
#include <vector>

#include "chess/core/constants.hpp"

namespace chess {

namespace {

// Each helper returns an error message, or an empty string on success.

std::string parse_placement(std::string_view text, Position& position) {
    int file = 0;
    int rank = rank_count - 1;  // FEN lists rank 8 first.
    bool previous_was_digit = false;

    for (const char symbol : text) {
        if (symbol == '/') {
            if (file != file_count || rank == 0) {
                return "wrong number of squares or ranks";
            }
            file = 0;
            --rank;
            previous_was_digit = false;
        } else if (symbol >= '1' && symbol <= '8') {
            file += symbol - '0';
            if (previous_was_digit || file > file_count) {
                return "invalid empty-square count";
            }
            previous_was_digit = true;
        } else {
            const auto piece = piece_from_char(symbol);
            if (!piece || file >= file_count) {
                return "invalid piece or rank too long";
            }
            if (piece->type == PieceType::Pawn && (rank == 0 || rank == rank_count - 1)) {
                return "pawn on the first or last rank";
            }
            position.board[static_cast<std::size_t>(make_square(file, rank))] = piece;
            ++file;
            previous_was_digit = false;
        }
    }

    if (rank != 0 || file != file_count) {
        return "piece placement is incomplete";
    }
    return {};
}

std::string check_kings(const Position& position) {
    int white = 0;
    int black = 0;
    for (const auto& piece : position.board) {
        if (piece && piece->type == PieceType::King) {
            ++(piece->color == Color::White ? white : black);
        }
    }
    return white == 1 && black == 1 ? "" : "each side needs exactly one king";
}

std::string parse_castling(std::string_view text, Position& position) {
    if (text == "-") {
        return {};
    }
    struct Rule {
        char letter;
        CastlingRight right;
        Color color;
        int rook_file;
    };
    constexpr std::array<Rule, 4> rules{{{'K', white_king_side, Color::White, 7},
                                         {'Q', white_queen_side, Color::White, 0},
                                         {'k', black_king_side, Color::Black, 7},
                                         {'q', black_queen_side, Color::Black, 0}}};

    for (const char symbol : text) {
        const Rule* match = nullptr;
        for (const auto& rule : rules) {
            if (rule.letter == symbol) {
                match = &rule;
            }
        }
        if (match == nullptr || (position.castling_rights & match->right) != 0) {
            return "invalid castling field";
        }
        const int rank = match->color == Color::White ? 0 : rank_count - 1;
        if (position.piece_at(make_square(4, rank)) != Piece{match->color, PieceType::King} ||
            position.piece_at(make_square(match->rook_file, rank)) !=
                Piece{match->color, PieceType::Rook}) {
            return "castling right without king and rook on their home squares";
        }
        position.castling_rights |= match->right;
    }
    return {};
}

std::string parse_en_passant(std::string_view text, Position& position) {
    if (text == "-") {
        return {};
    }
    const auto square = parse_square(text);
    const bool white_to_move = position.side_to_move == Color::White;
    if (!square || rank_of(*square) != (white_to_move ? 5 : 2)) {
        return "invalid en passant square";
    }
    // The opponent's pawn has just moved two squares, passing over this one.
    const int forward = white_to_move ? -file_count : file_count;
    const Piece pawn{opposite(position.side_to_move), PieceType::Pawn};
    if (position.piece_at(*square + forward) != pawn || position.piece_at(*square) ||
        position.piece_at(*square - forward)) {
        return "en passant square does not match a double pawn push";
    }
    position.en_passant = square;
    return {};
}

bool parse_counter(std::string_view text, int minimum, int& value) {
    const auto* end = text.data() + text.size();
    const auto [last, error] = std::from_chars(text.data(), end, value);
    return error == std::errc{} && last == end && value >= minimum;
}

}  // namespace

FenResult parse_fen(std::string_view fen) {
    std::istringstream stream{std::string{fen}};
    std::vector<std::string> fields;
    for (std::string field; stream >> field;) {
        fields.push_back(field);
    }
    if (fields.size() != 4 && fields.size() != 6) {
        return {std::nullopt, "expected 4 or 6 fields"};
    }

    Position position;
    auto error = parse_placement(fields[0], position);
    if (error.empty()) {
        error = check_kings(position);
    }
    if (error.empty() && fields[1] != "w" && fields[1] != "b") {
        error = "side to move must be w or b";
    }
    if (error.empty()) {
        position.side_to_move = fields[1] == "w" ? Color::White : Color::Black;
        error = parse_castling(fields[2], position);
    }
    if (error.empty()) {
        error = parse_en_passant(fields[3], position);
    }
    if (error.empty() && fields.size() == 6 &&
        (!parse_counter(fields[4], 0, position.halfmove_clock) ||
         !parse_counter(fields[5], 1, position.fullmove_number))) {
        error = "invalid move counter";
    }

    if (!error.empty()) {
        return {std::nullopt, std::move(error)};
    }
    return {position, {}};
}

std::string to_fen(const Position& position) {
    std::string fen;
    for (int rank = rank_count - 1; rank >= 0; --rank) {
        int empty = 0;
        for (int file = 0; file < file_count; ++file) {
            const auto piece = position.piece_at(make_square(file, rank));
            if (!piece) {
                ++empty;
                continue;
            }
            if (empty > 0) {
                fen += std::to_string(empty);
                empty = 0;
            }
            fen += piece_to_char(*piece);
        }
        if (empty > 0) {
            fen += std::to_string(empty);
        }
        if (rank > 0) {
            fen += '/';
        }
    }

    fen += position.side_to_move == Color::White ? " w " : " b ";

    if (position.castling_rights == 0) {
        fen += '-';
    } else {
        constexpr std::string_view letters = "KQkq";
        for (std::size_t bit = 0; bit < letters.size(); ++bit) {
            if ((position.castling_rights & (1U << bit)) != 0) {
                fen += letters[bit];
            }
        }
    }

    fen += ' ';
    fen += position.en_passant ? square_name(*position.en_passant) : "-";
    fen += ' ' + std::to_string(position.halfmove_clock);
    fen += ' ' + std::to_string(position.fullmove_number);
    return fen;
}

Position starting_position() {
    // start_fen is a constant covered by tests. value() throws if it were ever broken.
    const auto result = parse_fen(start_fen);
    return result.position.value();  // NOLINT(bugprone-unchecked-optional-access)
}

}  // namespace chess
