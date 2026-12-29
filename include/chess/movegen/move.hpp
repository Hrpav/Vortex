#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "chess/core/types.hpp"

namespace chess {

// Bit 2 (value 4) marks a capture and bit 3 (value 8) marks a promotion.
enum class MoveFlag : std::uint8_t {
    Quiet = 0,
    DoublePush = 1,
    KingCastle = 2,
    QueenCastle = 3,
    Capture = 4,
    EnPassant = 5,
    KnightPromotion = 8,
    BishopPromotion = 9,
    RookPromotion = 10,
    QueenPromotion = 11,
    KnightPromotionCapture = 12,
    BishopPromotionCapture = 13,
    RookPromotionCapture = 14,
    QueenPromotionCapture = 15,
};

// A move packed into 16 bits: from (bits 0-5), to (bits 6-11), flag (bits 12-15).
// A default Move is all zeros and stands for "no move".
class Move {
public:
    constexpr Move() noexcept = default;

    constexpr Move(Square from, Square to, MoveFlag flag = MoveFlag::Quiet) noexcept
        : data_(static_cast<std::uint16_t>(static_cast<unsigned>(from) |
                                           (static_cast<unsigned>(to) << to_shift) |
                                           (static_cast<unsigned>(flag) << flag_shift))) {}

    [[nodiscard]] constexpr Square from() const noexcept {
        return static_cast<Square>(data_ & square_mask);
    }

    [[nodiscard]] constexpr Square to() const noexcept {
        return static_cast<Square>((data_ >> to_shift) & square_mask);
    }

    [[nodiscard]] constexpr MoveFlag flag() const noexcept {
        return static_cast<MoveFlag>(data_ >> flag_shift);
    }

    [[nodiscard]] constexpr bool is_capture() const noexcept {
        return (static_cast<unsigned>(flag()) & capture_bit) != 0;
    }

    [[nodiscard]] constexpr std::optional<PieceType> promotion() const noexcept {
        const auto value = static_cast<unsigned>(flag());
        if ((value & promotion_bit) == 0) {
            return std::nullopt;
        }
        // The low two bits count Knight, Bishop, Rook, Queen.
        return static_cast<PieceType>(static_cast<unsigned>(PieceType::Knight) + (value & 3U));
    }

    // The packed form, for compact storage.
    [[nodiscard]] constexpr std::uint16_t raw() const noexcept {
        return data_;
    }

    // Rebuilds a move from a value returned by raw().
    [[nodiscard]] static constexpr Move from_raw(std::uint16_t data) noexcept {
        Move move;
        move.data_ = data;
        return move;
    }

    friend constexpr bool operator==(const Move&, const Move&) noexcept = default;

private:
    static constexpr unsigned to_shift = 6;
    static constexpr unsigned flag_shift = 12;
    static constexpr unsigned square_mask = 63;
    static constexpr unsigned capture_bit = 4;
    static constexpr unsigned promotion_bit = 8;

    std::uint16_t data_ = 0;
};

// UCI long algebraic notation, for example "e2e4", "e1g1" or "e7e8q".
[[nodiscard]] std::string to_uci(Move move);

}  // namespace chess
