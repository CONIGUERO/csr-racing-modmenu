# CSR Racing 5.1.5 — In-Game Floating Mod Menu (DEX/smali + libmodmenu.so)

This document covers the Java/smali side of the floating mod menu and how it links to a
separate native library (`lib/arm64-v8a/libmodmenu.so`). No large APK was built or signed
during this investigation.

> **Current source:** This is a historical record of the early v1 investigation and
> its `work/` scratch paths. The current mod menu UI is maintained as Java source at
> `modmenu/src/com/bossalien/racer01/ModMenu.java` (nested `LangListener` ->
> `ModMenu$LangListener`) and compiled to smali intermediates during the repo build;
> see `README.md` and `docs/analysis/MODMENU_IMPLEMENTATION.md`.

## Deliverables

```text
work/modmenu/ModMenu.smali                 complete hand-written smali class
work/modmenu/apply_smali_patch.py          idempotent installer + CSRPlayerActivity patch
work/modmenu/build_dex.sh                  assembles ModMenu.dex and classes-modmenu.dex
work/modmenu/out/ModMenu.dex               standalone ModMenu test dex (9,600 bytes)
work/modmenu/out/classes-modmenu.dex       full patched dex (2,649,964 bytes)
work/classes-modmenu.dex                   same full dex, ready for APK injection
work/modmenu/CSRPlayerActivity.smali.orig  backup of pre-patch CSRPlayerActivity
work/modmenu/replace_apk_entry.py.bak      backup of original replace_apk_entry.py
work/classes.orig.dex                      original classes.dex from the APK (audit reference)
```

`work/modkit/libmodmenu.so` (built earlier by the native-side work) exports the matching
JNI symbols:

```text
Java_com_bossalien_racer01_ModMenu_nativeInit
Java_com_bossalien_racer01_ModMenu_nativeSetFlag
Java_com_bossalien_racer01_ModMenu_nativeGetFlag
```

The current `work/modkit/modmenu.c` does **not** implement `nativeSetNumber`; the smali
declares it for future use and wraps calls in `try/catch Throwable`, so a missing symbol
would be caught. The UI does not call it today.

---

## 1. Safe injection point in `CSRPlayerActivity`

### Activity hierarchy

- `com.bossalien.racer01.CSRPlayerActivity` extends `com.unity3d.player.UnityPlayerActivity`.
- `UnityPlayerActivity.onCreate` (in `work/manifest_only/smali/com/unity3d/player/UnityPlayerActivity.smali`)
  calls `super.onCreate`, creates `UnityPlayer`, calls
  `setContentView(mUnityPlayer)`, requests focus, and shows the freeiap "Mod by LITEAPKS"
  toast. The Unity content view therefore already exists immediately after
  `CSRPlayerActivity.onCreate` calls `super.onCreate` at line 8938.
- `CSRPlayerActivity.onCreate` (line 8927, `.locals 8`, params `p0=Activity`, `p1=Bundle`)
  then does all CSR-specific initialization. There is no later `setContentView` in
  `CSRPlayerActivity`; `updateFullscreenMode` only changes window flags. So adding views via
  `Activity.addContentView` at the **end of `onCreate`, just before its `return-void`**,
  attaches them as siblings above the Unity surface and they stay there.

### Exact patch applied to `CSRPlayerActivity.smali`

Anchor block at the end of `onCreate` (lines ~9557–9568):

```smali
    const-string p1, "onCreate END"

    invoke-static {v0, p1}, Landroid/util/Log;->d(Ljava/lang/String;Ljava/lang/String;)I

    invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->attach(Landroid/app/Activity;)V

    return-void
.end method
```

Registers: no new locals needed. In `onCreate` with `.locals 8` and two params, `p0` is
`v8`, so the single-register `invoke-static {p0}` is valid (all registers < 16).
`ModMenu.attach` is idempotent (static `sAttached` guard), null-safe and catches all
exceptions internally, so this cannot break `onCreate`.

Optional extra resilience (not applied): adding the same
`invoke-static {p0}, Lcom/bossalien/racer01/ModMenu;->attach(Landroid/app/Activity;)V`
to `CSRPlayerActivity.onWindowFocusChanged(Z)V` (has `.locals 2`, `p0` valid) would retry
if the first attach failed (failure resets `sAttached`). With the current code a UI failure
is only logged, so one injection point in `onCreate` is sufficient.

### `ModMenu.attach` threading / crash-proofing

1. `<clinit>` runs `System.loadLibrary("modmenu")` inside `try { } catch (Throwable)`;
   `sNativeLoaded` is set only on success.
2. `attach(Activity)` returns on null/duplicate, calls `callNativeInit()` (wrapped in
   `try/catch Throwable`), creates a `ModMenu` instance, and calls `start(activity)`.
3. `start` checks `Looper.myLooper() == Looper.getMainLooper()`. If not on the main thread
   it calls `activity.runOnUiThread(this)` (`ModMenu` implements `Runnable`); otherwise it
   calls `buildUiSafe()`.
4. `buildUiSafe()` wraps all view creation in `try/catch Throwable` and logs
   `"buildUi failed"` with tag `CSRModMenu`; it never throws into the game.
5. All JNI calls (`nativeInit`, `nativeSetFlag`, `nativeGetFlag`, `nativeSetNumber`) go
   through static helpers with `try/catch Throwable`, so a missing/broken native library
   degrades to the config-file fallback instead of crashing.
6. `addContentView` is used (not `WindowManager`), so no `SYSTEM_ALERT_WINDOW` permission or
   window token is needed. Root content parent is a `FrameLayout`; we pass
   `android.widget.FrameLayout$LayoutParams`.

---

## 2. `ModMenu` class contract and UI

Class: `com.bossalien.racer01.ModMenu` (extends `Object`; implements
`View.OnClickListener`, `View.OnTouchListener`, `Runnable`). Only Android framework APIs
and no resource IDs are used (`android.widget.*`, `android.view.*`,
`android.graphics.drawable.GradientDrawable`, `android.content.res.ColorStateList`).

### Native/JNI contract

```smali
.method public static native nativeInit()V
.method public static native nativeSetFlag(II)V
.method public static native nativeGetFlag(I)I
.method public static native nativeSetNumber(II)V
```

- `<clinit>`: `System.loadLibrary("modmenu")`, catches `Throwable`, sets `sNativeLoaded`.
- `attach(Activity)` calls `nativeInit()` once (via safe wrapper).
- Every checkbox click calls `nativeSetFlag(id, 0/1)` (via safe wrapper).
- Initial state: if the native lib loaded, the class first restores bits from
  `files/modmenu.cfg` into native via `nativeSetFlag(i, 1)` for set bits, then reads
  `nativeGetFlag(i)` to set checkbox state. If the lib is not loaded it uses the config bits
  directly.
- `nativeSetNumber(int id, int value)` is declared and has helper `callNativeSetNumber`,
  reserved for future preset/number controls; current `modmenu.c` has no symbol for it and
  the UI does not call it.

### Flag IDs (currently 6, `FLAG_COUNT = 6`)

| id | config key | UI label |
|---:|---|---|
| 0 | `fuel` | Infinite Fuel |
| 1 | `cars` | Unlock / Free Cars |
| 2 | `upgrades` | Free / Max Upgrades |
| 3 | `nitrous` | Unlimited Super Nitrous |
| 4 | `autoshift` | Auto Perfect Shift |
| 5 | `win` | Instant Win Race |

To add a flag later: update `KEYS`, `LABELS`, `FLAG_COUNT` (and native side).

### UI layout

- Floating `Button` with text `"MOD"`, `Typeface.DEFAULT_BOLD`, white text, blue rounded
  `GradientDrawable` fill (`0xDD1565C0`) with cyan stroke (`0xFF00E5FF`), padding/size in
  dp computed from `DisplayMetrics.density`. Positioned top-left via
  `FrameLayout$LayoutParams` (`gravity=0x33`, margins 8dp), added with `addContentView`
  **after** the panel so it stays on top.
- Touch handling on the MOD button (`onTouch`): drag with 4dp slop, moves the view with
  `setTranslationX/Y`, clamped to screen pixels minus view size; tap (`ACTION_UP` without
  drag) calls `performClick()`, which invokes `onClick` to toggle the panel. Consumes touch
  events so they do not leak into Unity while dragging/tapping the button.
- Panel: `LinearLayout` vertical, width 240dp, wrap content, dark rounded background
  (`0xEE1A1A1A`, cyan 1dp stroke), 12dp padding, initially `View.GONE`. Content:
  - Title `TextView` `"CSR MOD MENU"` (16sp bold cyan).
  - Status `TextView` showing `native=OK  flags=0x3F` (or `native=OFF` when lib failed),
    updated on every toggle.
  - Six `CheckBox`es with labels above, white text, cyan `buttonTintList` via
    `ColorStateList.valueOf(0xFF00E5FF)`; each has `OnClickListener = ModMenu.this`.
  - Horizontal button row: `ALL ON`, `ALL OFF`, `CLOSE` with equal weights.
- Click dispatching (`onClick`): compares `view` against `floatingButton`, `btnAllOn`,
  `btnAllOff`, `btnClose`, otherwise finds the clicked checkbox in `cbs[]`; calls
  `nativeSetFlag(i, checked)`, writes config, updates status. `ALL ON/OFF` sets all six,
  calls `nativeSetFlag` for each, saves and updates status. `CLOSE` hides the panel.

### Config file mirror (fallback / no-JNI polling)

Written on every toggle and all-on/off to:

```text
<activity.getFilesDir()>/modmenu.cfg      (e.g. /data/data/<pkg>/files/modmenu.cfg)
```

Format (human-readable named lines plus a bitmask line for simple restore):

```text
fuel=1
cars=1
upgrades=1
nitrous=1
autoshift=1
win=0
flags=61
```

Native `libil2cpp.so` hooks can poll this file without JNI by deriving the package from
`/proc/self/cmdline` (works with app cloners because the data dir matches the installed
package) and reading `<data-dir>/files/modmenu.cfg`. Note the Java side writes the file on
toggle; native hooks should watch mtime or re-read periodically. The JNI flag array in
`libmodmenu.so` (`g_flags[32]`) remains the primary synchronous state.

---

## 3. Assembly and verification

### `work/tools` smali CLI issue

`work/tools/*` contains `smali.jar` 2.5.x plus dependencies (`dexlib2`, `guava`, `antlr`,
`jcommander`, `util`). Running `java -cp 'work/tools/*' org.jf.smali.Main` with **no args**
or `--help` crashes with:

```text
Exception in thread "main" java.lang.NoSuchMethodError:
'com.beust.jcommander.ParameterDescription com.beust.jcommander.JCommander.getMainParameter()'
    at org.jf.util.jcommander.HelpFormatter.format(HelpFormatter.java:165)
```

That is only the help/usage formatter ABI mismatch (`jcommander.jar` has
`getMainParameterValue()`/`MainParameter` while smali expects old `ParameterDescription`).
The `assemble` subcommand itself parses and works normally — do not pass `--help`/no args.

Working command syntax (output option first, then directory containing `.smali` tree):

```bash
# single class test
java -Xmx256m -cp 'work/tools/*' org.jf.smali.Main assemble -a 21 \
  -o work/modmenu/out/ModMenu.dex work/modmenu/smali

# full tree (3160 classes, ~3.5 s, ran comfortably with 1 GB max heap)
java -Xmx1024m -cp 'work/tools/*' org.jf.smali.Main assemble -a 21 \
  -o work/modmenu/out/classes-modmenu.dex work/manifest_only/smali
```

`bash work/modmenu/build_dex.sh` runs the patch script, both assemblies, and copies the
full dex to `work/classes-modmenu.dex`. Note there is a `classes.dex` old file from
earlier; always check timestamps/output paths.

### Verification performed

- `ModMenu.dex` assembled cleanly (9,600 bytes); full tree assembled cleanly to
  2,649,964 bytes in ~3.1–3.8 s wall time on device (no OOM; avoid `-Xmx` above 1g in
  Termux).
- `javac`-ed `work/modmenu/tools/DexCheck.java` (dexlib2) confirms:
  - 3160 classes in patched dex vs 3159 in original (`ModMenu` added).
  - `Lcom/bossalien/racer01/ModMenu;` present with `<clinit>`, `attach`, three+one native
    methods, `onClick`, `onTouch`, `run`.
  - `CSRPlayerActivity.onCreate` contains
    `Lcom/bossalien/racer01/ModMenu;->attach(Landroid/app/Activity;)V`.
- ART smoke test: assembled a tiny `Test` class calling `ModMenu.attach(null)` together
  with `ModMenu.smali` (`work/modmenu/out/verify.dex`), ran via Termux `dalvikvm`; exited 0
  with no VerifyError/ExceptionInInitializerError (also exercises `<clinit>`'s
  `loadLibrary` failure catch + `Log.w` path).
- `apply_smali_patch.py` is idempotent (second run prints "already patched").

---

## 4. APK injection, stored `resources.arsc`, signing

### `replace_apk_entry.py` update for new entry

`work/replace_apk_entry.py` previously raised `f"{TARGET} not found"` if the entry was not
already in the APK. That works for replacing `classes.dex`, but `lib/arm64-v8a/libmodmenu.so`
is a **new** entry. The script was extended (backup: `work/modmenu/replace_apk_entry.py.bak`)
so a missing target is appended as a deflated entry (method 8) with valid local/central
headers and EOCD; existing entries are still copied byte-for-byte from their local headers,
preserving compression methods (critically `resources.arsc` stays `ZIP_STORED`).

Tested on a synthetic mini APK (stored `resources.arsc` and `assets/csr.txt`, deflated
`AndroidManifest.xml`/`classes.dex`): replacing `classes.dex` and adding
`lib/arm64-v8a/libmodmenu.so` produced valid zips (`testzip` OK), `resources.arsc` remained
stored and byte-identical, other entries unchanged, new lib deflated and byte-identical.
Original APK has `classes.dex` deflated, `libil2cpp.so` deflated, `resources.arsc` stored.

### Exact commands (not executed on the 563 MB APK here)

```bash
cd /data/data/com.termux/files/home/csr
bash work/modmenu/build_dex.sh

# 1) replace existing classes.dex (keeps deflated method)
python3 work/replace_apk_entry.py \
  csr-racing-v5.1.5-freeiap.apk \
  classes.dex \
  work/classes-modmenu.dex \
  work/modmenu-step1.apk

# 2) add new lib/arm64-v8a/libmodmenu.so (deflated new entry; native library built by modkit)
python3 work/replace_apk_entry.py \
  work/modmenu-step1.apk \
  lib/arm64-v8a/libmodmenu.so \
  work/modkit/libmodmenu.so \
  work/modmenu-step2-unsigned.apk

rm -f work/modmenu-step1.apk   # ~563 MB intermediate; not needed after step 2

# 3) sign with existing test keystore (alias/key pass dailybattle)
apksigner sign \
  --ks work/dailybattle.keystore \
  --ks-key-alias dailybattle \
  --ks-pass pass:dailybattle \
  --key-pass pass:dailybattle \
  --out work/csr-racing-modmenu.apk \
  work/modmenu-step2-unsigned.apk

# 4) verify
apksigner verify --verbose --print-certs work/csr-racing-modmenu.apk
unzip -t work/csr-racing-modmenu.apk
```

Note: each full-size pass writes a ~563 MB file; storage is tight in `work/` (already
several 563 MB APKs). If avoiding the intermediate is important, the loop in
`replace_apk_entry.py` can be extended to take multiple replace/add pairs in one pass, but
the existing single-entry CLI remains unchanged and works. Do not run on a shaky Termux
session without checking free space.

Since `ModMenu.<clinit>` calls `System.loadLibrary("modmenu")`, libmodmenu.so must be under
`lib/arm64-v8a/` and the APK has `android:extractNativeLibs="true"` (original manifest), so
deflated native libs are extracted by the installer and load normally. Verify with
`logcat -s CSRModMenu` on a cloned install: `native=OK` in the panel means JNI loaded;
`native=OFF` means the panel still works using `modmenu.cfg`.

### Package rename / manifest clarification

- Final APK must keep original package `com.naturalmotion.csrracing`; clone side-by-side with
  an external app cloner (report §7.4). Manual rename caused
  `Resources$NotFoundException: String resource ID #0x0` because `getIdentifier(name, type,
  getPackageName())` returns 0 when manifest package and `resources.arsc` package disagree
  (seen in `crash2.log` for `com.naturalmotion.csrclones`).
- `work/manifest_only/AndroidManifest.xml` is **decoded text** and its hash differs from the
  original binary manifest (apktool re-encoded / warnings on unresolved theme/label attrs),
  but its `package=` attribute is currently the original
  `com.naturalmotion.csrracing` (no `csrclone` remnants). The original binary manifest is
  preserved at `work/manifest_only/original/AndroidManifest.xml` and `work/manifest.bin`
  (both hash-match the APK entry), and `work/manifest_only/resources.arsc` hash-matches the
  original APK `resources.arsc` (`15290f38…`).
- This patch workflow **does not rebuild the manifest or resources.arsc at all**: it only
  swaps `classes.dex` and adds `lib/arm64-v8a/libmodmenu.so` into the original APK, copying
  every other entry (including original binary manifest and stored `resources.arsc`)
  verbatim. So even if the decoded `manifest_only/AndroidManifest.xml` had edits from
  earlier experiments, they do not enter the APK. Do not run apktool `b`/rebuild here.

---

## 5. `UnityPlayer.smali` audit (previous 03:04 modification)

Compared `work/manifest_only/smali/com/unity3d/player/UnityPlayer.smali` against the
original `work/classes.orig.dex` by disassembling only
`Lcom/unity3d/player/UnityPlayer;->a(Landroid/content/Context;)Ljava/lang/String;` with
dexlib2 (`work/modmenu/tools/UnityDump.java`):

- **Original**:
  ```smali
  const-string v2, "string"
  invoke-virtual {p0}, Landroid/content/Context;->getPackageName()Ljava/lang/String;
  move-result-object p0
  const-string v3, "game_view_content_description"
  invoke-virtual {v1, v3, v2, p0}, Landroid/content/res/Resources;->getIdentifier(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)I
  ```
- **Previous agent's 03:04 state**: replaced the `getPackageName()` call with
  `const-string p0, "com.naturalmotion.csrracing"` (hardcoded original package), apparently
  part of the abandoned manual package-rename experiments. `classes-patched.dex` (03:04)
  was built from that tree.
- **Action taken here**: reverted that method to the original `getPackageName()` call so the
  dex matches the original game behavior and works both with original package and with a
  cloner that properly renames the resource package. Re-disassembly after rebuild confirms
  bytecode/instruction sequence matches `classes.orig.dex` exactly. Only `UnityPlayer.smali`
  was newer than the 23:50 decode timestamp before our changes; our additions are
  `ModMenu.smali` and the single `attach` call in `CSRPlayerActivity.smali` (its pre-patch
  copy is backed up at `work/modmenu/CSRPlayerActivity.smali.orig`).

`work/classes-modmenu.dex` is therefore the canonical dex: original freeiap APK classes +
`ModMenu` + `onCreate` attach hook, with `UnityPlayer` restored to original.

---

## 6. Caveats / runtime checklist

- Don't run full apktool baksmali on `classes.dex`; tree already exists and full smali
  assembly takes only ~3 s with `-Xmx1024m`.
- `work/modkit/libmodmenu.so` is arm64 Android 24 ELF, 13,520 bytes; keep it in sync with
  the native agent's builds (JNI names must stay `Java_com_bossalien_racer01_ModMenu_*`).
- UI is added at end of `CSRPlayerActivity.onCreate`; if a future edit changes that anchor,
  re-run `apply_smali_patch.py` after updating its anchor or patch manually before
  `return-void`.
- `ALL ON` sets all six flags including `Instant Win Race`; for normal play use individual
  toggles.
- Panel/controls use only framework widgets and colors, so no resources or AndroidX
  dependency is introduced; `Button`/`CheckBox` default minimum sizes are overridden only
  for the floating MOD button (52×36dp) and backgrounds/tints are explicit.
- If device install rejects the final APK despite `apksigner verify`, recheck that
  `resources.arsc` is still stored (method 0) via `unzip -lv`; that was the prior failure
  mode.
