#!/usr/bin/env bash
# Patch a decoded smali tree and assemble it into a dex file.
# Usage: scripts/build_dex.sh SMALI_DIR OUT_DEX [TOOLS_DIR]
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SMALI_DIR="${1:?usage: build_dex.sh SMALI_DIR OUT_DEX [TOOLS_DIR]}"
OUT_DEX="${2:?usage: build_dex.sh SMALI_DIR OUT_DEX [TOOLS_DIR]}"
TOOLS_DIR="${3:-${TOOLS_DIR:-$ROOT/tools}}"

if [ ! -f "$TOOLS_DIR/smali.jar" ]; then
  echo "missing $TOOLS_DIR/smali.jar (run scripts/setup_tools.sh)" >&2
  exit 1
fi

mkdir -p "$(dirname "$OUT_DEX")"
python3 "$ROOT/scripts/apply_smali_patch.py" "$SMALI_DIR"

rm -f "$OUT_DEX"
java -Xmx1024m -cp "$TOOLS_DIR/*" org.jf.smali.Main assemble -a 21 \
  -o "$OUT_DEX" "$SMALI_DIR"
ls -la "$OUT_DEX"
