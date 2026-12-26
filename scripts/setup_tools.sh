#!/usr/bin/env bash
# Download the smali/baksmali toolchain and Android platform android.jar
# (compiled jars are intentionally not committed to this repository).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TOOLS_DIR="${TOOLS_DIR:-$ROOT/tools}"
MAVEN_REPO="${MAVEN_REPO:-https://repo.maven.apache.org/maven2}"
ANDROID_PLATFORM_URL="${ANDROID_PLATFORM_URL:-https://dl.google.com/android/repository/platform-35_r02.zip}"
EXPLICIT_ANDROID_JAR="${ANDROID_JAR:-}"
ANDROID_JAR="${EXPLICIT_ANDROID_JAR:-$TOOLS_DIR/android.jar}"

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

if [ -s "$ANDROID_JAR" ]; then
  echo "have android.jar ($ANDROID_JAR)"
elif [ -n "$EXPLICIT_ANDROID_JAR" ]; then
  echo "error: ANDROID_JAR is set but missing or empty: $ANDROID_JAR" >&2
  exit 1
else
  echo "fetch android.jar (Android platform 35)"
  ANDROID_ZIP="$TOOLS_DIR/platform-35_r02.zip"
  ANDROID_TMP="$TOOLS_DIR/android.jar.part"
  cleanup_android() {
    rm -f "$ANDROID_ZIP" "$ANDROID_ZIP.part" "$ANDROID_TMP"
  }
  trap cleanup_android EXIT
  fetch "$ANDROID_PLATFORM_URL" "$ANDROID_ZIP"
  if command -v unzip >/dev/null 2>&1; then
    if ! unzip -p "$ANDROID_ZIP" "android-35/android.jar" > "$ANDROID_TMP"; then
      echo "error: failed to extract android-35/android.jar from $ANDROID_ZIP" >&2
      exit 1
    fi
  elif command -v python3 >/dev/null 2>&1; then
    if ! python3 - "$ANDROID_ZIP" "$ANDROID_TMP" <<'PY'
import sys
import zipfile

with zipfile.ZipFile(sys.argv[1]) as zf:
    data = zf.read("android-35/android.jar")
with open(sys.argv[2], "wb") as out:
    out.write(data)
PY
    then
      echo "error: failed to extract android-35/android.jar from $ANDROID_ZIP" >&2
      exit 1
    fi
  else
    echo "error: need unzip or python3 to extract android.jar" >&2
    exit 1
  fi
  if [ ! -s "$ANDROID_TMP" ]; then
    echo "error: extracted android.jar is empty" >&2
    exit 1
  fi
  mv "$ANDROID_TMP" "$ANDROID_JAR"
  rm -f "$ANDROID_ZIP"
  trap - EXIT
  echo "installed android.jar ($ANDROID_JAR)"
fi

echo "tools ready in $TOOLS_DIR"
