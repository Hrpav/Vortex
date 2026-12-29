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
- `Position` holds everything in a FEN string, with one optional piece per square. Phase 3 adds
  bitboards.
- `parse_fen` reports errors as a message instead of throwing.

Modules such as `movegen`, `search` and `uci` will be added when their phase starts.
