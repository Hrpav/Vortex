#pragma once

#include <optional>
#include <string>
#include <string_view>

#include "chess/core/position.hpp"

namespace chess {

struct FenResult {
    std::optional<Position> position;
    std::string error;  // Empty when position has a value.
};

// Parses FEN with six fields, or four (the move counters then default to 0 and 1).
// Rejects malformed text and impossible setups. It cannot yet detect that the side
// not to move is in check, because that needs attack generation.
[[nodiscard]] FenResult parse_fen(std::string_view fen);

[[nodiscard]] std::string to_fen(const Position& position);

[[nodiscard]] Position starting_position();

}  // namespace chess
