#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT_DIR="$ROOT_DIR/bin"
OUT_FILE="$OUT_DIR/chansaren"
OUT_FILE_TESTS="$OUT_DIR/tests"

mkdir -p "$OUT_DIR"

cc -std=c11 -Wall -Wextra -pedantic \
  -I"$ROOT_DIR/include" \
  "$ROOT_DIR/src/main.c" \
  -o "$OUT_FILE"

echo "Built: $OUT_FILE"


cc -std=c11 -Wall -Wextra -pedantic \
  -I"$ROOT_DIR/include" \
  "$ROOT_DIR/tests/test_rules.c" \
  -o "$OUT_FILE_TESTS"

echo "Built: $OUT_FILE_TESTS"