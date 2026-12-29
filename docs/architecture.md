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

Modules such as `movegen`, `search` and `uci` will be added when their phase starts.
