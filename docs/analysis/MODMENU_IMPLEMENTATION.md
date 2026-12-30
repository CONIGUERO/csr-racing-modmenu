# CSR Racing 5.1.5 — Mod Menu Implementation (latest: v43)

> **Where to start:** The latest build is **v43**, which makes **Auto Perfect
> Shift + Start** work correctly in Relay/AutoHeadstart countdowns (`HOLDING`
> text) while preserving the opponent's headstart: the visible
> `HeadstartRaceCountdown` GO is held after `1` until the headstart delay is
> over and the needle is in the perfect launch band, the game's automatic
> neutral launch input is suppressed only while the flag controls the start,
> `SpeedMileStoneTimer.Begin` is called on the auto-launch path so race times
> are real, and the `YOU WIN` / `YOU LOSE` banner uses the normal fade-out
> timing. The v42 **Instant Progress** pin-retention fix, v41 perfect-start
> feature, v40 title-bar window drag optimization, v39 title-bar dragging, v38
> Resource Manager layout, v37 ON-toggle track/knob artwork, v34 Java
> source/UI port, and build flow remain current.
> Version history below is ordered chronologically from **v2 (oldest)** to
> **v40 (newest)**; where recorded, each version's artifacts follow its changes.
> (v3/v4 fix notes are in the **Startup crash fix** and **Final artifacts (v4)**
> sections.) The detailed **v8 Instant Progress** section describes the Instant
> Progress feature introduced in v8; v9–v40 record the fixes and UI changes
> built on it. Reference sections (native hooks, build pipeline, and
> verification) are at the end of the document and describe the current
> Java-source build flow.

## v2 corrections

1. **Draggable MOD button fixed** — `ModMenu.handleTouch` rewritten: uses `getActionMasked`, raw-coordinate delta + touch slop, moves with `view.setX/setY` clamped to screen, click only fires on tap (`performClick`) and not after drag; touch events are consumed.
2. **Old Unlock / Free Cars and Free / Max Upgrades toggles removed** — main panel now has 4 flags only (IDs preserved; Instant Win Race `5` was later replaced by the Instant Progress button in v8): Infinite Fuel `0`, Unlimited Super Nitrous `3`, Auto Perfect Shift `4`, Fix Daily Battle `6`. Legacy flags 1/2/5 are ignored/masked from config. Their old hooks (GetOwnedCar auto-grant, GetCurrentCar/GetCurrentCarUpgradeSetup auto-max, upgrade cost getters) and free car-purchase patches were removed.
3. **Resource Manager panel added** (`RESOURCES` button):
   - **CARS tab**: paginated list of runtime `CarDatabase.GetAllCars` entries (~163, 20/page), each row toggles give/revoke for that car; `GIVE ALL` / `REVOKE ALL` buttons; page/owned status label.
   - **UPGRADES tab** (applies to currently selected owned car): per-type rows (`Engine`, `Turbo`, `Intake`, `Nitrous`, `Body`, `Tires`, `Transmission`) with current level `LVL n/5` and `MAX`/`0` buttons; `MAX ALL`/`ZERO ALL` for current car; `ALL CARS MAX`/`ALL CARS ZERO` for all owned cars.
   - Revocation is clean: cars are removed from `CarsOwned` + `NewCars`, `LastAcquiredCar` cleared, selected car replaced with highest-PP remaining owned car (or database default starter key if none), cached setup/physics rebuilt, profile save requested. Upgrades reset `levelOwned`, `levelFitted`, and `evoOwned` to 0 (max sets all to 5); cached setup/physics rebuilt, save requested. Money/gold balances are never touched.
4. **Unlimited Super Nitrous now works in all races** — in addition to forcing `HaveBoostNitrous=1`, `Account.SuperNitrous(+0x64)=999` and `BoostNitrousUsed=0`, flag 3 dynamically NOPs the remaining race eligibility branch in `RaceCar.Initialise` at `0x647f68` (`tbz w0,#0,0x647f94` `0x36000160` -> `nop` `0xd503201f`). Human car (`w19&1`) falls through to `ApplySuperNitrous(creator, 1.0f)`; AI still uses factor `0.0f` and returns early. HUD/input/activation are automatic once `Engine+0x80` (+0x84) and `Wheels+0x38` are set. Normal-race rewards skip `DoRaceReward` because `IsHighStakesEvent` is unchanged, so boss-challenge state/used count are not mutated. Patches restored when toggle off.

## Startup crash fix (hook install race)

`startcrash.log` showed SIGSEGV at `pc=0` on UnityMain while `nativeInit()` was still installing inline hooks. Each hook was patched to its replacement before the corresponding `orig_*` trampoline pointer was assigned, so a concurrent UnityMain call into an already-patched function (e.g. `get_BoostNitrousUsed`/`get_currentAccount`) jumped to the replacement, which called a still-NULL original pointer.

Fixed by adding `mod_hook_install_b_ex` / `mod_hook_install_b_offset_ex` in `hook.c`: the trampoline pointer is published atomically into the `orig_*` slot **before** the target instruction is patched. All hook wrappers also null-check their original pointers. No post-install assignment block remains.
- `v4` fixes Resource Manager upgrade PP refresh: `rm_apply_all_cars_upgrades_action` now recalculates every owned car's `CurrentPPIndex +0xa4` / `TightLoopQuarterMileTime +0xa8` (temporarily pointing `ProfileData.CurrentlySelectedCarDBKey +0x2a0` at each car and calling `UpdateCurrentPhysicsSetup 0x61837c`, which writes PP via `SetPerformancePotentialStats 0x74a6b0`), then restores/refreshes the real current car. A deferred hook on `CarSelectScreen.Update 0x74fc0c` rebuilds the active My Cars list (`CarSelectScreen.Rebuild 0x74f8b0`) after upgrade actions so PP labels refresh without leaving the screen.
- `v3` adds the **Fix Daily Battle** checkbox (flag id `6`, config key `dailybattle`): dynamically patches/unpatches `PlayerProfile.GetTimeUntilNextDailyBattle` at file offset `0x613e54` (`0x1400004b` `b 0x613f80` ↔ `0x14000031` `b 0x613f18` clamp path).
- Signed with `work/dailybattle.keystore` (alias `dailybattle`, pass `dailybattle`), v1/v2/v3 verified.
- Original package name `com.naturalmotion.csrracing` preserved (use an app cloner for side-by-side install).
- Only changes: patched `classes.dex` (new `com.bossalien.racer01.ModMenu` v2 + existing attach call at end of `CSRPlayerActivity.onCreate`) and new deflated `lib/arm64-v8a/libmodmenu.so`.
- Original `libil2cpp.so`, `AndroidManifest.xml`, `resources.arsc` (still ZIP_STORED), and all other entries copied unchanged.

## Final artifacts (v4)

- `work/CSR-Racing-v5.1.5-ModMenu-v4-oldui.apk` (also copied to `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `da2e6790248f8788ac542ded532503e1f0497722ce93d0921330201e6972ac89`

## v5 UI redesign

Redesigned the whole in-game overlay to replace the flat/dated panel shown in
`modmenudesign1.jpg`:

- **Theme:** dark navy vertical gradient panels, rounded corners, cyan accent bar,
  elevated cards, high-contrast typography, and a cyan-gradient `MOD` launcher button.
- **Main panel:**
  - Header with accent bar, `CSR MOD MENU` title, top-right `×` close button, and the
    `native=OK  flags=0x...` status shown as a compact monospace pill.
  - Feature toggles are now full-row cards with a custom animated-looking pill
    switch (drawn with `StateListDrawable` + rounded layers) instead of default
    Android checkboxes. Tapping anywhere on a row toggles the feature.
  - Compact footer with `ALL ON` (primary cyan), `ALL OFF`, and accent-outlined
    `RESOURCES` buttons, sized to fit the landscape game screen.
- **Resource Manager:**
  - Matching styled header, active/inactive tab highlighting for `CARS` / `UPGRADES`,
    card-styled list rows, single-line ellipsized status line, and a compact fixed-height
    scroll area so the panel fits on screen.
  - Shared styled button/card helpers for cars, upgrades, paging, and footer actions.
- **Behavior preserved:** all 5 flags, config persistence, drag-to-move `MOD` button,
  resource manager commands, and JNI/native symbols are unchanged.

### v5 artifacts

- `work/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `4d8981297d0a9d81aa4d3339f98b7da422e90ac1778f9bc48750f59de2ce484d`
- Previous signed v4 backup: `work/CSR-Racing-v5.1.5-ModMenu-v4-oldui.apk`
- Same package name `com.naturalmotion.csrracing`; use an app cloner for a side-by-side
  install. `resources.arsc` remains `ZIP_STORED`; core game files unchanged.

## v6 Resources redesign

- **Wider Resource Manager:** panel width is now `min(screenWidth - 24dp, max(320dp, 72% screenWidth))`
  so the tab uses much more horizontal space while staying inside screen margins.
- **Browser-style tabs:** compact `CARS` / `UPGRADES` tabs with top-rounded corners sit in a
  left-aligned tab strip above a divider and a styled content pane card. Active tab uses the
  cyan gradient; inactive tab is dark with muted text.
- **Cars tab:**
  - Single compact toolbar row: `GIVE ALL`, `REVOKE ALL`, centered page/owned counter, `PREV`, `NEXT`.
  - Cars are now styled list cards (owned cards get a cyan-tinted fill/stroke and `OWNED` pill;
    unowned cards get a dark card and `ADD`), with the whole row tappable.
  - Compact buttons and 88dp scroll area sized to fit landscape screens.
- **Upgrades tab:**
  - Single-line selected-car header and one 4-button action row (`MAX ALL`, `ZERO ALL`,
    `ALL CARS MAX`, `ALL CARS ZERO`).
  - Each upgrade is a styled card with name left, cyan `LVL n/5` badge, and compact `MAX` / `0` buttons.
  - Compact `BACK` / `CLOSE` buttons are left/right aligned in the footer instead of full-width bars.
- Main panel/behavior unchanged from v5; all native hooks, tags, and resource actions preserved.

### v6 artifacts

- `work/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `09b9074b2960ddd7cc8b473666d21ea5c21944c70bd6e8edc9c969192bde4b60`
- Previous v5 UI APK kept at `work/CSR-Racing-v5.1.5-ModMenu-v5.apk`
- v4 backup kept at `work/CSR-Racing-v5.1.5-ModMenu-v4-oldui.apk`

## v7 Game GUI elements

The overlay now looks like part of CSR Racing by loading real textures extracted from
the supplied base APK's Unity `assets/bin/Data` at build time. Nothing extracted is
committed to the repo: `scripts/extract_gui_assets.py` reads the Texture2D objects
using UnityPy, crops/processes them, and `build_modmenu.sh` repacks them into
`assets/modmenu/*.png`. At runtime `ModMenu.smali` opens those assets via
`AssetManager` → `BitmapFactory` → `BitmapDrawable`.

Game GUI elements used:

- **Panels:** dark steel 3-colour gradient with the game's silver border
  (`makePanelBg`), plus the game's carbon-fibre `top-bar-2` texture tiled into a
  `header_bar` strip at the top of both panels.
- **Branding:** the CSR logo cropped from the game's `LogoAtlas` (`logo_csr`) in the
  header; titles use the game-like condensed bold typeface (`sans-serif-condensed`)
  and game palette (white/silver/gold on dark metal).
- **Floating launcher:** the in-game yellow/orange bevel button
  (`GUIFast_BigButtons`, with the `+` glyph cleaned off to leave the button plate)
  as `mod_button` background with black condensed `MOD` text.
- **Buttons / tabs:** primary actions and active tabs use the game's orange
  `Bar_Energy` texture; secondary buttons and inactive tabs use the game's metallic
  `Bar_Frame` texture; footer/row buttons get game gold/steel fallbacks.
- **Toggles:** ON track uses `Bar_Energy`; OFF track uses `Bar_Frame`, with silver
  circular thumbs instead of default Android checkboxes.
- **Close button:** red X badge cropped from `GUIFast_SmallStuff_Tint` (`close_x`).
- **Main feature icons:** actual game textures for each toggle row — `fuelcost_blue`,
  nitrous bottle from `all-upgrades-icon`, speedometer from `PlayerProfileAtlas`
  (Auto Perfect Shift), and recoloured `Pin_battle` silhouette (Fix Daily Battle);
  the Instant Progress button uses the game's `go_race_button` checkered arrow
  (`icon_win`).
- **Resource Manager:** CARS/UPGRADES tabs get the game's car badge
  (`PlayerProfileAtlas`) and wrench icon; car rows show the car badge and game
  gold/steel owned-state cards; upgrade rows show the game's seven upgrade icons
  cropped from `all-upgrades-icon` (Engine, Turbo, Intake, Nitrous, Body, Tires,
  Transmission) with a game-styled gold `LVL n/5` badge and gold/steel buttons.
- Status lines use the metallic `Bar_Frame` texture / silver text.
- All existing flags, config persistence, drag behaviour, JNI hooks, resource
  actions, tags, and click routing are unchanged.

### v7 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (built from base APK)
- `work/CSR-Racing-v5.1.5-ModMenu-v7.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `f5e480d72b619b884014950dc777ebb246014181e79a71aca14faed454cff398`
- Signed with the same `work/dailybattle.keystore` key as v3–v6
  (`CN=DailyBattlePatch`, cert SHA-256
  `1b76b86238646f223fcfab1c5be9d7988f59b477e99bb4895c6aad2c668392bd`)
  so it updates an existing modded installation; the repo default debug keystore
  will not match prior releases.
- Repack differences: `classes.dex` replaced, `lib/arm64-v8a/libmodmenu.so` added,
  20 PNGs added under `assets/modmenu/`, signature entries updated. `resources.arsc`
  stays `ZIP_STORED` and byte-identical; all other game entries unchanged.

## v8 Instant Progress

The old **Instant Win Race** toggle (flag id `5`) has been replaced by an
**INSTANT PROGRESS** action button in the main panel. It does not toggle a flag and
does not alter `RaceStateRace`; instead it performs the selected map event's win
through the game's own progression APIs on the Unity main thread.

What the button does (`instant_progress_action()` in `modkit/modmenu.c`):

1. **Selected-event tracking:** hooks `EventPane.OnEventSelected` `0x8c2994`,
   `CareerModeMapScreen.OnActivate` `0x72e47c`, `OnDeactivate` `0x72f63c`, and
   `OnEventSelected` `0x7339a8` to remember the active map screen and its selected
   `RaceEventData*`. It refuses to act when the main map is not active or no event is
   selected.
2. **Bind current event:** calls `RaceEventInfo.PopulateFromRaceEvent`
   (`0x8a5cec`) — the same path as `CareerModeMapScreen.OnConfirmedEventStart` — so
   event type flags, rival/car setup, daily-battle rollover (`RaceDailyBattle`), and
   `RaceEventInfo.CurrentEvent` match a normal event start.
3. **Synthetic win result:** allocates two `RaceResultsData` objects with the game's
   class cell `0x186cd60`, sets You as winner (`10.0s`, 200 MPH), Them as loser
   (`15.0s`) and both `EventID`s to the selected event, then publishes them through
   `RaceResultsTracker.set_You` `0x8b9e40` / `set_Them` `0x8b98d4`.
4. **Profile win:** calls `PlayerProfile.RaceCompleted` `0x6168ec`, which updates
   win/entered/mechanic/daily-battle counters and calls `AddEventCompleted`
   (`0x6174a4`) for the selected event ID.
5. **Event-type progression:**
   - **World Tour / special events:** reads `event+0xa8` (`PinDetail`) →
     `PinDetail+0xa8` (`ScheduledPin`) and calls `GameStateFacade.SetPinToRaced`
     `0x7ec488` with `GameStateFacade.get_CurrentWorldTourThemeID` `0x7ebd90`, so the
     pin schedule/sequence/theme completion advances and any deferred narrative scene
     is queued.
   - **Daily Battle:** replicates `RaceRewardScreen.UpdateProfile`'s daily-battle
     handling via `DailyBattleRewardManager.GetReward` `0x5c1dc0`,
     `DailyBattleReward.ApplyToProfile` `0x5c2424`, and
     `PlayerProfile.LogDailyBattleReward` `0x621560`, then applies the remaining event
     reward with `PlayerProfile.RaceReward` `0x6166f4`.
   - **High-stakes / boss events:** calls `BoostNitrous.DoRaceReward` `0x674278`
     (boss-car award, boost status, challenge state) like the normal reward screen.
6. **Rewards:** reads the event's `RaceEventReward` (`event+0x18`) and awards its
   base cash/gold/XP through `PlayerProfile.RaceReward` `0x6166f4` (cash uses
   `RaceEventReward.GetCashReward` `0x8adf74`; daily-battle reward amounts are not
   counted twice).
7. **Post-race flow:** refreshes the map with
   `CareerModeMapScreen.AutoSelectGroupOrEvent` `0x731ff0`, then runs the normal
   post-race cutscene/dialog entry points:
   - `CrewProgressionSetup.PostRaceSetupCrewProgressionScreen` `0x8efd08` (crew
     member/leader/boss defeat cutscenes),
   - `CrewProgressionSetup.PostRaceSetupForNarrativeScene` `0x8eff80` (narrative
     scenes and `HighStakesFinishedScreen` for high-stakes events),
   - `CareerModeMapScreen.ShowDeferredNarrativeSceneIfRequired` `0x737560` for
     deferred World Tour scenes,
   - `ProgressionPopupsDatabase.ShowProgressionPopupForScreen` `0x6422dc` for the
     reward-screen (`0x22`) and map-screen (`2`) progression dialogs.
8. Requests an immediate profile save via `PlayerProfileManager`
   `0x855d28` and reports the result in the panel status line.

The main panel now has **4 toggle flags** (IDs preserved): Infinite Fuel `0`,
Unlimited Super Nitrous `3`, Auto Perfect Shift `4`, Fix Daily Battle `6`. Legacy
flags 1/2/5 are ignored (`VALID_MASK = 0x59`). `modmenu/ModMenu.smali` exposes
`nativeInstantProgress()I` and calls it from the new full-width gold
`INSTANT PROGRESS` button (using the game's checkered-arrow `icon_win` asset).

### v8 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (built from base APK)
- `work/CSR-Racing-v5.1.5-ModMenu-v8.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `6e146bfc2fc62b9d06b00013ce48ab6e71b56216cf6f40d76188b1e8115f5c3c`
- Signed with the same `work/dailybattle.keystore` key as v3–v7
  (`CN=DailyBattlePatch`, cert SHA-256
  `1b76b86238646f223fcfab1c5be9d7988f59b477e99bb4895c6aad2c668392bd`)
  so it updates an existing modded installation.
- Repack differences: `classes.dex` replaced, `lib/arm64-v8a/libmodmenu.so` added,
  20 PNGs added under `assets/modmenu/`, signature entries updated. `resources.arsc`
  stays `ZIP_STORED` and byte-identical; all other game entries unchanged.

## v9 fixes (World Tour / late hook initialization)

The first v8 build could fail on the World Tour Europe team map because
`nativeInit()` runs in `Activity.onCreate` before `libil2cpp.so` is loaded, so the
map/selection hooks were only installed after the first UI click — after the map
had already activated and selected an event. v9:

- retries native initialization in a detached thread as soon as `libil2cpp.so`
  appears (hooks now install during startup, before the frontend map loads);
- resolves the active `CareerModeMapScreen` directly from
  `CSRScreenManager`/`ScreenManager` (`+0x30`) and reads the selected
  `RaceEventData` from `map+0x90` (`EventPane`) → `+0x1f0` (`EventData`), with the
  hooked event as fallback;
- uses `TierXManager.get_CurrentThemeName` (`0x669a98`) as the theme ID passed to
  `GameStateFacade.SetPinToRaced`, matching `RaceRewardScreen.OnActivate`;
- calls `TierXManager.RefreshThemeMap` (`0x66a9f8`) for World Tour/scheduled-pin
  events so `CheckAndIncreaseThemeCompletionLevel`, pin repopulation and theme
  progression update visually on the map;
- adds diagnostic `CSRModMenu` logs for every Instant Progress stage and early
  return.

### v9 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v9.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `5acb94794949d46e1c257e537cd8e9474607672cccc7a5ec63e1ed9252f758a4`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v10 fixes (first-use metadata cell initialization + cutscene timing)

Logs from v9 (`noprogress2.log`, `noprogress3.log`) showed:

- before the first race win, `Instant Progress` returned `-3` immediately because
  the lazily initialized IL2CPP metadata usage cell for `RaceResultsData`
  (class cell `0x186cd60`) was still NULL; after a race, `RaceRewardScreen`
  initialized it and everything worked. v10 calls
  `il2cpp_codegen_initialize_method` (`0x11951ec`) with the usage-set indices
  used by `CareerModeMapScreen.OnAutoCompletePress` (`4302`) and
  `RaceRewardScreen.OnActivate` (`16873`) before reading the `RaceResultsData`,
  `GameStateFacade` and `RaceEventInfo` class cells.
- a World Tour narrative cutscene took ~2.5 s to build, close to the old 3 s
  command dispatch timeout. `OP_INSTANT_PROGRESS` now gets a 15 s timeout.
- when a cutscene/other screen is active, the action now returns distinct code
  `-4` and the panel shows “finish current screen/cutscene first” instead of the
  generic unavailable message.
- added stage/pointer logging for the metadata usage cells and allocation checks.

### v10 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v10.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `be5238ac483d430b4a3d5778e2b1ea31ea53a82a1a8b04ef280f4d1e45c4dc3e`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v11 fixes (proper XP award, daily streak logging, popup screen guard)

While reviewing the v10 logs and matching the game's normal reward flow, three
more issues were fixed:

- `RaceEventReward.XPPrize` (`reward+0x20`) is only an optional override that
  defaults to `-1`; v9/v10 read it directly and clamped it to 0, so Instant
  Progress never awarded XP. v11 computes XP with the same database call as the
  game's reward screen (`XPEventsDatabase.GetXPPrizeForRaceComplete`
  `0x91be7c` with `RaceWon=true`, after guarding the XPEvents configuration
  pointer). Cash remains `RaceEventReward.GetCashReward` and gold is `GoldPrize`.
- for Daily Battle rewards, the streak count logged via
  `PlayerProfile.LogDailyBattleReward` is now re-read after
  `DailyBattleReward.ApplyToProfile` (which increments it), matching
  `RaceRewardScreen.UpdateProfile` instead of passing the pre-apply count.
- progression popup dialogs (`ShowProgressionPopupForScreen` `0x6422dc`) are
  only shown when the main map is still the active final screen, so they are
  not opened over a crew/narrative cutscene screen.
- added final-screen and XP database log lines for diagnostics.

### v11 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v11.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `5e53eaefba917c4234cc6e8830fa85de3840e50b42bf4f43d87c1c0699d11ee4`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v12 fixes (instant map pin refresh for restriction/ladder races)

Instant Progress only called `CareerModeMapScreen.AutoSelectGroupOrEvent`
(`0x731ff0`) on non-World-Tour events. That advances the selected event pane but
does not rebuild the map pins:

- career restriction and ladder pins are created by
  `ProgressionMapPinsDatabase.Populate` (`0x640fb8`) from
  `RaceEventQuery.GetRestrictionEvent` / `GetLadderEvent`, so the existing pin
  still points at the completed event because the game normally rebuilds them in
  `CareerModeMapScreen.OnActivate` / `OnPanelSelected`. v12 clears
  `CareerModeMapEventSelect.RemoveAll` (`0x68faf8`) and re-runs
  `CareerModeMapScreen.SingleplayerPanelSetup` (`0x7318dc`), which repopulates the
  pins and auto-selects the new current event (matching re-entering the map);
- the refresh branch now checks the active `CareerModeMapScreen` pane
  (`get_mapPaneSelected` `0x72e0b0`) instead of only `IsWorldTourRace` /
  scheduled pins, so any event on the TierX/World Tour map (pane `5`, including
  restriction/ladder pins) uses `TierXManager.RefreshThemeMap` (`0x66a9f8`),
  which already clears and repopulates all TierX pins; career panes `0..4` use
  the `RemoveAll` + `SingleplayerPanelSetup` refresh;
- added refresh log line with pane/EventSelect pointers.

### v12 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v12.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `ce82c92894d016abae346566db537f656307943c3afaede54e4c2b564d0d1fe6`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v13 fixes (unlimited-fuel startup hang)

With Unlimited Fuel already persisted on, startup hung on the CSR logo after the
publisher logos. `fuelhang.log` showed repeated managed exceptions:

- `NullReferenceException at IAPDatabase.UpgradedGasTankSize`
- called from `FuelNavBarUI.Awake` and `MetricsCalculate.CurrentFuel` during
  `CSRInitialisation` / `CSRSystemOrderAsync`

The `PlayerProfile.GetFuel` hook returned `FuelManager.CurrentMaxFuel` (`0x8286fc`)
whenever the fuel flag was on. `CurrentMaxFuel` dereferences
`IAPDatabase.Configuration` / `CurrenciesConfiguration` without null guards, but
`GetFuel` is called early in startup before those configs are loaded. The
exception aborted the initialization coroutine, leaving the logo screen.

v13 replaces that call with a null-safe equivalent:

- if the profile has the upgraded fuel tank (`profileData+0x548`), read
  `GameDatabase.IAPs` (`+0x88`) -> `IAPDatabase.Configuration` (`+0x28`) ->
  upgraded tank size (`+0x4c`) only when each pointer is non-null;
- otherwise read `GameDatabase.Currencies` (`+0x40`) ->
  `CurrenciesConfiguration` (`+0x28`) -> fuel config (`+0x18`) -> max fuel
  (`+0x1c`), again guarded;
- if the config is not loaded yet, return the vanilla `GetFuel` result so startup
  continues normally; once config is available, GetFuel reports a full tank;
- `SpendFuel` hook now also only short-circuits when the profile data pointer is
  valid, otherwise it falls back to vanilla.

### v13 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v13.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `4c79f1888ed6c1e6ddd3282d75a2196a102c445a719e288d91e1481d94cff401`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v14 fixes (faster narrative dialogue/cutscene transitions)

Instant Progress on a narrative/dialogue event froze for several seconds before
the scene appeared. `noprogress3.log` showed `PostRaceSetupForNarrativeScene`
blocking the Unity main thread while `CSRNotificationServiceClient` (`l.smali`)
synchronously removed and added local notifications. Each Java IPC call waited
up to 500 ms (`0x1f4`) for `CSRNotificationService` in
`FutureTask.get(500 ms)`; when the service was cold, repeated calls timed out
one after another (five 500 ms stalls = 2.5 s in the log, more on other
devices), freezing the whole game before the cutscene screen appeared.

v14 patches the three wait constants in `l.smali` (methods `b`, `c`, and `f`)
from 500 ms to 50 ms (`0x32`):

- the service `Intent` is still started/delivered asynchronously;
- a timeout already returned 0 / `""`, so this only bounds the worst-case
  main-thread stall and preserves the response when the service answers quickly;
- expected dialogue transition stall drops from 2.5-5 s to roughly 0.25-0.5 s
  (or less once the notification service is warm).

### v14 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v14.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `9db9be94a58489ee2a26df4ca973d24b30561dcc9055ba7fc50a0ab1993b2649`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v15 fixes (menu pinned directly below the MOD button)

The floating **MOD** button was draggable, but the main panel and Resource
Manager panel remained at a fixed top-left position. `ModMenu.smali` now:

- adds `positionPanelsBelowButton()` / `positionPanelView(View,int,int)`;
- anchors both panels' left edge to the floating button's current X and places
  their top just below the button's measured bottom (`buttonY + buttonHeight +
  4dp`);
- clamps the panel to the display bounds using its real/resource-panel width
  and measured height so it stays usable near screen edges;
- repositions the panels on every drag move and whenever the main or Resource
  Manager panel is shown, so the menu follows the MOD button wherever it is
  moved.

### v15 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v15.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `9a61939d4e889139c39dda5fcbd36c36565dbfaeb0ef1804cb1f23dedf9751de`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v16 fixes (panel follows MOD button reliably)

v15 moved the button but the panel stayed at its original top-left position.
The drag path updates the button with `setX`/`setY` before calling the panel
position helper; `onTouch` catches `Throwable` and logs `touch handling failed`,
so an exception in the helper leaves the button moved while the panel remains
fixed. v15 used a `MarginLayoutParams` cast, `setLayoutParams`, `Math.round`, and
an explicit measure pass inside that helper.

v16 removes that fragile path:

- the main and Resource Manager panels are created with zero layout margins, so
  their layout origin is stable at `(0,0)`;
- panels are positioned directly with `View.setX`/`View.setY` using the button's
  absolute X and its bottom + `4dp`;
- width uses `getWidth()` then the layout-param width (no cast), with height
  measured only for a visible panel that has not been laid out yet;
- `float-to-int` replaces `Math.round` and both panels are still clamped to the
  display bounds.

### v16 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v16.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `5257cf309f2d0850bc846481a0396dc7e896d2c99bffa11c0a7a35a8804e08a0`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v17 fixes (correct smali branch polarity in panel positioning)

v16 removed the panel's layout margins, so with no successful repositioning the
menu sat at `(0,0)`. The positioning helper's smali guards were inverted:

- `if-nez v0, :ret` branches when the reference is non-null, so
  `positionPanelsBelowButton` returned immediately because `floatingButton`
  was always present;
- the same polarity issue affected the panel/view/activity null checks, the
  width/height fallback checks (`if-lez` where `if-gtz` was intended), and the
  visible-height check.

v17 corrects every branch (`if-eqz` for null early-return, `if-gtz`/`if-lez`
for positive/zero comparisons), so the helper actually runs, follows the
button during drag, and positions either panel just below it.

### v17 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v17.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `d3724f35445ad4dea60d88ccdec97efcb328811894fa01238f091cb44925ac4c`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v18 fixes (relay event Instant Progress no longer opens broken relay results screen)

`relayfail.log` showed Instant Progress on the 9th Shakedown relay event
completing the event and playing the narrative cutscene, then failing ~5 s
later when the map reactivated:

```
ArgumentOutOfRangeException: Parameter name: index
  at List`1[T].get_Item
  at RelayResultsScreen.InitRaceCompletedAnim ()
  at RelayResultsScreen.SwitchState
```

Cause: `PlayerProfile.RaceCompleted` `0x6168ec` adds a single partial relay
leg to `RelayManager` via `SetRaceResult` `0x87554c` whenever the event has the
relay flag (`event+0x5d`). Instant Progress skips the relay sequence and never
runs `SetupGrindRelay`, so for the relay/grind event `RelayManager.GetRaceCount`
`0x875c24` returns 0 from unset grind state while `GetRacesDone` `0x875ba4`
returns 1. Map activation calls `RelayManager.GoToNextRelayRaceIfRequired`
`0x87633c`, which opened `RelayResultsScreen`; `SetupResultPrefabs` built zero
rows for count 0, then `InitRaceCompletedAnim` indexed row `racesDone - 1` and
threw, leaving the relay screen unresponsive.

v18 calls `RelayManager.ResetRelayData` `0x876284` before and after
`PlayerProfile.RaceCompleted` for relay events, clearing the partial result
list and seen-results flag. `GoToNextRelayRaceIfRequired` then sees
`GetRacesDone() == 0` and does not open the results screen, so Instant Progress
returns straight to the map with the event pin already marked raced.

### v18 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v18.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `8ab00ffd813b4ff9d7b6b085a7df308d5b6717a4f7106bd820a21779a118b84c`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v19 fixes (menu cleanup + per-app language override)

Main panel changes:

- removed the **ALL ON** and **ALL OFF** footer buttons and their `setAll`
  handler; the bottom footer now contains only the **RESOURCES** button;
- added a **SET LANGUAGE** action below **INSTANT PROGRESS**. It opens a
  single-choice dialog with `System default`, `English`, `German`, `Spanish`,
  `French`, `Italian`, `Japanese`, `Korean`, `Portuguese (Brazil)`, `Russian`,
  and `Chinese` (`ModMenu$LangListener.smali` handles selection and dismissal).

Language implementation:

- selected locale is persisted in `modmenu.cfg` as `language=<locale>` (empty
  means system default); `saveConfig()` preserves it alongside the flag mask,
  and `ModMenu.getLanguageOverride(Context)` lazily reads it before/without the
  mod UI being created;
- `scripts/apply_smali_patch.py` now patches
  `CSRPlayerActivity.getLanguages(I)` (the Java system-locale query used by
  `AndroidPlatform.GetCurrentLocale` → `LocalisationManager.GetSystemLanguage`)
  to return the saved override instead of `Locale.getDefault().toString()`, and
  copies `ModMenu$LangListener.smali` into the APK;
- supported locale values mirror Android `Locale.toString()` forms:
  `en_US`, `de_DE`, `es_ES`, `fr_FR`, `it_IT`, `ja_JP`, `ko_KR`, `pt_BR`,
  `ru_RU`, `zh_CN`. The game maps these to its localisation asset codes
  `EN/DE/ES/FR/IT/JA/KO/PT-BR/RU/ZH`;
- selecting a language shows a confirmation toast and takes effect after
  restarting the app (Unity loads localisation at startup), without changing
  the phone's system language.

### v19 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v19.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `2fb5de8b2ca5375692d2efc9e95e2d9abc4ebba3242d86f34a3443c633c40f25`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v20 fixes (normal-size SET LANGUAGE button)

The default `makeButton` steel background uses the game's `bar_frame.png`
asset; its intrinsic height forced the full-width **SET LANGUAGE** button to
render as a tall heavy-framed bar (seen in `menulang.jpg`). v20 applies
`stylePrimaryButton` to **SET LANGUAGE**, matching **RESOURCES** and
**INSTANT PROGRESS** with the compact gold action-button geometry.

### v20 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v20.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `4bcd62dc4907865cc8230f8bfb0d05e867e214bfbac971899aa53eb7f153ff1b`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v21 fixes (black and blue game-style buttons)

Restyled the mod menu controls after the game's black and blue buttons
(`buttonsref.jpg`, `buttonsref2.jpg`, `buttonsref3.jpg`) using pure
`GradientDrawable`/`StateListDrawable` backgrounds instead of the gold
`energy_bar.png` and steel `bar_frame.png` menu-button assets:

- **Default/black buttons** (`makeButton`, `makeTabButton`, `makeSmallButton`,
  inactive resource tabs, BACK/CLOSE, etc.): rounded glossy black button with a
  silver upper gradient fading to pure black at the middle and a dark lower
  bevel; pressed state is flat black with a grey outline;
- **Primary/blue buttons** (`stylePrimaryButton` — INSTANT PROGRESS,
  SET LANGUAGE, RESOURCES, GIVE ALL, MAX ALL, ALL CARS MAX, upgrade MAX — and
  the active resource tab): rounded glossy cyan-blue button with a bright cyan
  border and soft outer glow; pressed state is flat medium blue with a darker
  blue outline; dark navy label text;
- **Panels, row cards and content panes** switched from blue-grey steel to
  near-black gradients with a silver-blue border;
- **Toggle switches** now use the black button track with a grey knob when off
  and the blue button track with a white knob when on;
- **Resource accents**: CARS/UPGRADES headers changed from gold to cyan; OWNED
  and LVL pills use dark blue fills with blue borders and light-cyan text;
- the floating yellow **MOD** button keeps its game plate as in the reference
  screenshot.

### v21 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v21.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `9f847f9d41166242443e3a5cb2f5bd80acca98e94122b8bd1fce141c0b84758a`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v22 fixes (exact in-game black/blue button skins via 9-patch)

Replaced the v21 procedural button gradients with the game's actual button
artwork, reversed from the `GUIFast_SmallStuff_Tint` UI atlas used by the
in-game Options screen and Confirm dialog (`buttonsref*.jpg`):

- **Black glossy normal** (`btn_black_normal.png`, 36x66): rounded left cap
  (82,266)-(98,332) + 4px stretchable center strip (433,140)-(437,206) +
  mirrored right cap;
- **Black pressed** (`btn_black_pressed.png`, 36x66): flat black/grey-outline
  cap (82,137)-(98,203) + strip (428,140)-(432,206) + mirrored cap;
- **Blue glossy normal** (`btn_blue_normal.png`, 48x80): cyan glowing cap
  (109,260)-(131,340) + strip (423,134)-(427,214) + mirrored cap;
- **Blue flat pressed** (`btn_blue_pressed.png`, 34x72): cap
  (50,135)-(65,207) + strip (438,138)-(442,210) + mirrored cap.

`scripts/extract_gui_assets.py` now extracts these four 9-patch skins at build
time. `ModMenu.smali` builds the serialized 9-patch chunk
(`makeNinePatchChunk`), loads the PNG as a `NinePatchDrawable`
(`makeNinePatchDrawable`, bitmap density pinned to the display density so the
game's native pixel scale is kept), and wires normal/pressed states through
`StateListDrawable`. `makeButton`, tabs, primary buttons and main option rows
now use these exact skins (main rows use the black glossy skin; toggles use the
black/blue glossy tracks; active tabs/primary actions use blue; secondary
actions use black). The v21 procedural gradients remain only as fallback if an
asset cannot be loaded.

### v22 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v22.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `07ffc122b756757c1fe65d3e611927fb4daf3afb6b148de39b7716ffabfa1c30`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v23 fixes (startup VerifyError in NinePatch button loader)

v22 crashed in `CSRPlayerActivity.onCreate` while verifying `ModMenu` because
`makeNinePatchDrawable` passed its `byte[]` chunk register as the
`NinePatchDrawable` constructor's `Rect` argument (`VerifyError: register v4
has type Reference: byte[] but expected Reference: android.graphics.Rect`).
v23 fixes the constructor register mapping. It also replaces the hand-built
9-patch chunk with the exact serialized chunks aapt2 emits for the four
extracted button PNGs (embedded as byte arrays in `ModMenu.getButtonChunk`),
matching the game's compiled-resource 9-patch data byte-for-byte.

### v23 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v23.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `b07f8db787bcf016b2be03b6bc87edbcf98e0ed5a0478a41b23c3ae2ec6f85f4`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v24 fixes (startup VerifyError in getButtonChunk)

v23 still crashed in `CSRPlayerActivity.onCreate` with:

    java.lang.VerifyError: ... getButtonChunk(int) failed to verify:
    register v1 has type Reference: ModMenu but expected Integer

`getButtonChunk(int)` had been declared as an instance method, so its
`packed-switch p0` was switching on `this` instead of the chunk index.
v24 makes the method `private static` and updates its four factory call
sites to `invoke-static` with the index register.

### v24 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v24.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `8fcca6fcdc9939e84bbc321c315dbb4161618abd21a39fc6a4285a2176155b0b`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v25 fixes (buttons rendered as plain stretched bitmaps — chunk byte order)

v24 started correctly but every 9-patch button rendered as a distorted
lens/capsule (see `modhorrible.jpg`): the whole bitmap was stretched uniformly
instead of preserving the fixed caps. Root cause: the embedded
`Res_png_9patch` chunks were copied straight from the aapt2 `.flat` `npTc`
chunk, which is in **PNG/file byte order** (big-endian padding, xDivs/yDivs
and colors, as produced by `Res_png_9patch::deviceToFile()`).
`NinePatchDrawable(Resources, Bitmap, byte[], Rect, String)` calls
`validateNinePatchChunk()` → `Res_png_9patch::deserialize()`, which only sets
`wasDeserialized` and recomputes the offsets; it does **not** call
`fileToDevice()` (that conversion is normally done by `BitmapFactory` when
loading a `.9.png` resource). As a result the runtime saw byte-swapped divs
(e.g. `16` as `0x10000000`), ignored all internal patch boundaries, and
stretched the entire 36x66 / 48x80 tile to the view bounds — producing the
capsule/lens shapes.

v25 swaps padding, xDivs, yDivs and colors to little-endian device order in
`ModMenu.getButtonChunk(int)` (offsets remain LE as serialized). Verified
decoded chunks: black normal/pressed xDivs `[16,20]`, yDivs `[8,58]` on a
36x66 tile; blue normal xDivs `[22,26]`, yDivs `[10,70]` on 48x80; blue
pressed xDivs `[15,19]`, yDivs `[9,63]` on 34x72; padding `(12,12,8,8)`.
A software 9-patch preview at the mod-menu and reference-button sizes now
matches the crisp small-radius black glossy / pressed black / cyan glowing /
flat blue buttons in `buttonsref*.jpg`.

### v25 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v25.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `42e1affc1956d34ee79a1bf934db0cfdd14b50709010796a73610e6965f84491`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v26 fixes (match config-menu button sizes; no more fat/skinny actions)

`modfinally.jpg` showed v25's 9-patch skins rendering correctly, but the
action buttons did not match the in-game config/Options buttons in
`buttonsref.jpg`:

- `INSTANT PROGRESS` / `SET LANGUAGE` were ~48dp tall (Android Button default
  minimum) — visibly much fatter than the config buttons;
- `RESOURCES` was squished to ~20dp because the main panel content overflowed
  the screen height and the footer row got compressed.

Measured from `buttonsref.jpg` (2340x1080, density ~2.8): config buttons are
440x86px (~31dp tall, glyph height ~29px), vertical pitch 108px (8dp gap).
v26 aligns the main panel to that size:

- Main toggle rows: fixed **31dp** height (was ~38dp from 6dp vertical padding +
  26dp icon/toggle); vertical padding 6dp -> 2dp, bottom row gap 3dp -> 8dp
  (matches the config menu's 22px pitch gap). Row text (14sp) and icons stay at
  their config-matching visual sizes.
- Action buttons (`makeButton`): text size 11.5sp -> 14sp (matches config
  label glyph height ~29px), vertical padding 6dp -> 2dp, minimum height
  34dp -> 31dp.
- `setActionButtonHeight` pins the `INSTANT PROGRESS`, `SET LANGUAGE` and
  `RESOURCES` buttons' layout params to **31dp** height, so all three are
  identical and `RESOURCES` can no longer shrink. With the new heights the
  panel content (~339dp / ~950px) fits comfortably in the 1080px screen.
- Resource-panel small buttons/tabs keep their previous compact sizes.

### v26 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v26.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `be3e4a00c8ae01b8e2ad1811e0afe623f250c6e047f65db0d27096241a4e1d21`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v27 fixes (pressed blue button looked slightly larger than normal)

`modbetter.jpg` showed the pressed state of the action buttons (e.g.
`INSTANT PROGRESS`) appearing a few pixels taller/wider than the glowing
normal state. The blue normal tile is 48x80 with the solid body occupying
(9,9)-(38,68) (30x60) surrounded by ~9px of glow; the raw pressed slice was
34x72 with its solid body (2,5)-(31,64) (30x60) almost edge-to-edge. Stretched
into the same view bounds, the pressed solid body became W-4 x H-12 while the
normal body was W-18 x H-19 (~14px wider, ~7px taller).

v27 pads the extracted `btn_blue_pressed` tile onto a transparent 48x80 canvas
at offset (7,4), so both states share the same 30x60 solid body at
(9,9)-(38,68). Its 9-patch chunk is updated to match the new canvas:
xDivs `[22,26]` (same as normal) and yDivs `[13,67]`. Pressed and normal blue
buttons now render at the same visual size.

### v27 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v27.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `3f1d6d41650119c20d11ed788f441196e5d7faf0a2fb98296841aa04b76bbd3c`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v28 fixes (sleek, compact Resource Manager layout)

`modres1.jpg` / `modres2.jpg` showed the Resource Manager using Android's
default ~48dp button height even after `setMinimumHeight(...)` (the 9-patch
background's minimum height won), clipping rows at the bottom and cutting off
half of the third list item. v28 keeps the same game skins/colors/icons but
restructures sizes and placement:

- **Tabs:** `CARS` / `UPGRADES` are now two equal-width segmented tabs
  (width 0 + weight 1, 6dp gap, explicit **31dp** height) filling the panel
  width, with slimmer 10dp/2dp padding and the same 20dp game icons. The dead
  space on the right of the tab row is gone.
- **Cars toolbar:** one compact 31dp row holds `GIVE ALL` and `REVOKE ALL`
  (fixed 92dp width, 3dp side margins), the cyan `CARS x/y owned n` status
  (weighted 1, centered, single-line) and `PREV` / `NEXT` (fixed 54dp width).
- **Upgrades toolbar:** removed the redundant `UPGRADES <car>` label (the
  selected car remains in the header status line); the four global actions
  (`MAX ALL`, `ZERO ALL`, `ALL CARS MAX`, `ALL CARS ZERO`) now sit in a single
  row of four equal **31dp** buttons.
- **Controls moved out of the list card:** `resourceControls` sits directly on
  the panel (no nested bordered card), leaving a single sleek gradient card
  (6dp padding) around the scrollable list.
- **Compact list rows:** both tabs use fixed **28dp** rows with 4dp gaps
  (32dp pitch): car rows use a 20dp icon, 11.5sp label and a fixed 50x20dp
  `ADD`/`OWNED` pill; upgrade rows use an 18dp icon, 11.5sp label, compact
  9sp level pill and fixed **58x26dp** `MAX` / **44x26dp** `0` buttons
  (6dp gaps).
- **No clipped rows:** `computeResourceListHeightPx()` sizes the scroll
  viewport to a whole number of rows (3-6, clamped; **4 rows / 124dp** at
  1080p) based on screen height while reserving 68dp panel top + 191dp chrome
  + 8dp bottom margin. The ScrollView also disables overscroll glow.
- **Footer:** `BACK` / `CLOSE` are now fixed **92x31dp** buttons.
- **Header:** CSR logo reduced to 60x23dp; title/status styles and carbon
  header bar unchanged. Total panel height is ~315dp at 1080p, ending ~9dp
  above the screen bottom instead of overflowing.
- All button heights are now explicit `LayoutParams` values (helpers
  `addWrapView` / `addWeightedView` pin 31dp; row buttons pin 26dp), so the
  9-patch intrinsic minimum can no longer inflate them. Game button skins,
  colors, text styles, actions, config persistence and native code are
  untouched.

### v28 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v28.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `fca529d922ffca974b8b5d73958090c2b3590ae6db66b75ff02674a480760c01`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v29 fixes (restore list viewport and compact the tabs)

`modsquished1.jpg` / `modsquished2.jpg` showed the v28 list card collapsed to
a thin empty strip and the tabs stretched across the full panel width.

- **List height bug:** `computeResourceListHeightPx()` ended with
  `if-ltz v1, :ok`, which means "if v1 < 0 jump"; the intended guard was
  `if-gez` ("if >= 0 jump"). Every positive height fell through to
  `const/4 v1, 0x0`, collapsing the ScrollView to 0px. Changed to
  `if-gez v1, :ok`; at 1080p the helper now returns 341px (124dp) for 4 full
  rows of cars/upgrades with no clipped row.
- **Tabs:** replaced the full-width weight-1 tabs with compact fixed-width
  **112dp x 31dp** tabs (6dp gap), keeping the blue active / black inactive
  skins and 20dp icons. They no longer span the panel width.
- Everything else from v28 is unchanged (controls row, 28dp list rows,
  adaptive whole-row viewport, 92x31dp footer buttons).

### v29 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v29.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `bc8cb423158eb5f113bb85765fd404d3aab7b394819ba9d254ffe78c7b11c13e`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v30 fixes (replace button-pill toggle switches with dedicated switch art)

`modswitches.jpg` showed the main-panel ON/OFF state as a flat white/grey
circle sitting on top of the black/blue button skins. v30 replaces the
LayerDrawable toggle background with dedicated 46x26dp switch artwork
(184x104px RGBA, generated in `scripts/extract_gui_assets.py` at build time
as `toggle_on.png` / `toggle_off.png`):

- **Track:** recessed capsule with vertical bevel gradient and double rim;
  OFF is gunmetal/dark steel, ON is a cyan-lit capsule with outer cyan rim
  glow and top highlight gloss.
- **Knob:** 19.2dp circular knob instead of a flat circle: OFF is a domed
  brushed-steel knob with specular highlight/inner rings; ON is a glossy
  white-to-cyan glass knob with cyan halo and dark teal outline.
- **State markers:** subtle `O` ring on the uncovered OFF side and a short
  `|` bar on the uncovered ON side, so the switch also reads clearly in
  grayscale.
- `ModMenu.makeToggleDrawable()` now loads `toggle_on` / `toggle_off` via
  `makeAssetDrawable()` into the checked-state `StateListDrawable`; the old
  layered implementation is retained only as `makeToggleDrawableLegacy()`
  fallback if an asset fails to load. Behaviour, layout size (46x26dp) and
  click handling are unchanged.

### v30 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v30.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `4020ba28fa67d22963fb35c746fcb69f189e17f74f4212f13dbee184a328f4d8`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v31 fixes (clean up switch knob and remove side symbols)

`modalmost.jpg` showed two defects in the v30 switch art: the knob's inner
rings/highlight read like a smaller reflected button inside the knob, and the
`O` / `|` state markers on the uncovered side looked imprinted.

- Removed both side markers (`O` ring and `|` bar) from `toggle_on.png` and
  `toggle_off.png`.
- Removed the inner knob rings and hard highlight ellipse; the knob is now
  shaded smoothly per-pixel as a dome with a broad top-left soft highlight
  and subtle bottom rim darkening, so no inner-circle/button shape remains.
- Polished the palette: OFF is a deeper cool gunmetal capsule with a
  vertically beveled steel rim and a cooler brushed-steel dome; ON is a
  richer azure/cyan capsule with a bright cyan rim, outer halo and a
  blue-glass dome knob.
- Track geometry and size (46x26dp) are unchanged.

### v31 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v31.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `6f609b7b2d7aaaca56856fe5a88c2eb0b06c3a8d51b767b5caafd540fb317d30`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v32 fix (Unlimited Super Nitrous no longer sticks after toggle off)

`nitrousfail.jpg` showed `Unlimited Super Nitrous` toggled OFF (`flags=0x10`)
while the High Stakes screen still displayed `YOU HAVE BOOST NITROUS!`, even
after restarting the game. Root cause: `hook_get_account` wrote `999` directly
into `Account+0x64` (SuperNitrous), which is part of the persisted `Account`
object saved by `UserManager`. Turning the flag off restored the code patches
(`HaveBoostNitrous` / `RaceCar.Initialise`) but never restored the overwritten
account count, so `HaveBoostNitrous`'s normal `BoostNitrousUsed < SuperNitrous`
check (`0 < 999`) kept reporting boost nitrous forever and the value survived
restarts.

- `hook_get_account` now routes through `nitro_touch_account()`, which tracks
  the `Account*` it modified and remembers its pre-mod `SuperNitrous` value
  before writing `999` (only while flag 3 is on).
- When flag 3 is turned off, `apply_flag_patches()` calls
  `nitro_sync_flag_state(0)` to restore that account's original `SuperNitrous`
  value immediately (mutex-protected against the Unity thread).
- A `999` value encountered while the flag is off (or as the starting value of
  an account that was contaminated by an older build) is treated as mod
  residue and scrubbed back to `0`, repairing existing saves as soon as
  `get_currentAccount` is next called.
- `BoostNitrousUsed` hook and the two dynamic code patches are unchanged.

### v32 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v32.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `1a3ee3c4e240ff161fa883f105422ad7ca24f75bb5912845e51233a18bc8ad2a`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

### v32 follow-up (persisted Super Nitrous original value)

The v32 restoration above kept the original `SuperNitrous` value only in process
memory. If the app exited while flag 3 was still on, the account retained its
saved `999` while the pre-mod value was lost. A follow-up persists that value
in a private sidecar at `<app files dir>/.csr_modmenu_nitro_original`:

- **Path and format:** the package name is read from `/proc/self/cmdline`
  (ignoring any `:process` suffix), and the path is resolved by checking
  `/data/data/<package>/files` then `/data/user/0/<package>/files`. Resolution
  retries on later calls until the app `files` directory exists, so early calls
  before the directory is created do not permanently disable persistence. The
  sidecar is a 16-byte little-endian record: `CSRN` magic, version `1`, the
  original `SuperNitrous` value, and an FNV-1a checksum. Writes go through a
  temporary file with `fsync` and atomic `rename`, mode `0600`.
- **Capture and restart:** when flag 3 is on and an account is first touched,
  its pre-mod value is captured and written to the sidecar before `999` is
  stored in the account. On a restart with the flag still on, the account
  already holds `999` and a valid sidecar supplies the real original value to
  restore later. If the current value is `999` with no valid sidecar, `999` is
  recorded as the original when possible so a legitimate `999` is preserved;
  if sidecar I/O fails, persistence falls back to in-memory tracking (using `0`
  as the original for the ambiguous `999` case).
- **Toggle off and account switches:** turning flag 3 off restores the tracked
  account's original value if it still holds `999`, marks it so a legitimate
  restored `999` is not scrubbed on the next access, and removes the sidecar.
  Switching to a different `Account*` while the flag is on restores the
  previously tracked account and captures/persists the new one, so originals do
  not leak across accounts.
- **Corruption/failure fallback and legacy residue scrub:** missing, truncated,
  wrong-version, wrong-magic, or checksum-mismatched sidecars are rejected. If
  a sidecar write fails, restoration still works from in-memory state for the
  current process lifetime. With flag 3 off, an untracked account whose
  `SuperNitrous` is `999` is restored from a valid sidecar when present (and the
  sidecar is cleared); without a valid sidecar, `999` is treated as residue
  from older builds and scrubbed to `0` (unless the account was marked as a
  legitimate restored `999`).

## v33 fixes (floating MOD button uses the black game button skin)

`modyellow.jpg` showed the draggable floating `MOD` button still using the
in-game yellow/orange bevel plate (`mod_button`, cleaned from
`GUIFast_BigButtons`) with dark text and a gold gradient fallback.

- `createFloatingButton()` now styles the button with `makeSteelBg()` — the
  same black game 9-patch button skin (`btn_black_normal` /
  `btn_black_pressed` via `makeBlackButtonBg()`) already used by the main
  panel, Resource Manager, and config-screen buttons — and sets the `MOD`
  label to the matching light game text color (`-854536`).
- Removed the now-unused `mod_button` asset extraction. The v33 build predated
  the later cleanup that also removed the unused `bar_frame` and `energy_bar`
  assets, so the current extracted asset set is 23 PNGs. The unused
  `makeGoldBg()` helper (and several other dead private helpers) remained in
  the v33 smali and was actually removed in the v34 Java port.
- Button size, padding, condensed typeface, letter spacing, elevation,
  drag/touch handling, and panel positioning are unchanged.

### v33 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v33.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `afed4908d90f6b327016448686594710430bff2d1de2a4b4b71ced4adbdd1562`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v34 (ModMenu UI ported from Smali to Java)

The mod menu UI is now maintained as Java source of truth at
`modmenu/src/com/bossalien/racer01/ModMenu.java`. The nested `LangListener`
class compiles to `ModMenu$LangListener`. The old hand-written
`modmenu/ModMenu.smali` and `modmenu/ModMenu$LangListener.smali` files are
removed from the repository.

### Build flow

- `build_modmenu.sh` / `scripts/build_dex.sh` compile the Java 8 source with
  `javac` against `android.jar` (platform 35; downloaded by
  `scripts/setup_tools.sh` to `tools/android.jar`, override with `ANDROID_JAR`).
- `d8 --min-api 21` converts the compiled classes into a dex; `baksmali` then
  converts the generated classes into smali intermediates.
- Those generated smali classes are staged alongside the base APK's patched
  smali tree and assembled into the final `classes.dex` by `smali`.
- `scripts/apply_smali_patch.py` now only patches the base APK smali (the
  `CSRPlayerActivity.onCreate` attach call, the `getLanguages(I)` language
  override, and the notification-service IPC timeouts); it no longer installs
  hand-written ModMenu smali files.
- `d8` is a new build requirement: Termux `pkg install d8`, or Android
  build-tools `d8` selected with the `D8` environment override.

### Removed dead helpers

The Java port removes the remaining unused private helpers from the old smali:
`makeGoldBg`, `makeRoundBg`, `makeSteelGradient`, `makeTopGradientBg`,
`makeTopRoundBgR`, and `callNativeSetNumber`. In particular, `makeGoldBg` was
still present in the v33 smali and was not actually removed until this v34
port.

### Preserved behavior / API

- Public/JNI surface and behavior are preserved: `attach`, all JNI `native*`
  methods (including `nativeInstantProgress` and the declared
  `nativeSetNumber`), config persistence and language override, the game-GUI
  skins/assets, layout, click tags and routing, and all native hooks/patches
  described below.

### v34 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `03e07581e8509673d8a3b77e893f366980372f58cbf5182c52847b6f2fcad6e1`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v35 (toggle switch artwork redesign)

The previous toggle switch art looked wonky: its oversized ring/halo and blurry
glow dominated the small 46x26dp control. The OFF track now reproduces the
pressed BACK button's vertical gradient sampled from the game HUD
(`menuback.jpg`, `#040404` at the top to `#2e2e2e` at the bottom) with a subtle
gunmetal bevel rim. ON is the matching dark-teal-to-cyan vertical gradient with
a bright cyan rim. Both use smaller, cleaner dome knobs (brushed steel for OFF,
ice-cyan for ON) with no blurry halo or oversized rim. Size, layout, and behavior
are unchanged: the 46x26dp PNG assets are generated at 184x104px and loaded the
same way, and the Java code is untouched.

### v35 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `07d3baba991683dee374bb18bbfa280dfd3112d71126e4ae960deea7095610ca`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v36 (toggle knobs use unpressed button textures)

`switchpills.jpg` showed the previous custom dome knobs still looked off next to
the game's own artwork. The knobs are now filled by clipping each unpressed
button's central vertical texture strip into the knob circle: `btn_black_normal`
for OFF (glossy silver top -> black bottom) and `btn_blue_normal` for ON (bright
cyan gloss -> blue), with a crisp circular outline and tight drop shadow. The
track artwork stays as v35 (pressed BACK gradient OFF / cyan counterpart ON).
Size, layout, and behavior are unchanged, and the Java code is untouched.

### v36 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `fc3e85c4a1432eac4921e926f80d226fa1e2950c3beb43be8fce56636f6ce85e`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v37 (ON toggle uses OFF dark track; blue knob only)

v36 still rendered the ON toggle with its own cyan-blue track gradient, which
stood out too brightly against the game's dark UI. Both toggle states now share
the same v35 OFF track background: the pressed-BACK dark vertical gradient
(#040404 at the top to #2e2e2e at the bottom) with the same gunmetal beveled
rim, top inner shadow, and thin dark inner line. State is indicated only by the
knob: the right-positioned ON knob is clipped from the unpressed
`btn_blue_normal` texture (with a blue outline), while the left-positioned OFF
knob remains clipped from `btn_black_normal` (with a dark outline). Size
(46x26dp, 184x104px), layout, behavior, and the Java code are unchanged.

### v37 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `767681f68f09e5b802a1230e040abb8459d97629012099594e396be47f2325d7`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v38 (Resource Manager layout cleanup)

Visual evidence for the previous layout: `upcropped.jpg`. The Resource Manager
window was reorganized in `ModMenu.java` without changing palette, game button
skins, fonts, icons, tags, config, native signatures, or click behavior:

- **Panel chrome**: outer padding reduced to 8dp; header fixed at 38dp tall
  (6x2dp padding, 50x20dp logo, 14.5sp single-line title, 9sp single-line
  status with marginTop 1dp); compact 26dp tabs row now a full-width segmented
  pair (weight 1.0 each, 4dp gap, 18dp icons with 6dp compound padding);
  controls margins 2/3/2/0; list card padding 5dp; compact 24dp bottom
  BACK/CLOSE (80x24dp, 10.5sp) with marginTop 3dp.
- **List viewport**: `computeResourceListHeightPx` now uses the 28dp row pitch
  (26dp row + 2dp margin) and compact fixed overhead of 151dp below the 66dp
  panel offset plus 4dp bottom reserve, clamped to 3–7 rows (5 rows at 360dp,
  6 at ~393dp, 7 on >=415dp), with the dp(124) fallback preserved.
- **Toolbars**: both tabs use 24dp-tall compact buttons (10.5sp, 6dp padding,
  zero min width/height) with 3dp marginBottom. CARS fixes GIVE ALL 64dp,
  REVOKE ALL 76dp, PREV/NEXT 38dp, 2dp margins, and a 9sp single-line
  ellipsized weighted page label. UPGRADES uses proportional weights 0.82 /
  0.88 / 1.15 / 1.22 with an extra 8dp gap after ZERO ALL to separate the
  selected-car group from the all-cars group.
- **Rows**: CARS/UPGRADES rows share the compact 26dp height, radius 7, 2dp
  bottom margin. CARS icons 17dp, names 11sp, 46x18dp status pills at 8.5sp.
  UPGRADES rows use a 1dp-stroke dark gradient, 8/5/1/1dp padding, 17dp icons,
  11sp single-line ellipsized names, 50x18dp level pills at 8.5sp, and compact
  21dp-tall MAX (46dp) / 0 (34dp) buttons at 10sp with 4dp spacing.

### v38 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `9133289839d6f9435a7855689e39262d47610cd792e022d04eb5fed4959d086a`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v39 (title-bar window dragging)

Both overlay windows are now independently draggable by their carbon-fibre
header bars (`header_bar`) without changing layout, visibility, resource
actions, tags, config, or native code:

- **Header references**: `ModMenu` stores the main panel's header `LinearLayout`
  in `panelHeader` and the Resource Manager's header in `resourceHeader`; both
  headers are marked clickable and use `ModMenu` as their `OnTouchListener`.
  The main panel's close `×` `TextView` keeps its own clickable state and
  `OnClickListener`, so tapping/dragging it still closes the panel instead of
  dragging.
- **Touch target resolution**: `handleTouch(View, MotionEvent)` maps
  `panelHeader` -> `panel`, `resourceHeader` -> `resourcePanel` (both flagged as
  header drags), and otherwise uses the touched view itself (the floating `MOD`
  button). A null target returns `false`.
- **Drag behavior**: `ACTION_DOWN` records the target's start position and raw
  touch coordinates (resetting `dragging` and reading touch slop);
  `ACTION_MOVE` applies the same slop/raw-delta logic, moves the **target**
  panel/button with `setX/setY`, and clamps to `0..(screenWidth - targetWidth)`
  and `0..(screenHeight - targetHeight)` using width/height fallbacks
  (`getWidth()/getHeight()`, measured size, layout params, then existing
  defaults). Header drags move only that panel and do not call
  `positionPanelsBelowButton()`; floating `MOD` button drags retain the exact
  previous behavior and reposition visible panels below the button.
- **Clicks**: `ACTION_UP` calls `performClick()` on a non-drag tap only for
  non-header targets (floating `MOD` button toggles the main panel); header taps
  trigger no click/action. `ACTION_CANCEL` resets `dragging`; the `onTouch`
  `try/catch Throwable` wrapper is preserved.

### v39 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `520136c55ea3e12bd513fba8ba273175a814e78e2e18e8d9f4a738d732d18adb`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v40 (smooth title-bar window dragging)

After v39, dragging the floating `MOD` button stayed buttery smooth while
dragging a window/panel by its title bar was noticeably slow with poor refresh
rate. The MOD MENU and Resource Manager panels are large, complex views with
many child views, drawables and icons; translating the full panel with
`setX/setY` on every `ACTION_MOVE` caused it to be re-rendered/composited each
frame. `ModMenu.handleTouch` now avoids that per-frame cost:

- **Cached clamp bounds**: `ACTION_DOWN` computes the drag clamp limits
  (`widthPixels - targetWidth`, `heightPixels - targetHeight`, each clamped to
  `>= 0`) once per gesture from the resolved target's `getDragWidth` /
  `getDragHeight` and the current `DisplayMetrics`, storing them in
  `dragMaxX` / `dragMaxY` with `dragClampValid = true` (or false when no
  activity/metrics are available). `ACTION_MOVE` reuses those cached bounds
  instead of recomputing target size and display metrics every frame, while
  clamping `newX` / `newY` identically to v39.
- **Hardware layer only during an active header drag**: when a header drag
  actually begins (the first `ACTION_MOVE` that exceeds touch slop and sets
  `dragging = true`), the dragged panel target is promoted with
  `setLayerType(View.LAYER_TYPE_HARDWARE, null)` so translation is composited
  smoothly. On `ACTION_UP` / `ACTION_CANCEL` after an active header drag, it is
  restored with `setLayerType(View.LAYER_TYPE_NONE, null)`, triggering a clean
  redraw back to normal rendering.
- **Unchanged paths**: the floating `MOD` button never receives layer changes,
  keeps tap `performClick()` behavior and still repositions panels below it;
  simple header taps that never exceed touch slop never allocate a layer;
  layout, positions, clamping, visuals, tags, native code and the `onTouch`
  `try/catch Throwable` wrapper are untouched.

### v40 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `c38b915c1d59d3ebaf0454c1b2a92bd7fadbc69872c900bbf9dd4414317fc476`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).

## v41 (Perfect Start added to Auto Perfect Shift)

The **Auto Perfect Shift** option is now labeled **Auto Perfect Shift + Start**
and also provides a perfect launch; it does **not** auto-rev the engine.

- **Countdown freeze before GO** — `MainRaceCountdown.Update` `0x770bf0` is
  hooked. Its state (`Flags +0x14`) `2` shows the `3`, `2`, `1` numbers using
  the per-number duration at `RaceCentreMessaging + 0x6c`; once the current
  count (`+0x1c`) reaches `0` (the transition after `1` was displayed), the
  timer is held just below that duration while the human car's rev needle is
  outside the perfect launch band. The countdown number renderer is hidden
  during the hold via `RaceCentreMessaging.CentreMessageTextEnabled`
  `0x89cb1c`, so `1` clears from the screen while frozen. The timer is released
  as soon as the needle enters the band, letting the normal code fire the
  traffic-light race-start event and show `GO!`.
- **Perfect band check** — reads the human `CarPhysics` from
  `CompetitorManager.LocalCompetitor` as the existing auto-shift hook does,
  then checks `GearChangeLogic +0x4c` (normalised RPM) against the perfect
  launch window at `GearChangeLogic +0x5c` / `+0x60` computed each frame by
  `CalculateForLaunch`. The car must still be in neutral (`GearBox +0x28 == 0`);
  if the car/band cannot be resolved the check fails open to avoid deadlocking
  the countdown.
- **Auto launch at GO** — `Engine.OrderedUpdate` `0x5d4344` is hooked. When the
  race has started (`CarPhysics +0xdc ableToStart`, set by the GO `RaceStarted`
  event), the human car is in neutral and the needle is inside the perfect
  launch band, it performs the same neutral-to-first-gear sequence as a player
  upshift (`GearBox.GearShiftUp 0x7f4118`, `Engine.set_BustingTheEngine
  0x5d3c9c`, `GearChangeLogic.GearUp 0x7f6a68` with `fromNeutral=1`) while
  setting the launch rating to `3` (`PerfectLaunch`), before calling the
  original engine update so `HasLaunched` triggers on the same physics frame.
- Existing race auto-upshift behavior at `CalculateChangeGearRating 0x7f6308`
  is unchanged.

### v41 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v41.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `69ea07d6bbd78b70771d4b3af8e3a6a1fb9d55230cb60abbe715310b8eff7e25`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).
- Built with `./scripts/build_lib.sh` and `./build_modmenu.sh`;
  `scripts/verify_apk.py` passed and `apksigner verify` passed v1/v2/v3 with the
  `CN=DailyBattlePatch` (`dailybattle`) signer.

## v42 (Instant Progress keeps the selected map pin)

After Instant Progress on a non-Regulation/non-boss event, the map pin
selection jumped back to the Regulation pin. `ProgressionMapPinsDatabase.Populate`
(`0x640fb8`) calls `CareerModeMapEventSelect.RemoveHighlight` (`0x69283c`, which
clears `HighlightedPin +0xf8` and sets `highlightNextPopulatedEvent +0x100 = 1`)
and `CreateEventPin` (`0x69035c`) then highlights the first populated pin — the
Regulation pin. `CareerModeMapScreen.AutoSelectGroupOrEvent` (`0x731ff0`)
therefore selected the next Regulation event after the career pins were rebuilt.

v42 adds `instant_restore_pin_selection()`:

- Before the map refresh, captures the completed event's event-type parent
  (`RaceEventData +0xa0`) and group (`RaceEventData +0x98`).
- After `SingleplayerPanelSetup` repopulates the career pins, walks the current
  `EventPins`/`GroupPins`/`CustomPins`/`HubEventPins` lists
  (`CareerModeMapEventSelect +0x28/+0x30/+0x40/+0x48`), resolves each item's
  `EventPin` component (`GetComponent 0xae3c80`, class cell `0x1889628`), and
  matches the replacement pin by event pointer, event-type parent + group, or
  group-pin `GroupData (+0x70)`.
- Restores `CareerModeMapEventSelect.HighlightedPin (+0xf8)` to the matching
  pin and re-runs `AutoSelectGroupOrEvent` (`0x731ff0`) so the same pin's next
  event is selected. Logs `restore pin ... -> pin=...` and
  `pin restored, selected event=... id=...`.

### v42 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v42.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `f8f188d1f3081c07523488ee46279698e212f32239659a99781bc256e64ed971`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).
- Built with `./scripts/build_lib.sh` and `./build_modmenu.sh`;
  `scripts/verify_apk.py` passed and `apksigner verify` passed v1/v2/v3.

## v43 (Perfect Start in headstart/relay countdowns)

Headstart/relay events (`RaceEventData.AutoHeadstart` / `Relay` with a negative
`RaceEventData.GetTimeDifference`) use two countdowns:

- `MainRaceCountdown` runs hidden, displays `HOLDING`, and fires the real
  `RaceStarted` event so the AI can launch with its headstart.
- `HeadstartRaceCountdown` displays the delayed visible `3 → 2 → 1 → GO!`; the
  human is gated by `LocalCompetitor.CanStartEvent` (`0x7617a0`) until the
  headstart delay has elapsed (the natural visible GO time).

v43 changes:

- `MainRaceCountdown.Update` (`0x770bf0`) no longer holds in headstart/relay
  events (`showCountdownGraphics +0x31 == false` or negative headstart
  time difference); its hidden countdown and `HOLDING` timing run normally.
- Hooked `HeadstartRaceCountdown.Update` (`0x5d8df4`). Its state `2`/count `0`
  transition after `1` is held below `RaceCentreMessaging+0x6c` until the
  original `CanStartEvent` gate is open and the human needle is in the perfect
  launch band (`GearChangeLogic+0x4c` in `+0x5c..+0x60`), hiding the number via
  `CentreMessageTextEnabled` (`0x89cb1c`), then releasing GO.
- Hooked `CarPhysics.HandleInputs` (`0x748780`): in headstart/relay events with
  flag 4 on, clears the game's automatic neutral `GearChangeUp` input
  (`CarPhysics+0x2c`) while the car is in gear 0, so the game cannot auto-launch
  at the natural GO while the mod holds the band. Throttle remains untouched so
  the player can rev into the band.
- `Engine.OrderedUpdate` (`0x5d4344`) consumes a pending-perfect-launch flag set
  when GO is allowed with the needle in band, and launches with `PerfectLaunch`
  (`rating=3`) even if the needle leaves the narrow band before the next physics
  step. The hook also checks `LocalCompetitor.CanStartEvent`.
- On the auto-launch path, if `CarPhysics+0x114` is set, clears it and calls
  `SpeedMileStoneTimer.Begin` (`0x6ff6a8`) on `CarPhysics+0xf0` (normally done by
  `HandleInputs`). Without this the quarter/half-mile time stays `-1` and the
  headstart result screen reports a bogus `-1.000s WINNER` with 0 finish speed.
- Hooked `RaceCentreMessaging.ShowFinishText` (`0x89cf70`): temporarily zeroes
  `HeadstartRaceCountdown.timeDifference` around the internal `ShowText` call.
  `ShowText` sets the shared banner hold timer to `0.5 - timeDifference`; in
  headstart events a negative value made the hold ~3.8s, leaving `YOU WIN` /
  `YOU LOSE` stuck until results-screen cleanup. The normal `0.5s` hold fades
  the banner out cleanly.

### v43 artifacts

- `dist/CSR-Racing-v5.1.5-ModMenu.apk` (also copied to
  `work/CSR-Racing-v5.1.5-ModMenu-v43.apk` and
  `/sdcard/Download/CSR-Racing-v5.1.5-ModMenu.apk`)
- SHA-256: `ac29c0fbb7dd6c1fc9ab929557b7bd25ec5b55235fe26b128f561f8dfc81be3f`
- Signed with the same `work/dailybattle.keystore` key (`CN=DailyBattlePatch`).
- Built with `./scripts/build_lib.sh` and `./build_modmenu.sh`;
  `scripts/verify_apk.py` passed and `apksigner verify` passed v1/v2/v3.

## Current native hooks / patches

| Feature | Mechanism |
|---|---|
| Infinite Fuel (flag 0) | Hooks `PlayerProfile.SpendFuel` `0x616114` (return 1), `PlayerProfile.GetFuel` `0x616224` (return `FuelManager.CurrentMaxFuel 0x8286fc`). |
| Unlimited Super Nitrous (flag 3) | Hooks `UserManager.get_currentAccount` `0x6abf78` (temporarily overrides only `Account+0x64=999` while flag 3 is on and restores the captured original on toggle off, persisting the original across restarts in the app-private `.csr_modmenu_nitro_original` sidecar; scrubs legacy `999` residue when off), `PlayerProfile.get_BoostNitrousUsed` `0x611230` (return 0). Dynamic patches: `BoostNitrous.HaveBoostNitrous` `0x67341c` -> `mov w0,#1; ret`; `RaceCar.Initialise` gate `0x647f68` -> `nop`. |
| Auto Perfect Shift + Start (flag 4) | Hook `GearChangeLogic.CalculateChangeGearRating` `0x7f6308`; on Perfect(8)/Now(3) inside perfect window for human car -> `GearBox.GearShiftUp 0x7f4118`, `Engine.set_BustingTheEngine 0x5d3c9c`, `GearChangeLogic.GearUp 0x7f6a68`. Hook `MainRaceCountdown.Update` `0x770bf0` freezes normal countdowns after `1` clears until human `GearChangeLogic+0x4c` is inside the perfect launch band `+0x5c..+0x60` (hiding the number with `RaceCentreMessaging.CentreMessageTextEnabled 0x89cb1c`), then lets GO fire. For headstart/relay events, hook `HeadstartRaceCountdown.Update` `0x5d8df4` holds the visible GO the same way after the original `CanStartEvent` gate opens; `CarPhysics.HandleInputs` `0x748780` clears the automatic neutral `GearChangeUp` input while the band is held, and `Engine.OrderedUpdate` `0x5d4344` auto-launches from neutral with `PerfectLaunch` (`rating=3`) once `CarPhysics+0xdc ableToStart` and `LocalCompetitor.CanStartEvent` allow it, starting `SpeedMileStoneTimer.Begin` `0x6ff6a8` so result times are recorded. Hook `RaceCentreMessaging.ShowFinishText` `0x89cf70` temporarily zeroes headstart `timeDifference` around `ShowText` so the `YOU WIN/LOSE` banner fades normally. |
| Instant Progress (action button, no flag) | JNI `nativeInstantProgress` dispatches `OP_INSTANT_PROGRESS` on the Unity main thread. Hooks `EventPane.OnEventSelected` `0x8c2994`, `CareerModeMapScreen.OnActivate` `0x72e47c`, `OnDeactivate` `0x72f63c`, `OnEventSelected` `0x7339a8` track the active map/selected event. Action binds `RaceEventInfo.CurrentEvent` (`PopulateFromRaceEvent` `0x8a5cec`), publishes synthetic winner `RaceResultsData` to `RaceResultsTracker`, calls `PlayerProfile.RaceCompleted` `0x6168ec`, `GameStateFacade.SetPinToRaced` `0x7ec488` for World Tour pins, `DailyBattleRewardManager.GetReward`/`ApplyToProfile` + `LogDailyBattleReward` for daily battle, `PlayerProfile.RaceReward` `0x6166f4`, `BoostNitrous.DoRaceReward` `0x674278` for high stakes, and runs `CrewProgressionSetup.PostRaceSetupCrewProgressionScreen` `0x8efd08` / `PostRaceSetupForNarrativeScene` `0x8eff80`, deferred narrative, and progression popups. |
| Fix Daily Battle (flag 6) | Dynamic patch of `PlayerProfile.GetTimeUntilNextDailyBattle` `0x613e54`: `b 0x613f80` → `b 0x613f18` (clamp negative/clock-cheat return path). Restored when unchecked. |
| Resource Manager actions (no flag) | Hooks `ScreenManager.LateUpdate` `0x70f0ec` as a once-per-frame main-thread boundary; JNI calls from Android UI thread enqueue mutex/condvar (`CLOCK_MONOTONIC`) commands drained after `LateUpdate` returns, wait up to 3s (re-entrant if already Unity thread). Action results (-1..-4) and dispatcher failures (-10..-15) use disjoint codes. Car enumeration uses `CarDatabase.GetAllCars 0x684524`, `GetCarNiceName 0x68d9fc`; grant uses `PlayerProfile.GiveCar 0x618ba0` after direct owned-list scan (no duplicate); revoke edits `CarsOwned`/`NewCars` lists directly (string compare), uses `ClearLastAcquiredCar 0x618b30`, `set_CurrentlySelectedCarDBKey 0x611f58`, `UpdateCurrentPhysicsSetup 0x61837c`, `CarInfoUI.SetCurrentCarIDKey 0x72f634`; upgrades read the `Dictionary<int,CarUpgradeStatus>` keys/values arrays directly (`dict+0x20` keys int array, `dict+0x28` values pointer array, array data at `+0x20`) rather than generic `get_Item`, so Max/Zero never throws on missing keys; reset/max `levelOwned +0x10`, `levelFitted +0x11`, `evoOwned +0x12` on every status value; all-cars PP recalculation uses `GetUpgradeSetupForCar 0x618124` + `CarStatsCalculator.CalculateStatsForHumanCarWithUpgradeSetup 0x836124` without mutating the persisted selected-car key; save via `PlayerProfileManager.RequestImmediateSaveActiveProfile 0x855d28`. |

JNI methods exported by `libmodmenu.so` (match
`modmenu/src/com/bossalien/racer01/ModMenu.java`):
`nativeInit`, `nativeSetFlag`, `nativeGetFlag`, `nativeSetNumber`,
`nativeGetCarCount`, `nativeGetCarName`, `nativeIsCarOwned`, `nativeGiveCar`, `nativeRevokeCar`, `nativeGiveAllCars`, `nativeRevokeAllCars`,
`nativeGetUpgradeCount`, `nativeGetUpgradeName`, `nativeGetUpgradeLevel`, `nativeSetUpgradeLevel`, `nativeGiveAllUpgrades`, `nativeRevokeAllUpgrades`, `nativeGiveAllCarsUpgrades`, `nativeRevokeAllCarsUpgrades`, `nativeGetSelectedCarName`, `nativeInstantProgress`.

## Build / repack (repository pipeline)

```bash
pip install -r requirements.txt                  # UnityPy + Pillow for GUI asset extraction
pkg install d8                                   # Termux; or use Android build-tools d8 (D8=...)
./scripts/setup_tools.sh                         # download smali/baksmali jars + tools/android.jar
./build_modmenu.sh /path/to/csr-racing-v5.1.5-freeiap.apk
# -> dist/CSR-Racing-v5.1.5-ModMenu.apk (signed + verified)
```

The pipeline accepts the base APK as an argument, decodes its `classes.dex`, and
compiles the Java source `modmenu/src/com/bossalien/racer01/ModMenu.java`
(Java 8, nested `LangListener` -> `ModMenu$LangListener`) with `javac` against
`android.jar` (platform 35; `ANDROID_JAR` override), `d8 --min-api 21` (using
`D8` override if set), and `baksmali` to produce smali intermediates. It stages
those generated classes into the decoded smali tree, applies the base-APK-only
patches in `scripts/apply_smali_patch.py` (activity attach call, language
override, notification timeouts), assembles the new dex, builds
`libmodmenu.so` from `modkit/`, extracts the required game GUI textures into
`assets/modmenu/*.png`, repacks all unrelated APK entries verbatim, signs, and
verifies the result. Set `KEYSTORE` / `KS_ALIAS` / `KS_PASS` / `KEY_PASS` to sign
with a custom key, or let it create `build/debug.keystore` automatically.

## Verification done

### v33 and earlier artifacts

- `apksigner verify --verbose --print-certs` -> v1/v2/v3 true.
- `zipfile.testzip()` clean; 2520 entries; `resources.arsc` method 0 and byte-identical; manifest/libil2cpp/libmain/libunity byte-identical; `classes.dex` and `libmodmenu.so` match built artifacts.
- `DexCheck` confirms 3160 classes, `ModMenu` with all 21 native methods (including `nativeInstantProgress`) and attach hook; v8 APK verified with v1/v2/v3 signatures, identical `resources.arsc`/`libil2cpp.so`, and same prior signing certificate.
- Native library builds cleanly with clang and `dlopen`s successfully on arm64 Termux; all expected JNI symbols exported; original patch words verified against `libil2cpp.so`.
- Static analysis only for runtime behavior; smoke-test on cloned install recommended, check `logcat -s CSRModMenu` (expect hook logs, `native=OK` in panel). Subagent reports: `work/analysis/rm_cars.md`, `rm_upgrades.md`, `sn_allraces.md`, `rm_dispatch.md`, `rm_ui.md`.

### v34 Java-port verification

- A Java-to-Smali parity audit against the pre-port Smali (commit `514d30d`)
  found no discrepancies: API/JNI descriptors, all 123 live string constants,
  numeric colors/dimensions, 9-patch chunk bytes, control flow, and dead-helper
  removal all matched.
- Clean `./build_modmenu.sh` run using `tools/android.jar` and `d8` succeeded:
  `ModMenu.java` compiled to `ModMenu.class` + `ModMenu$LangListener.class`,
  converted through `d8`/`baksmali`, and assembled with the patched base smali.
- `apksigner verify --verbose --print-certs` passed v1/v2/v3 and confirmed the
  `CN=DailyBattlePatch` (`dailybattle`) signer.
- `scripts/verify_apk.py` passed: only `classes.dex` changed; `libmodmenu.so`
  (AArch64 ELF, 57,632 bytes) and 23 GUI PNGs were added; `resources.arsc`
  stayed `ZIP_STORED`, 4-byte aligned, and byte-identical; `libil2cpp.so` stayed
  identical. `classes.dex` is 2,669,824 bytes with ModMenu,
  ModMenu$LangListener, and all 21 native methods present.
