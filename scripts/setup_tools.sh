#!/usr/bin/env bash
# Download the smali/baksmali toolchain (compiled jars are intentionally not
# committed to this repository).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TOOLS_DIR="${TOOLS_DIR:-$ROOT/tools}"
MAVEN_REPO="${MAVEN_REPO:-https://repo.maven.apache.org/maven2}"

mkdir -p "$TOOLS_DIR"

# name|path inside Maven repository
DEPS=(
  "smali.jar|org/smali/smali/2.5.2/smali-2.5.2.jar"
  "baksmali.jar|org/smali/baksmali/2.5.2/baksmali-2.5.2.jar"
  "dexlib2.jar|org/smali/dexlib2/2.5.2/dexlib2-2.5.2.jar"
  "util.jar|org/smali/util/2.5.2/util-2.5.2.jar"
  "antlr-runtime.jar|org/antlr/antlr-runtime/3.5.2/antlr-runtime-3.5.2.jar"
  "jcommander.jar|com/beust/jcommander/1.64/jcommander-1.64.jar"
  "guava.jar|com/google/guava/guava/27.1-android/guava-27.1-android.jar"
)

fetch() {
  local url="$1" out="$2" tmp="$2.part"
  rm -f "$tmp"
  if command -v curl >/dev/null 2>&1; then
    curl -fL --retry 3 --connect-timeout 20 -o "$tmp" "$url"
  elif command -v wget >/dev/null 2>&1; then
    wget -O "$tmp" "$url"
  else
    echo "error: need curl or wget to download toolchain" >&2
    exit 1
  fi
  mv "$tmp" "$out"
}

for spec in "${DEPS[@]}"; do
  name="${spec%%|*}"
  rel="${spec#*|}"
  dst="$TOOLS_DIR/$name"
  if [ -s "$dst" ]; then
    echo "have $name"
    continue
  fi
  echo "fetch $name"
  fetch "$MAVEN_REPO/$rel" "$dst"
done

echo "tools ready in $TOOLS_DIR"
