#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

#include "chess/core/position.hpp"
#include "chess/movegen/move_list.hpp"

namespace chess {

// All functions here expect a position with one king per side, in which the side that just
// moved is not in check. parse_fen guarantees this and legal moves preserve it.

enum class GameState : std::uint8_t { Ongoing, Checkmate, Stalemate };

// Moves that follow how the pieces move but may leave the mover's own king in check.
[[nodiscard]] MoveList generate_pseudo_legal_moves(const Position& position) noexcept;

[[nodiscard]] MoveList generate_legal_moves(const Position& position) noexcept;

// Whether the side to move is checkmated or stalemated. Draws by repetition, the
// fifty-move rule or insufficient material are not detected.
[[nodiscard]] GameState game_state(const Position& position) noexcept;

// Finds the legal move written in UCI notation, if there is one.
[[nodiscard]] std::optional<Move> parse_uci_move(const Position& position, std::string_view text);

}  // namespace chess
