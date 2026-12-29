# Vortex

A chess engine written from scratch in C++20, built to be correct first and strong second.

## Overview

Vortex aims to grow into a strong, well-engineered UCI chess engine, inspired by projects such as
[Stockfish](https://github.com/official-stockfish/Stockfish). It is at an early stage:
**it generates legal moves but cannot choose one yet.**

## Features

- CMake build with debug and release presets
- Separate engine library and executable
- Piece, color and square types, and material values
- FEN parsing with validation, and FEN serialization
- Terminal board diagram of the starting position or any FEN
- Bitboard board representation and attack masks for every piece
- Legal move generation, including castling, en passant and promotion
- Applying and undoing moves
- Check, checkmate and stalemate detection
- CTest unit and smoke tests

## Requirements

| Tool | Version |
|---|---|
| CMake | 3.21 or newer |
| C++ compiler | C++20 support: GCC, Clang or MSVC |
| Git | Any recent version |

There are no third-party dependencies.

## Building

```bash
git clone https://github.com/Hrpav/Vortex.git
cd Vortex
```

### Linux and macOS

```bash
cmake --preset release
cmake --build --preset release
```

Or configure, build and test in one step with `bash scripts/build.sh`.

### Windows

Run these in a **Developer PowerShell for Visual Studio**:

```powershell
cmake --preset release
cmake --build --preset release
```

## Running

Linux and macOS:

```bash
./build/release/vortex
```

Windows with the Visual Studio generator:

```powershell
.\build\release\Release\vortex.exe
```

The engine prints its name, version, the starting position and its legal moves, then exits. Pass a FEN in quotes to
show another position:

```bash
./build/release/vortex "4k3/8/8/8/8/8/8/4K3 w - - 0 1"
```

## UCI Compatibility

Not implemented yet, so Vortex cannot be loaded into a chess GUI. UCI support is on the roadmap.

## Testing

```bash
ctest --preset release
```

Perft tests with published reference counts arrive in Phase 5.

## Architecture

The engine logic lives in a library (`vortex_core`). The `vortex` executable and the tests both link
to it. See [docs/architecture.md](docs/architecture.md).

## Project Structure

```text
Vortex/
├── .github/workflows/   CI build and test
├── docs/                Architecture and roadmap
├── include/chess/       Public headers
├── src/                 Implementations and main.cpp
├── tests/               CTest tests
├── scripts/             Helper scripts
├── CMakeLists.txt
└── CMakePresets.json
```

## Development Roadmap

- [x] Phase 1: Project foundation
- [x] Phase 2: Chess fundamentals and FEN
- [x] Phase 3: Bitboards
- [x] Phase 4: Move generation
- [ ] Phase 5: Perft testing (next)
- [ ] Phase 6: Evaluation
- [ ] Phase 7: Search
- [ ] Phase 8: UCI protocol

Details are in [docs/roadmap.md](docs/roadmap.md).

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[MIT](LICENSE) © 2026 Hrpavi
