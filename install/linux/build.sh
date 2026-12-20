#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd -- "${SCRIPT_DIR}/../.." && pwd)"

cd "$PROJECT_ROOT"

"${SCRIPT_DIR}/build_www.sh"

cmake -S . -B build
cmake --build build
