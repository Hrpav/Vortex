# Roadmap

Phases are completed in order. Each must build and pass its tests before the next one starts.

| Phase | Scope |
|---|---|
| 1. Foundation | CMake, C++20, tests, CI, documentation |
| 2. Fundamentals | Pieces, squares, position, FEN, terminal board |
| 3. Bitboards | Piece and occupancy bitboards, bit utilities, attack masks |
| 4. Move generation | Legal moves, make/unmake, special rules, game end detection |
| 5. Perft | Divide and reference positions |
| 6. Evaluation | Material, piece-square tables, basic positional terms |
| 7. Search | Negamax, alpha-beta, then one improvement at a time |
| 8. UCI | Playable from a chess GUI |

Later: stronger search and evaluation, magic bitboards, multithreading, tablebases, NNUE research.
