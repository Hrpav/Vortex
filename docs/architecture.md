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

Modules such as `board`, `movegen`, `search` and `uci` will be added when their phase starts.
