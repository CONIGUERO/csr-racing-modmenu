# CSR Racing 5.1.5 Mod Menu

In-game mod menu and resource manager for **CSR Racing 5.1.5 (arm64-v8a, IL2CPP)**.
The repository contains only source code, build scripts, and reversing/implementation notes.
The base game APK, game assets, toolchain jars, signing keys, and compiled binaries are
not committed.

Bring your own copy of the base APK and the build script patches it with the menu:

```text
base APK  ──►  disassemble classes.dex
          ──►  compile ModMenu.java (javac → d8 → baksmali)
          ──►  install generated ModMenu + LangListener smali; patch activity/notification client
          ──►  assemble patched classes.dex
          ──►  build lib/arm64-v8a/libmodmenu.so
          ──►  repack APK (all unrelated entries copied byte-for-byte)
          ──►  sign + verify
```

## Features

- **Infinite Fuel**
- **Unlimited Super Nitrous**
- **Auto Perfect Shift + Start** — auto-upshifts at the perfect RPM and adds a
  perfect start: after the race countdown shows `3`, `2`, `1` and `1` clears,
  the countdown freezes before `GO!` until the rev needle is in the perfect
  launch band, then proceeds to `GO!` and launches from neutral with a perfect
  launch. In headstart/relay events (`HOLDING` countdown) the opponent's
  headstart is respected and the delayed visible GO freezes the same way
- **Instant Progress** (action button) — checks the currently selected event on the
  main map (career, crew race, daily battle, special events, crew leaders, bosses,
  World Tour pins) and awards a win through the game's own completion path, including
  rewards, event/pin progression, and post-race cutscenes/dialog sequences
- **Fix Daily Battle**
- **Resource Manager** (`CARS` / `UPGRADES` tabs) — compact layout with full-width
  segmented tabs, grouped toolbar actions, and a 5–7-row list viewport
  - Give/revoke individual cars, `GIVE ALL`, `REVOKE ALL`, paging
  - Set individual upgrades to `MAX` / `0` on compact rows, plus `MAX ALL` / `ZERO ALL` and all-cars actions
- **Game-GUI skin** — built at runtime from assets extracted from the supplied
  base APK at build time: black/blue 9-patch game button skins sliced from
  `GUIFast_SmallStuff_Tint` (normal/pressed states via `StateListDrawable`),
  ON/OFF toggle switches (both OFF and ON tracks share the dark gradient
  matched to the game's pressed BACK button; state is indicated by the knob:
  unpressed black button texture on the left for OFF, unpressed blue button
  texture on the right for ON),
  carbon-fibre header strip, CSR
  logo, red X close badge, and the game's fuel, nitrous, shift, daily-battle,
  win, car and upgrade icons, including 7 upgrade category icons
- **Per-app language override** (`SET LANGUAGE`) — choose System default or one
  of 10 game locales; saved in `modmenu.cfg` and honored by patched
  `CSRPlayerActivity.getLanguages(I)` (restart the app to apply)
- Draggable `MOD` launcher button plus smooth hardware-layer title-bar dragging
  of the MOD MENU and Resource Manager windows, with persisted menu settings

All native hook addresses are specific to the **5.1.5 arm64-v8a build** (versionCode
`20251202`). The build script checks the package/classes layout, but using a different
game build requires updating the offsets in `modkit/modmenu.c` and the patch anchor in
`scripts/apply_smali_patch.py`.

## Requirements

- Linux or Termux on Android
- JDK (OpenJDK 11+) with `javac` and `keytool`
- `d8` from Android build-tools, or the Termux `d8` package (`D8` env override for
  a custom path)
- `android.jar` platform 35 (auto-downloaded by `scripts/setup_tools.sh` to
  `tools/android.jar`; `ANDROID_JAR` env override)
- Python 3 with `UnityPy` and `Pillow` (`pip install -r requirements.txt`) used to
  extract the game's own GUI textures/icons from the base APK at build time
- `clang` (or an Android NDK `clang`, passed via `CC=...`) that can link `-llog`
- `apksigner` from Android build-tools
- Network access on first run to download smali/baksmali jars and `android.jar`
  into `tools/`

On Termux:

```bash
pkg install openjdk-21 python clang apksigner d8
pip install -r requirements.txt
```

## Quick start

```bash
./scripts/setup_tools.sh
./build_modmenu.sh /path/to/csr-racing-v5.1.5-freeiap.apk
```

The signed output defaults to:

```text
dist/CSR-Racing-v5.1.5-ModMenu.apk
```

or specify an output path:

```bash
./build_modmenu.sh /path/to/base.apk /path/to/output.apk
```

If no keystore is configured, the build creates and reuses a local debug keystore at
`build/debug.keystore`. Note that Android requires the same signing key to update an
existing install, so use your previous mod keystore if replacing an older modded APK
(the debug key will conflict with prior releases). To sign with your own key:

```bash
KEYSTORE=/path/to/my.keystore KS_ALIAS=myalias KS_PASS=secret KEY_PASS=secret \
  ./build_modmenu.sh /path/to/base.apk
```

`CC` selects the C compiler for `libmodmenu.so`:

```bash
CC=/path/to/android-ndk/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android21-clang \
  ./build_modmenu.sh /path/to/base.apk
```

`ANDROID_JAR` selects the compile-time Android platform jar (default
`tools/android.jar`, downloaded by `scripts/setup_tools.sh`), and `D8` selects
the d8 executable (default `d8` on `PATH`):

```bash
ANDROID_JAR=/path/to/android-sdk/platforms/android-35/android.jar \
D8=/path/to/android-sdk/build-tools/35.0.0/d8 \
  ./build_modmenu.sh /path/to/base.apk
```

## What the build does

1. Extracts `classes.dex` from the supplied base APK and disassembles it with baksmali.
2. Compiles the mod menu Java 8 source of truth,
   `modmenu/src/com/bossalien/racer01/ModMenu.java` (its nested `LangListener`
   compiles to `ModMenu$LangListener`), with `javac` against `android.jar`
   (platform 35), converts the generated classes to a dex with
   `d8 --min-api 21`, and disassembles that dex to smali intermediates with
   baksmali.
3. Runs `scripts/apply_smali_patch.py` (which now only patches the base APK smali
   tree), stages the generated `ModMenu` and `ModMenu$LangListener` smali into
   `com/bossalien/racer01/`, adds the `ModMenu.attach(activity)` call near the
   end of `CSRPlayerActivity.onCreate`, patches
   `CSRPlayerActivity.getLanguages(I)` to honor the mod's persisted language
   override, and shortens three synchronous 500 ms notification-service IPC waits
   in `l.smali` to 50 ms to avoid dialogue/cutscene UI stalls.
4. Assembles a new `classes.dex`.
5. Compiles `modkit/modmenu.c` + `modkit/hook.c` into `libmodmenu.so`.
6. Extracts the required game GUI elements from the base APK's Unity assets with
   `scripts/extract_gui_assets.py` and stages them as `assets/modmenu/*.png`.
7. Repacks the APK using `scripts/repack_apk.py`, preserving every unrelated entry's
   compressed bytes and compression method (`resources.arsc` stays `ZIP_STORED`).
8. Signs the APK with `apksigner`.
9. Runs `scripts/verify_apk.py`, which checks that only `classes.dex` changed,
   `libmodmenu.so` and `assets/modmenu/*.png` were added, signature entries changed,
   and `resources.arsc` / `libil2cpp.so` / other game entries are identical to the base APK.

## Install

The package name remains `com.naturalmotion.csrracing`. To keep the original game
installed alongside the modded copy, install the signed output through an app cloner.
Make a backup/save copy before testing; all resource actions modify the active profile.

## Repository layout

```text
build_modmenu.sh                One-command base APK -> signed modded APK build
requirements.txt                Python deps for game GUI texture extraction
modmenu/src/com/bossalien/racer01/ModMenu.java  Current game-GUI mod menu Java source (source of truth; nested LangListener -> ModMenu$LangListener)
modmenu/legacy/                 Earlier v1/v2/v4/v5 menu smali versions
modmenu/tools/                  DexCheck / UnityDump Java inspection helpers
modkit/                         Native modmenu.c, hook.c/h and test sources
scripts/setup_tools.sh          Downloads smali/baksmali jars and android.jar into tools/
scripts/apply_smali_patch.py    Patches base APK smali only (activity attach/language override/notification timeouts)
scripts/build_dex.sh            Compiles ModMenu.java, patches smali tree and assembles classes.dex
scripts/build_lib.sh            Builds libmodmenu.so
scripts/extract_gui_assets.py   Extracts game GUI elements from the supplied base APK
scripts/repack_apk.py           Raw-copy APK repacker preserving compression
scripts/verify_apk.py           Verifies modded APK differs only in allowed entries
docs/CSR_REVERSING_REPORT.md    IL2CPP reversing / address reference report
docs/analysis/                  Mod menu, resource manager, UI and native analysis notes
```

The Java source is the source of truth; the generated smali intermediates
(`javac` -> `d8` -> `baksmali`) are build outputs under `build/`, not committed.
Build intermediates go to `build/`; signed output goes to `dist/`; downloaded
toolchain jars and `android.jar` go to `tools/`. All three directories are
gitignored.

## Notes

- No base APK, game assets, images, jars, `.dex`, `.so`, `.class`, or keystore files
  are included in this repository. The game GUI PNGs used by the mod menu are extracted
  from your supplied base APK into `assets/modmenu/` during the build, and
  `tools/android.jar` is downloaded by `scripts/setup_tools.sh`.
- The mod menu UI is edited in `modmenu/src/com/bossalien/racer01/ModMenu.java`
  (nested `LangListener` compiles to `ModMenu$LangListener`); the old hand-written
  `ModMenu.smali` / `ModMenu$LangListener.smali` files are no longer part of the repo.
- `docs/` records the reversing process and exact hook/patch offsets for the 5.1.5
  arm64-v8a build.
- Use only with a base APK you are legally entitled to modify.
