#!/usr/bin/env bash
# Build the native mod menu library for arm64-v8a.
# Usage: scripts/build_lib.sh [OUT_SO]
# Env: CC (default: clang), CFLAGS (optional extra flags)
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT_SO="${1:-$ROOT/build/libmodmenu.so}"
CC="${CC:-clang}"
READ_CFLAGS="${CFLAGS:-}"

mkdir -p "$(dirname "$OUT_SO")"
# shellcheck disable=SC2086
"$CC" -shared -fPIC -O2 -Wall -Wextra $READ_CFLAGS \
  -o "$OUT_SO" "$ROOT/modkit/modmenu.c" "$ROOT/modkit/hook.c" -llog
ls -la "$OUT_SO"
