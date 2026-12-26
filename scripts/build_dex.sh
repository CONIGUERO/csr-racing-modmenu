#!/usr/bin/env bash
# Patch a decoded base smali tree, compile ModMenu Java source to dex, install
# the generated ModMenu smali, and assemble the combined tree into a dex file.
# Usage: scripts/build_dex.sh SMALI_DIR OUT_DEX [TOOLS_DIR]
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SMALI_DIR="${1:?usage: build_dex.sh SMALI_DIR OUT_DEX [TOOLS_DIR]}"
OUT_DEX="${2:?usage: build_dex.sh SMALI_DIR OUT_DEX [TOOLS_DIR]}"
TOOLS_DIR="${3:-${TOOLS_DIR:-$ROOT/tools}}"
ANDROID_JAR="${ANDROID_JAR:-$TOOLS_DIR/android.jar}"
D8="${D8:-d8}"

if [ ! -f "$TOOLS_DIR/smali.jar" ]; then
  echo "error: missing $TOOLS_DIR/smali.jar (run scripts/setup_tools.sh)" >&2
  exit 1
fi
if [ ! -f "$TOOLS_DIR/baksmali.jar" ]; then
  echo "error: missing $TOOLS_DIR/baksmali.jar (run scripts/setup_tools.sh)" >&2
  exit 1
fi
if [ ! -s "$ANDROID_JAR" ]; then
  echo "error: missing android.jar: $ANDROID_JAR (set ANDROID_JAR or run scripts/setup_tools.sh)" >&2
  exit 1
fi
if [ ! -d "$SMALI_DIR" ]; then
  echo "error: missing smali tree: $SMALI_DIR" >&2
  exit 1
fi
if [ ! -d "$ROOT/modmenu/src" ]; then
  echo "error: missing ModMenu Java source directory: $ROOT/modmenu/src" >&2
  exit 1
fi
if ! command -v javac >/dev/null 2>&1; then
  echo "error: missing required command: javac" >&2
  exit 1
fi
if [[ "$D8" == */* ]]; then
  if [ ! -x "$D8" ]; then
    echo "error: d8 is not executable: $D8 (install Android build-tools or set D8=/path/to/d8)" >&2
    exit 1
  fi
elif ! command -v "$D8" >/dev/null 2>&1; then
  echo "error: missing required command: d8 (install Android build-tools or set D8=/path/to/d8)" >&2
  exit 1
fi

mkdir -p "$(dirname "$OUT_DEX")"
OUT_DIR="$(cd "$(dirname "$OUT_DEX")" && pwd)"
OUT_DEX="$OUT_DIR/$(basename "$OUT_DEX")"
JAVA_WORK="$OUT_DIR/java"
rm -rf "$JAVA_WORK"
mkdir -p "$JAVA_WORK/classes" "$JAVA_WORK/dex"

# 1. Apply the base APK smali patches (notification timeouts, language
#    override, and CSRPlayerActivity.onCreate attach call).
python3 "$ROOT/scripts/apply_smali_patch.py" "$SMALI_DIR"

# 2. Compile all ModMenu Java source files against android.jar.
mapfile -t JAVA_FILES < <(find "$ROOT/modmenu/src" -type f -name '*.java' -print | sort)
if [ "${#JAVA_FILES[@]}" -eq 0 ]; then
  echo "error: no .java files found under $ROOT/modmenu/src" >&2
  exit 1
fi
javac -encoding UTF-8 -source 8 -target 8 -Xlint:-options \
  -cp "$ANDROID_JAR" -d "$JAVA_WORK/classes" "${JAVA_FILES[@]}"

# 3. Dex the compiled classes.
mapfile -t CLASS_FILES < <(find "$JAVA_WORK/classes" -type f -name '*.class' -print | sort)
if [ "${#CLASS_FILES[@]}" -eq 0 ]; then
  echo "error: no .class files generated under $JAVA_WORK/classes" >&2
  exit 1
fi
"$D8" --min-api 21 --lib "$ANDROID_JAR" --output "$JAVA_WORK/dex" \
  "${CLASS_FILES[@]}"
if [ ! -f "$JAVA_WORK/dex/classes.dex" ]; then
  echo "error: d8 did not produce $JAVA_WORK/dex/classes.dex" >&2
  exit 1
fi

# 4. Disassemble the generated dex back to smali.
java -Xmx512m -cp "$TOOLS_DIR/*" org.jf.baksmali.Main disassemble -a 21 \
  -o "$JAVA_WORK/smali" "$JAVA_WORK/dex/classes.dex"

# 5. Install the generated ModMenu classes into the base smali tree.
GEN_DIR="$JAVA_WORK/smali/com/bossalien/racer01"
DST_DIR="$SMALI_DIR/com/bossalien/racer01"
for name in ModMenu.smali 'ModMenu$LangListener.smali'; do
  if [ ! -f "$GEN_DIR/$name" ]; then
    echo "error: generated smali missing: $GEN_DIR/$name" >&2
    exit 1
  fi
done
mkdir -p "$DST_DIR"
for name in ModMenu.smali 'ModMenu$LangListener.smali'; do
  cp -f "$GEN_DIR/$name" "$DST_DIR/$name"
  echo "installed $DST_DIR/$name"
done

# 6. Assemble the combined smali tree.
rm -f "$OUT_DEX"
java -Xmx1024m -cp "$TOOLS_DIR/*" org.jf.smali.Main assemble -a 21 \
  -o "$OUT_DEX" "$SMALI_DIR"
ls -la "$OUT_DEX"
