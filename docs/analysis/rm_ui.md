# ModMenu v2 — Resource Manager + main-panel cleanup

Output: `work/modmenu/ModMenu_v2.smali` (new file; original `work/modmenu/ModMenu.smali` untouched).

> **Current source:** This is a historical v2 design note using `work/` scratch paths.
> The current mod menu UI is maintained as Java source at
> `modmenu/src/com/bossalien/racer01/ModMenu.java` (nested `LangListener` ->
> `ModMenu$LangListener`); edit that file and rebuild with `./build_modmenu.sh`.

## Class structure

`com.bossalien.racer01.ModMenu` still extends `Object` and implements
`View.OnClickListener`, `View.OnTouchListener`, `Runnable`. Only Android framework
widgets/APIs are used (`LinearLayout`, `ScrollView`, `Button`, `TextView`, `CheckBox`,
`GradientDrawable`, `ColorStateList`, `FrameLayout.LayoutParams`); no resource IDs or
AndroidX.

Main-panel fields: `panel`, `statusView`, `cbs[4]`, `btnAllOn`, `btnAllOff`, `btnClose`,
`btnResources`, drag fields (`downRawX/Y`, `startX/Y`, `dragging`, `touchSlop`).

Resource-panel fields: `resourcePanel`, `resourceStatusView`, `resourceControls`,
`resourceScroll`, `resourceContent`, `btnResCars`, `btnResUpgrades`, `btnResBack`,
`btnResClose`, `resourceVisible`, `resourceTab`, `carPage`.

Static fields: `KEYS[4] = {"fuel","nitrous","autoshift","win"}`,
`LABELS[4] = {"Infinite Fuel","Unlimited Super Nitrous","Auto Perfect Shift","Instant Win Race"}`,
`IDS[4] = {0,3,4,5}`, `VALID_MASK = 0x39`, `FLAG_COUNT = 4`.

## Main panel / flags

- Exactly 4 checkboxes, indexed 0..3 but JNI flag IDs are read from `IDS`:
  `Infinite Fuel`=0, `Unlimited Super Nitrous`=3, `Auto Perfect Shift`=4,
  `Instant Win Race`=5. Old flag IDs 1 and 2 are never referenced or set.
- Config (`files/modmenu.cfg`) writes named lines (fuel/nitrous/autoshift/win) plus
  `flags=<bitmask>` computed with bits 0,3,4,5 (e.g. all four = `flags=57` = `0x39`).
- `readConfigMask()` parses only `flags=` and masks with `0x39`, so legacy bits 1/2 are
  dropped on restore. If `sNativeLoaded`, set bits are applied with
  `nativeSetFlag(id, 1)` and checkbox state comes from `nativeGetFlag(id)`; otherwise
  checkbox state comes from the config mask.
- `ALL ON` / `ALL OFF` call `setAll()` which loops only the 4 entries of `IDS`.
- Status line remains `native=OK  flags=0x...` / `native=OFF  flags=0x...`.
- Main panel rows: row1 `ALL ON`/`ALL OFF`; row2 `RESOURCES`/`CLOSE`.

## Resource Manager panel

Second vertical `LinearLayout` added via `Activity.addContentView` with the same
top-left position (8dp, 56dp) and 240dp width as the main panel, initially `GONE`.
Opening `RESOURCES` hides the main panel and shows this panel; `BACK` returns to the main
panel; `CLOSE` (main or resource panel) hides both. `updateResourceStatus()` shows
`native=OK  cars=...  upgrades=...  car=...` or
`native=OFF  (resource actions disabled)`.

Layout: title `RESOURCE MANAGER`, status TextView, tabs row `CARS`/`UPGRADES`,
`resourceControls` (tab header/action/pagination rows), fixed-height `ScrollView`
(320dp) containing `resourceContent` rows, bottom row `BACK`/`CLOSE`.

### CARS tab (`showCarsTab`)

- Controls: `GIVE ALL` / `REVOKE ALL`; pagination `PREV` / page label / `NEXT`.
- Page size 20. Page label: `CARS <page>/<total>  owned=<Y>` (1-based page, `0/0` if no
  cars).
- One full-width Button per car on the current page, built into `resourceContent`.
  Text: `[OWNED] <idx>. <name> (tap revoke)` or
  `[BUY] <idx>. <name> (tap give)`; index is 0-based native index. Name falls back to
  `Car <idx>` when `nativeGetCarName(idx)` is null/empty.
- Car button tag = `Integer.valueOf(idx)`. Clicking checks `nativeIsCarOwned(idx)`,
  calls `nativeRevokeCar(idx)` when owned or `nativeGiveCar(idx)` when not, then rebuilds
  the page and status line. `GIVE ALL`/`REVOKE ALL` call the corresponding batch JNI
  method and rebuild; `PREV`/`NEXT` change `carPage` and rebuild (clamped in
  `showCarsTab`).

### UPGRADES tab (`showUpgradesTab`)

- Controls header: `Upgrades: <nativeGetSelectedCarName()>` (fallback `Unknown`).
- Row1: `MAX ALL` / `ZERO ALL` (current selected car: `nativeGiveAllUpgrades()` /
  `nativeRevokeAllUpgrades()`).
- Row2: `ALL CARS MAX` / `ALL CARS ZERO` (all cars: `nativeGiveAllCarsUpgrades()` /
  `nativeRevokeAllCarsUpgrades()`).
- Rows `0..nativeGetUpgradeCount()-1` built into `resourceContent`: horizontal
  LinearLayout with TextView weight 1 `"<name>  LVL <lvl>/5"` (name fallback
  `Upgrade <type>`) and small `MAX` / `0` buttons.
- `MAX` calls `nativeSetUpgradeLevel(type, 5)`; `0` calls
  `nativeSetUpgradeLevel(type, 0)`; the tab and status line are rebuilt after each
  action, so selected car label and levels are refreshed.

### Click/tag routing (`onClick` wrapper -> `handleClick`)

1. Field comparisons in order: floating button, `btnAllOn`, `btnAllOff`, `btnClose`,
   `btnResources`, `btnResCars`, `btnResUpgrades`, `btnResBack`, `btnResClose`.
2. Checkbox array match: reads checked state, calls `nativeSetFlag(IDS[i], 0/1)`,
   saves config, updates main status.
3. Otherwise reads `view.getTag()` and requires `Integer`:
   - `resourceTab == 0` (CARS): tag `>=0` is car index; negative special tags:
     `-101` GIVE ALL (0xffffff9b / `-0x65`), `-102` REVOKE ALL (`-0x66`),
     `-103` PREV (`-0x67`), `-104` NEXT (`-0x68`).
   - `resourceTab == 1` (UPGRADES): tag `>=0` encodes upgrade action:
     `type*2` = MAX, `type*2+1` = ZERO (type = tag >> 1); negative special tags:
     `-201` MAX ALL (`-0xc9`), `-202` ZERO ALL (`-0xca`),
     `-203` ALL CARS MAX (`-0xcb`), `-204` ALL CARS ZERO (`-0xcc`).

## Draggable MOD button

`createFloatingButton()` sets clickable, OnClick and OnTouch listeners; it is added via
`addContentView` last (after both panels) so it stays on top.

`onTouch` wraps `handleTouch` in `try/catch Throwable` (returns false on exception).
`handleTouch` uses `getActionMasked()`:

- `ACTION_DOWN`: records `view.getX()/getY()` into `startX/startY`, raw touch into
  `downRawX/downRawY`, sets `dragging=false`, computes touch slop from
  `ViewConfiguration.get(activity).getScaledTouchSlop()` (fallback 8px), returns true.
- `ACTION_MOVE`: computes raw delta; if not dragging, sets `dragging=true` once either
  abs(dx) or abs(dy) exceeds touch slop. When dragging, sets `x=startX+dx`, `y=startY+dy`,
  clamps to `[0, widthPixels - view.getWidth()]` and
  `[0, heightPixels - view.getHeight()]` (min 0 if view larger than screen), and applies
  `view.setX(x)/setY(y)`. Remaining moves below slop and all drag moves return true.
- `ACTION_UP`: if `dragging == false`, calls `view.performClick()` (toggles main panel);
  if dragged, does not click. Resets `dragging=false`, returns true.
- `ACTION_CANCEL`: resets `dragging=false`, returns true.

## JNI declaration / wrapper contract

Exactly these native methods are declared (all `public static native`):

- Existing: `nativeInit()V`, `nativeSetFlag(II)V`, `nativeGetFlag(I)I`,
  `nativeSetNumber(II)V`
- Cars: `nativeGetCarCount()I`, `nativeGetCarName(I)Ljava/lang/String;`,
  `nativeIsCarOwned(I)I`, `nativeGiveCar(I)V`, `nativeRevokeCar(I)V`,
  `nativeGiveAllCars()V`, `nativeRevokeAllCars()V`
- Upgrades: `nativeGetUpgradeCount()I`,
  `nativeGetUpgradeName(I)Ljava/lang/String;`, `nativeGetUpgradeLevel(I)I`,
  `nativeSetUpgradeLevel(II)V`, `nativeGiveAllUpgrades()V`,
  `nativeRevokeAllUpgrades()V`, `nativeGiveAllCarsUpgrades()V`,
  `nativeRevokeAllCarsUpgrades()V`, `nativeGetSelectedCarName()Ljava/lang/String;`

Every native call goes through a private static `callNative*` wrapper with
`try/catch Throwable`; getters return defaults (`0`, `null`) and void setters quietly
return. UI construction is inside `buildUiSafe` try/catch; `onClick` wraps `handleClick`
in try/catch; `onTouch` wraps `handleTouch` in try/catch.

Assumptions:
- `nativeGiveAllUpgrades()` / `nativeRevokeAllUpgrades()` mean all upgrade types for the
  currently selected car; `nativeGiveAllCarsUpgrades()` /
  `nativeRevokeAllCarsUpgrades()` apply to all cars.
- `nativeGetUpgradeLevel(I)` returns level 0..5 (UI displays `/5`, MAX sets 5, 0 sets 0).
- Car and upgrade indices are 0-based; `nativeGetCarName`/`nativeGetUpgradeName` may
  return null and UI falls back to `Car <idx>` / `Upgrade <type>`.
- If `libmodmenu.so` fails to load, `sNativeLoaded=false`, status shows OFF/disabled and
  the resource lists render empty fallback rows. If the library loads but new JNI symbols
  are absent, per-call wrappers catch `UnsatisfiedLinkError` and return defaults
  (getters 0/null), so the UI still will not crash.

## Assembly result

Assembled cleanly with existing smali CLI (single-class temp tree, no full classes.dex / APK
rebuild):

```bash
timeout 60 java -Xmx256m -cp 'work/tools/*' org.jf.smali.Main assemble -a 21 \
  -o /data/data/com.termux/files/usr/tmp/opencode/modmenu_v2_build/ModMenu_v2.dex \
  /data/data/com.termux/files/usr/tmp/opencode/modmenu_v2_build/smali
```

Result: exit 0, `ModMenu_v2.dex` 16,904 bytes, DexCheck reports 1 class `ModMenu`
with all 20 native methods and `attach`, `onClick`, `onTouch`, `run`, `<clinit>`.

## Issues / notes

- UI is not runtime-exercised here (no device install / full APK). Touch, pagination and
  upgrade actions were reviewed analytically after assembly.
- Resource panel is the same 240dp width as the main panel; long car-name buttons may wrap
  or clip on very narrow screens. ScrollView height is fixed at 320dp as requested.
- Current `work/modkit/modmenu.c` would need the new JNI symbols implemented on the native
  side; missing symbols degrade safely as described above.
- `dalvikvm` smoke runs abort in this environment even for the pre-existing
  `work/modmenu/out/verify.dex`, so that test was not usable as an additional signal.
