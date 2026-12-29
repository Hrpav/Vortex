# Architecture

| Path | Responsibility |
|---|---|
| `include/chess/` | Public declarations |
| `src/` | Implementations |
| `src/main.cpp` | Entry point only |
| `tests/` | Tests, linked against `vortex_core` |

## Targets

- `vortex_core`: all engine logic
- `vortex`: the executable
- `vortex_warnings`: shared compiler warning flags

Keeping logic out of `main.cpp` lets tests exercise the same code the engine runs.

## Representation

- Squares are numbered a1 = 0 to h8 = 63, rank by rank.
- `Board` keeps the placement twice: one bitboard per color and piece type plus occupancy, and one
  entry per square. Only `put` and `remove` change it, so the two stay in step.
- `Position` is a `Board` plus the rest of the FEN state.
- Sliding attacks walk rays. Magic bitboards are a later optimization.
- `parse_fen` reports errors as a message instead of throwing.

## Move generation

- A `Move` is 16 bits: origin, destination and a flag for the special cases.
- Pseudo-legal moves are generated first. Each is played and dropped if it leaves the king in
  check, which handles pins, evasions and en passant with one rule. It is simple rather than fast.
- `make_move` returns an `UndoState` that `unmake_move` needs to restore the position.
- The en passant square is set after every double push, as standard FEN does, even when no pawn
  can capture there.
- Draws by repetition, the fifty-move rule and insufficient material are not detected yet.

Modules such as `search` and `uci` will be added when their phase starts.
