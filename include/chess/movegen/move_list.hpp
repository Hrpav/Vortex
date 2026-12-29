#pragma once

#include <array>
#include <cassert>
#include <cstddef>

#include "chess/movegen/move.hpp"

namespace chess {

// Fixed-size list, so generating moves never allocates. No position that parse_fen accepts,
// or that legal play can reach from one, has more than 256 moves.
class MoveList {
public:
    static constexpr std::size_t capacity = 256;
    using const_iterator = std::array<Move, capacity>::const_iterator;

    void add(Move move) noexcept {
        assert(size_ < capacity);
        moves_[size_++] = move;
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return size_;
    }

    [[nodiscard]] bool empty() const noexcept {
        return size_ == 0;
    }

    [[nodiscard]] const_iterator begin() const noexcept {
        return moves_.begin();
    }

    [[nodiscard]] const_iterator end() const noexcept {
        return moves_.begin() + static_cast<std::ptrdiff_t>(size_);
    }

private:
    std::array<Move, capacity> moves_{};
    std::size_t size_ = 0;
};

}  // namespace chess
