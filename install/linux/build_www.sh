#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd -- "${SCRIPT_DIR}/../.." && pwd)"
WWW_DIR="${PROJECT_ROOT}/src/www"

cd "$WWW_DIR"

npx tsc

echo "WWW build completed successfully."
