#!/usr/bin/env bash
# Build a signed mod-menu APK from a user-supplied CSR Racing 5.1.5 base APK.
#
# Usage:
#   ./build_modmenu.sh BASE_APK [OUTPUT_APK]
#
# Environment:
#   TOOLS_DIR   smali/baksmali jars (default: ./tools, auto-downloaded)
#   BUILD_DIR   intermediate files and debug keystore (default: ./build)
#   KEYSTORE    signing keystore (default: ./build/debug.keystore, auto-created)
#   KS_ALIAS    key alias (default: modmenu; required with custom KEYSTORE)
#   KS_PASS     keystore password (default: android; required with custom KEYSTORE)
#   KEY_PASS    key password (default: same as KS_PASS)
#   CC          C compiler for libmodmenu.so (default: clang)
#   ANDROID_JAR Android platform android.jar (default: $TOOLS_DIR/android.jar,
#               auto-downloaded; falls back to SDK platforms/android-35/android.jar)
#   D8          Android d8 dex compiler (default: d8 from PATH)
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BASE_APK="${1:-${BASE_APK:-}}"
OUT_APK="${2:-${OUT_APK:-$ROOT/dist/CSR-Racing-v5.1.5-ModMenu.apk}}"

if [ -z "$BASE_APK" ] || [ "$BASE_APK" = "-h" ] || [ "$BASE_APK" = "--help" ]; then
  sed -n '2,17p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'
  exit 1
fi
if [ ! -f "$BASE_APK" ]; then
  echo "error: base APK not found: $BASE_APK" >&2
  exit 1
fi
BASE_APK="$(cd "$(dirname "$BASE_APK")" && pwd)/$(basename "$BASE_APK")"

TOOLS_DIR="${TOOLS_DIR:-$ROOT/tools}"
BUILD_DIR="${BUILD_DIR:-$ROOT/build}"
WORK_DIR="$BUILD_DIR/work"

mkdir -p "$BUILD_DIR" "$(dirname "$OUT_APK")"
OUT_APK="$(cd "$(dirname "$OUT_APK")" && pwd)/$(basename "$OUT_APK")"
rm -rf "$WORK_DIR"
mkdir -p "$WORK_DIR"

D8="${D8:-d8}"
for bin in java javac python3 apksigner keytool; do
  if ! command -v "$bin" >/dev/null 2>&1; then
    echo "error: missing required command: $bin" >&2
    exit 1
  fi
done
if [[ "$D8" == */* ]]; then
  if [ ! -x "$D8" ]; then
    echo "error: d8 is not executable: $D8 (set D8=/path/to/d8 or install Android build-tools)" >&2
    exit 1
  fi
elif ! command -v "$D8" >/dev/null 2>&1; then
  echo "error: missing required command: d8 (set D8=/path/to/d8 or install Android build-tools)" >&2
  exit 1
fi

# 1. Toolchain (jars and android.jar are not committed)
EXPLICIT_ANDROID_JAR="${ANDROID_JAR:-}"
SDK_FALLBACK_ANDROID_JAR=""
NEED_SETUP=0
if [ ! -f "$TOOLS_DIR/smali.jar" ] || [ ! -f "$TOOLS_DIR/baksmali.jar" ]; then
  NEED_SETUP=1
fi
if [ -n "$EXPLICIT_ANDROID_JAR" ]; then
  if [ ! -s "$EXPLICIT_ANDROID_JAR" ]; then
    echo "error: ANDROID_JAR is set but missing or empty: $EXPLICIT_ANDROID_JAR" >&2
    exit 1
  fi
elif [ ! -s "$TOOLS_DIR/android.jar" ]; then
  for sdk in "${ANDROID_HOME:-}" "${ANDROID_SDK_ROOT:-}"; do
    if [ -n "$sdk" ] && [ -s "$sdk/platforms/android-35/android.jar" ]; then
      SDK_FALLBACK_ANDROID_JAR="$sdk/platforms/android-35/android.jar"
      break
    fi
  done
  if [ -z "$SDK_FALLBACK_ANDROID_JAR" ]; then
    NEED_SETUP=1
  fi
fi
if [ "$NEED_SETUP" -eq 1 ]; then
  bash "$ROOT/scripts/setup_tools.sh"
fi
TOOLS_DIR="$(cd "$TOOLS_DIR" && pwd)"
if [ -n "$EXPLICIT_ANDROID_JAR" ]; then
  ANDROID_JAR="$(cd "$(dirname "$EXPLICIT_ANDROID_JAR")" && pwd)/$(basename "$EXPLICIT_ANDROID_JAR")"
elif [ -s "$TOOLS_DIR/android.jar" ]; then
  ANDROID_JAR="$TOOLS_DIR/android.jar"
elif [ -n "$SDK_FALLBACK_ANDROID_JAR" ]; then
  ANDROID_JAR="$(cd "$(dirname "$SDK_FALLBACK_ANDROID_JAR")" && pwd)/$(basename "$SDK_FALLBACK_ANDROID_JAR")"
else
  echo "error: missing android.jar: $TOOLS_DIR/android.jar (set ANDROID_JAR or run scripts/setup_tools.sh)" >&2
  exit 1
fi
if [ ! -s "$ANDROID_JAR" ]; then
  echo "error: missing or empty android.jar: $ANDROID_JAR" >&2
  exit 1
fi

# 2. Signing key: custom keystore or persistent local debug keystore
if [ -z "${KEYSTORE:-}" ]; then
  KEYSTORE="$BUILD_DIR/debug.keystore"
  KS_ALIAS="${KS_ALIAS:-modmenu}"
  KS_PASS="${KS_PASS:-android}"
  KEY_PASS="${KEY_PASS:-$KS_PASS}"
  if [ ! -f "$KEYSTORE" ]; then
    echo ">>> generating local debug keystore: $KEYSTORE"
    keytool -genkeypair -noprompt \
      -keystore "$KEYSTORE" -storepass "$KS_PASS" -keypass "$KEY_PASS" \
      -alias "$KS_ALIAS" -keyalg RSA -keysize 2048 -validity 10000 \
      -dname "CN=CSR ModMenu Debug,OU=ModMenu,O=Local,L=Local,ST=Local,C=US" \
      >/dev/null
  fi
else
  if [ ! -f "$KEYSTORE" ]; then
    echo "error: KEYSTORE not found: $KEYSTORE" >&2
    exit 1
  fi
  KS_ALIAS="${KS_ALIAS:?KS_ALIAS is required when KEYSTORE is set}"
  KS_PASS="${KS_PASS:?KS_PASS is required when KEYSTORE is set}"
  KEY_PASS="${KEY_PASS:-$KS_PASS}"
fi

# 3. Extract classes.dex from the supplied base APK and disassemble it
echo ">>> extracting classes.dex from base APK"
python3 - "$BASE_APK" "$WORK_DIR/classes-orig.dex" <<'PY'
import sys
import zipfile
from pathlib import Path

base, out = sys.argv[1], sys.argv[2]
with zipfile.ZipFile(base) as z:
    if "classes.dex" not in z.namelist():
        raise SystemExit("base APK has no classes.dex")
    Path(out).write_bytes(z.read("classes.dex"))
print(f"wrote {out}")
PY

echo ">>> disassembling classes.dex"
mkdir -p "$WORK_DIR/smali"
java -Xmx1024m -cp "$TOOLS_DIR/*" org.jf.baksmali.Main disassemble \
  -a 21 -o "$WORK_DIR/smali" "$WORK_DIR/classes-orig.dex"

# 4. Compile ModMenu Java source to dex, merge generated smali with patched
#    base smali, then assemble classes.dex
echo ">>> patching smali, compiling ModMenu Java -> dex -> smali, and assembling classes.dex"
ANDROID_JAR="$ANDROID_JAR" D8="$D8" \
  bash "$ROOT/scripts/build_dex.sh" "$WORK_DIR/smali" "$WORK_DIR/classes.dex" "$TOOLS_DIR"

# 5. Build native library
echo ">>> building libmodmenu.so"
bash "$ROOT/scripts/build_lib.sh" "$WORK_DIR/libmodmenu.so"

# 5b. Extract game GUI elements (textures/icons) from the supplied base APK
echo ">>> extracting game GUI assets"
GUI_DIR="$WORK_DIR/gui_assets"
rm -rf "$GUI_DIR"
python3 "$ROOT/scripts/extract_gui_assets.py" "$BASE_APK" "$GUI_DIR"

# 6. Repack APK without touching unrelated entries
echo ">>> repacking APK"
REPACK_ARGS=(
  "classes.dex=$WORK_DIR/classes.dex"
  "lib/arm64-v8a/libmodmenu.so=$WORK_DIR/libmodmenu.so"
)
for asset in "$GUI_DIR"/*.png; do
  REPACK_ARGS+=("assets/modmenu/$(basename "$asset")=$asset")
done
python3 "$ROOT/scripts/repack_apk.py" "$BASE_APK" "$WORK_DIR/unsigned.apk" \
  "${REPACK_ARGS[@]}"

# 7. Sign and verify
echo ">>> signing APK"
apksigner sign \
  --ks "$KEYSTORE" --ks-key-alias "$KS_ALIAS" \
  --ks-pass "pass:$KS_PASS" --key-pass "pass:$KEY_PASS" \
  --out "$OUT_APK" "$WORK_DIR/unsigned.apk"

echo ">>> verifying APK"
apksigner verify --verbose "$OUT_APK" | sed -n '1,8p' | tee "$WORK_DIR/apksigner-verify.txt"
python3 "$ROOT/scripts/verify_apk.py" "$BASE_APK" "$OUT_APK"

echo
echo "built: $OUT_APK"
if command -v sha256sum >/dev/null 2>&1; then
  sha256sum "$OUT_APK"
else
  shasum -a 256 "$OUT_APK"
fi
