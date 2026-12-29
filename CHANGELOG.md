# Changelog

## Unreleased

### Added

- Project foundation: CMake and C++20 setup, engine library and executable, smoke tests,
  CI workflow and documentation.
- Chess fundamentals: piece and square types, position, FEN parsing and serialization,
  terminal board diagram.
- Bitboards: bit utilities, piece and occupancy bitboards, attack masks.
- Move generation: legal moves, make and unmake, checkmate and stalemate detection.
- FEN parsing now rejects positions where the side that just moved is in check, impossible
  piece counts and oversized move counters.
