#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DYNAMORIO_HOME="${DYNAMORIO_HOME:-${HOME}/opt/DynamoRIO-Linux}"
export DYNAMORIO_HOME
[[ -d "$DYNAMORIO_HOME" ]] || { echo "DynamoRIO not found at $DYNAMORIO_HOME. Set DYNAMORIO_HOME to its install directory." >&2; exit 1; }
DR_CMAKE="${DYNAMORIO_CMAKE_DIR:-${DYNAMORIO_HOME}/cmake}"
cmake -S "$ROOT" -B "$ROOT/build" -DDynamoRIO_DIR="$DR_CMAKE" -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build "$ROOT/build" --parallel
