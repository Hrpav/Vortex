#pragma once

#include <string>

#include "chess/core/position.hpp"

namespace chess {

// ASCII diagram with White at the bottom. Uppercase is White, lowercase is Black.
[[nodiscard]] std::string board_diagram(const Position& position);

}  // namespace chess
