#!/usr/bin/env bash
# Configure, build and test. Usage: scripts/build.sh [debug|release]
set -euo pipefail

preset="${1:-release}"
cd "$(dirname "$0")/.."

cmake --preset "$preset"
cmake --build --preset "$preset" --parallel
ctest --preset "$preset"
