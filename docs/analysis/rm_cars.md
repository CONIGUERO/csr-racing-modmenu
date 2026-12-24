# CSR Racing 5.1.5 — Resource Manager: Car Inventory Reversing

Scope: granting/revoking individual cars and all cars, clean removal from `CarsOwned` so a revoked car is buyable again in Showroom. **No cash/gold changes.**
All addresses are ELF virtual addresses = file offsets for `.text` (LOAD segment 0 has `p_offset == p_vaddr`).
Target: `work/lib/arm64-v8a/libil2cpp.so` (unmodified). Static analysis only (kuna + objdump + metadata).

ABI convention in this build: IL2CPP methods use normal AArch64 arg registers and frequently carry a trailing hidden `MethodInfo*` argument (usually last register, callers pass `0`). Functions below list the meaningful args; pass `0` in the trailing slot where seen in call sites.

---

## 1. CarDatabase enumeration + display names

### Pointers / fields

| Object | Offset | Field |
|---|---:|---|
| `CarDatabase` (type 2934) | static 0 | `Instance` (first static field) |
| `CarDatabase` | `+0x18` | `<isReady>k__BackingField` (bool) |
| `CarDatabase` | `+0x20` | `DefaultCarInfo` (`CarInfo*`) |
| `CarDatabase` | `+0x28` | `CarsInDatabase` (`List<CarInfo>`) |
| `CarInfo` (type 2947) | `+0x18` | `Key` (`Il2CppString*`, car DB key) |
| `CarInfo` | `+0x40` | `ManufacturerName` (`Il2CppString*`) |
| `CarInfo` | `+0x68` | `ModelPrefabString` (`Il2CppString*`) |
| `CarInfo` | `+0x70` | `BaseCarTier` (int32, 0-based 0..4) |
| `CarInfo` | `+0x74` | `BasePerformanceIndex` (int32) |
| `CarInfo` | `+0x7c` | `IsAvailableInShowroomAndUpgrade` (bool) |

### Getting `CarDatabase.Instance` in native code

There is no `CarDatabase.get_Instance` method. Code everywhere loads it through a GOT pointer + class static fields:

```c
// GOT slot 0x1854f18 has RELATIVE addend 0x1930598 (bss cell holding Il2CppClass*)
uintptr_t cell  = *(uintptr_t *)(base + 0x1854f18);   // == base + 0x1930598
void     *klass = *(void **)cell;                     // CarDatabase Il2CppClass*
void     *sf    = *(void **)((char *)klass + 0xa0);   // Il2CppClass::static_fields
void     *carDb = *(void **)sf;                       // Instance at static field offset 0
```
(Confirmed by `PlayerProfile.ForcePlayerIntoValidOwnedCar` 0x6226a8-0x6226b8 and `CarDatabase.SetupCarDatabase`.)

### Methods

| Address | Method | ABI / behavior |
|---:|---|---|
| `0x684524` | `CarDatabase.GetAllCars(CarDatabase*)` | `x0=CarDatabase*` -> `List<CarInfo>*` (new copy of `CarsInDatabase` via `List<T>` copy ctor `0x10ac57c`). Recommended enumeration API. |
| `0x68d774` | `CarDatabase.GetAllCars(CarDatabase*, ...)` | Overload/filter (`List<T>` helper `0x10adf74`); not needed for full enumeration. |
| `0x68d410` | `CarDatabase.GetCar(CarDatabase*, Il2CppString* key)` | Returns `CarInfo*`; if key null/empty/not found returns `DefaultCarInfo` (`this+0x20`). |
| `0x68dc0c` | `CarDatabase.GetDefaultCar(CarDatabase*)` | `return *(void**)(this+0x20)` (tiny getter). |
| `0x68d9fc` | `CarDatabase.GetCarNiceName(CarDatabase*, Il2CppString* key)` | `x0=db, x1=key` -> `Il2CppString*` **translated medium display name** (`GetCar(MediumName)` then `LocalisationManager.Translate 0x753780`). |
| `0x68daa0` | `CarDatabase.GetCarShortName(CarDatabase*, Il2CppString* key)` | Same, short display name. |
| `0x73f850` / `0x73f8d8` / `0x73f960` | `CarInfo.get_LongName` / `get_MediumName` / `get_ShortName` | `x0=CarInfo*` -> `Il2CppString*` **localisation-key string** (`String.Concat(prefix, CarInfo.Key, suffix)`, not yet translated). |
| `0x753780` | `LocalisationManager.Translate` | Translates a localisation key to display text. `GetCarNiceName`/`GetCarShortName` already wrap this. |

`GetCarNiceName`/`GetCarShortName` return the translated display string directly; use them on the Unity main thread and fall back to `CarInfo.Key` if null/empty. `CarInfo.ManufacturerName (+0x40)` and `BaseCarTier (+0x70)` are raw fields for grouping/filtering.

### CarMetadata vs runtime `CarsInDatabase`

- `work/CarMetadata.High.466.raw` contains all 163 CarInfo entries; `work/car_fettle_data.json` has exactly those 163 keys (all found in raw; includes 32 `*Boss` entries and `RedMercedesAMGGT`).
- `CarDatabase.CarInfoBundleReady 0x68cd24` calls `AssetBundle.LoadAllAssets` (`0xeb23f8`) for the CarInfo type, then `CarDatabase.SetupCarDatabase 0x68ce08` builds `CarsInDatabase` (`+0x28`) from that array and **filters it**:
  - initial projection/cast lambda `<SetupCarDatabase>m__0` `0x68e5c8`;
  - `List<CarInfo>.RemoveAll` with a cached predicate (`0x68ec...` delegate slots);
  - `Except`/`Where` chain using lambdas `0x68e648` (`m__1`), `0x68e6b8` (`m__2`, checks `CarInfo+0x118 PredefinedUpgradeSets == null`), `0x68e6e8` (`m__3`, `String.IsNullOrEmpty(CarInfo.ModelPrefabString)`), `0x68e760` (`m__4`), and `<SetupCarDatabase>c__AnonStorey1.<>m__0` `0x68ed74` (checks `ModelPrefabString` against `AssetDatabaseData.GetAssetsOfTypeDict 0x79ff7c` dictionary via `Dictionary.ContainsKey`-like `0xf570d4`).
  - At end it sets `isReady=1`, `DefaultCarInfo = GetCar(DefaultCarAssetName)`, and fires `CarDatabaseUpdatedEvent`.
- Therefore runtime `CarsInDatabase` is the authoritative list and may be **equal to or smaller than 163** (invalid/null/prefab-missing/prefab-not-in-asset-DB cars are excluded). Do not hardcode the 163 JSON keys; at runtime obtain the list with `GetAllCars 0x684524`. 163 keys is a safe superset of all possible keys.

### List/array/string layouts used throughout

IL2CPP `List<T>` (verified from `List<T>.Add 0x10ad4d8`, `Clear 0x10adc24`, `Find 0x10adde0`, `RemoveAll 0x10aeb2c`):

| Offset | Field |
|---:|---|
| `+0x10` | `_items` (`Il2CppArray*` of `T`) |
| `+0x18` | `_size` (int32) |
| `+0x1c` | `_version` (int32) |

IL2CPP array (`_items`): length at `+0x18` (int32), elements start at `+0x20`, stride 8 bytes for pointers.
IL2CPP string (`Il2CppString*`): length (UTF-16 code units) int32 at `+0x10`, chars at `+0x14` (UTF-16LE, no terminator).

Enumerate copy:
```c
void *list = GetAllCars(carDb);                    // x0 = List<CarInfo>*
void *items = *(void **)((char *)list + 0x10);
int   n     = *(int *)((char *)list + 0x18);
for (int i = 0; i < n; i++) {
    void *info = *(void **)((char *)items + 0x20 + i*8); // CarInfo*
    void *key  = *(void **)((char *)info + 0x18);        // Il2CppString*
    // optional display: GetCarNiceName(carDb, key)
}
```

---

## 2. `PlayerProfile.GiveCar` 0x618ba0 — exact behavior

ABI: `void GiveCar(PlayerProfile* this /*x0*/, Il2CppString* carID /*x1*/, int colourIndex /*w2*/, bool alreadyOwned /*w3*/, void* methodInfo=0 /*x4*/)`
Pass `w3=0` to create/add the car, `w3=1` to only run the pre-add selection logic and return early. `w2` is written to `CarGarageInstance.AppliedColourIndex (+0x48)`; use `0` normally.

Original first 16 bytes:
`f8 5f bc a9 f6 57 01 a9 f4 4f 02 a9 fd 7b 03 a9`

Pseudo-code (from 0x618ba0..0x618e1c):
```c
PlayerProfileData *pd = *(PlayerProfileData **)((char *)this + 0x18);
if (!*(uint8_t *)((char *)pd + 0x224)) {              // HasBoughtFirstCar
    List_Clear(pd + 0x2a8);                            // CarsOwned.Clear()
    *(void **)((char *)pd + 0x2a0) =
        *(void **)(base + 0x1956b28);                  // CurrentlySelectedCarDBKey = CarDataDefaults.DefaultCarAssetName
                                                       // (cell loaded via GOT 0x1875398)
    *(uint8_t *)((char *)pd + 0x224) = 1;             // HasBoughtFirstCar = true
}
if (String_op_Equality(pd->CurrentlySelectedCarDBKey, String_Empty)) {
    pd->CurrentlySelectedCarDBKey = carID;             // auto-select only if nothing selected ("")
}
if (alreadyOwned & 1) return;                          // w3=1 -> no car created, no setup/NewCars/LastAcquired changes

CarGarageInstance *car = il2cpp_object_new(CarGarageInstance);
CarGarageInstance_ctor(car);                           // 0x73b9cc
CarGarageInstance_SetupNewGarageInstance(car, carID);  // 0x73ba3c (x0=car, x1=key, x2=0)
*(int *)((char *)car + 0x48) = colourIndex;            // AppliedColourIndex
List_Add(pd->CarsOwned /*+0x2a8*/, car);
this->mCurrentCarUpgradeSetup /*+0x38*/ =
    GetUpgradeSetupForCar(GetCurrentCar(this));        // 0x618124(0x60cf78(this))
List_Add(pd->NewCars /*+0x2b8*/, carID);               // no duplicate check
this->LastAcquiredCar /*PlayerProfile+0x40*/ = carID;
```

### Answers

- **Does it avoid duplicates?** No. There is no `GetOwnedCar`/duplicate check in `GiveCar`. Calling it with `w3=0` for an already-owned car adds a second `CarGarageInstance` with the same `CarDBKey` (and adds another `NewCars` entry). Callers must pre-check ownership (scan `CarsOwned` directly) or pass `w3=1` (e.g. `PurchasableItems.CarBehaviour.AwardCar 0x642e28` passes `w3 = IsCarOwned(profile,key)` so it skips duplicate grant while still allowing selection/delegate logic).
- **When `w3=0` side effects:** full list above. `w3=1` still executes the `!HasBoughtFirstCar` branch (which can **clear `CarsOwned`** if `+0x224==0`) and the selected-key==empty check, then returns before adding/refreshing.
- **`!HasBoughtFirstCar (+0x224)` branch:** dangerous on a new/abnormal profile — it clears `CarsOwned`, sets selected key to `CarDataDefaults.DefaultCarAssetName`, and sets `HasBoughtFirstCar=1`. On a normal profile `+0x224` is already 1. Never clear `+0x224` when revoking, or the next `GiveCar` will wipe the garage.
- **Selection changes:** only if `CurrentlySelectedCarDBKey (+0x2a0)` equals `String.Empty`. Note this checks against `String.Empty`, not against `DefaultCarAssetName`; on a normal profile with a selected non-empty car key, `GiveCar` does **not** change selection. If the profile's selected key is empty, `GiveCar` selects the newly granted car.
- **Other side effects:** rebuilds `PlayerProfile.mCurrentCarUpgradeSetup (+0x38)` (new `CarUpgradeSetup` allocation), appends car key to `PlayerProfileData.NewCars (+0x2b8)` (controls NEW badges, e.g. `IsCarNew 0x617d74`, `HasNewCars 0x617dec`, `HasNewCarsOtherThanCurrentlySelected 0x617e60`), sets `PlayerProfile.LastAcquiredCar (+0x40)` (used by `WorkshopCarDealCondition` / cleared in `SceneManagerFrontend.GoToRace`). It does **not** update `PlayerPhysicsSetup (+0x28)`, does not call save, does not modify money/gold, does not set `EliteCar`/`SportsUpgrade`.

### Alternatives to avoid unwanted side effects

No better complete public function exists; manually constructing the car is possible but requires allocating the managed object:
- `CarGarageInstance..ctor 0x73b9cc` (`x0=CarGarageInstance*`)
- `CarGarageInstance.SetupNewGarageInstance 0x73ba3c` (`x0=CarGarageInstance*, x1=Il2CppString* key, x2=0`) — initializes `UpgradeStatus` dictionary (+0x18) with 0-level entries for all valid upgrades, `OwnedLiveries/NewLiveries/UnlockedLiveries` lists (+0x20/+0x28/+0x30), base stats from CarInfo (`+0xa0` tier, `+0xa4` PP, `+0xa8=0`, `+0x60` livery, `+0x98` number plate object, `+0xB0=0`; fresh allocation zeroes `+0xB1`), then set `+0x48` colour and `List_Add(CarsOwned, car)`.

Since allocating via `il2cpp_codegen_object_new 0x11ca368` needs the `CarGarageInstance` class pointer, the pragmatic safe wrapper is: **snapshot `selectedKey`, ensure not already owned (direct scan), call `GiveCar(profile, key, 0, 0)`, then clean up only if you don't want normal “new car” behavior**:
- capture `oldSelected = pd->CurrentlySelectedCarDBKey`; if it was `String.Empty` (or changed), restore with `set_CurrentlySelectedCarDBKey 0x611f58(profile, oldSelected, 0)` + `UpdateCurrentPhysicsSetup 0x61837c(profile, 0)`.
- remove `key` from `NewCars (+0x2b8)` (direct list removal below, or `PlayerProfile.CarSeen 0x617f08(profile, key, 0)`, which calls `List<string>.Remove` and removes one occurrence).
- if `LastAcquiredCar (+0x40)` equals `key`, call `ClearLastAcquiredCar 0x618b30(profile)` (sets it to `String.Empty` via `System.String.Empty`) or restore previous string pointer.
- setup is already refreshed by `GiveCar`; if you restore selection, call `UpdateCurrentPhysicsSetup` to refresh `+0x38` and `+0x28`.

For a simple mod menu “Grant car / Grant all”, using `GiveCar` normally is acceptable; for “grant without NEW badges / without LastAcquired change”, do the cleanup above. Do not suppress `GiveCar`'s `HasBoughtFirstCar` branch unless you intentionally handle a brand-new profile.

---

## 3. Revoking a car (clean removal, no money)

### Existing removal function

`PurchasableItems.CarBehaviour.Revoke` **0x642ed4** (`void Revoke(CarBehaviour* this, Il2CppString* commaSeparatedKeys)`):
- `CarBehaviour` type 3088 has only field `+0x10 Profile` (`PlayerProfile*`).
- Splits `a1` by `','` (`System.String.Split 0xcd7268`), converts to a collection (`0x999c64`, `Enumerable.ToList`-like), then:
  `profile.GetCarsOwned 0x611ffc` -> `List<CarGarageInstance>.RemoveAll(predicate)` via `0x10aeb2c`, where predicate `<Revoke>c__AnonStorey0.<>m__0 0x643078` does `carsToRemove.Contains(car->CarDBKey)` (`0x10adc70` is `List<T>.Contains`).
- Effects: removes all `CarGarageInstance` entries in `CarsOwned` whose `CarDBKey (+0x10)` matches any supplied key. **No cash/gold code, no payout, no profile save, no cleanup of `NewCars`/`LastAcquiredCar`/`CurrentlySelectedCarDBKey`/cached setup.**
- It does not require real methods on `this` other than reading `this+0x10`, but it performs managed allocations and splits strings. Implementing the equivalent removal directly is simpler and avoids fake-object risks.

There is **no `SellCar` / `DeleteCar` / cash-out function anywhere in `method_map.txt`**. `AwardCarPrize.TakePrizeAwayFromProfile 0x7ac77c` only removes a prize entry from an award list, not owned cars. `LumpManager.RemoveCarsNotInDatabase/RemoveSeasonCars/RemoveBossCars` (`0x76b4a8/0x76b280/0x76b394`) operate on multiplayer lumps, not inventory. Therefore there is no money-changing path to avoid; removing from `CarsOwned` is clean and balance-neutral.

### Direct removal algorithm (recommended)

All on Unity main thread.

1. **Sanitize `CarsOwned` (`PlayerProfileData +0x2a8`, `List<CarGarageInstance>`)**:
   Compare each car's `CarDBKey` (`CarGarageInstance +0x10`, `Il2CppString*`) with target key by ordinal UTF-16 content (length at `+0x10`, chars at `+0x14`) or pointer equality fast-path. Remove **all** matches (because existing hooks/duplicates may have created more than one):
```c
List *l = *(List **)((char *)pd + 0x2a8);
void *items = *(void **)((char *)l + 0x10);
int  *size  = (int *)((char *)l + 0x18);
int  *ver   = (int *)((char *)l + 0x1c);
for (int i = 0; i < *size; ) {
    void *car = *(void **)((char *)items + 0x20 + i*8);
    void *k   = *(void **)((char *)car + 0x10);
    if (string_equal(k, key)) {
        for (int j = i; j + 1 < *size; j++)
            *(void **)((char *)items + 0x20 + j*8) =
                *(void **)((char *)items + 0x20 + (j+1)*8);
        (*size)--;
        *(void **)((char *)items + 0x20 + (*size)*8) = NULL; // clear stale ref
        (*ver)++;
        // do not increment i (next item shifted in)
    } else i++;
}
```
No array resize is required; leaving capacity unchanged is valid for `List<T>` and clearing the freed slot preserves GC behavior. `_version` bump matches `List.RemoveAt/RemoveAll`.

2. **Clean `NewCars` (`PlayerProfileData +0x2b8`, `List<string>`)** — same layout, element is `Il2CppString*`; remove all elements whose string equals key, bump `_version`, clear last slot. (Alternatively `PlayerProfile.CarSeen 0x617f08` calls `List<string>.Remove`, but only removes one occurrence.)

3. **Clean `LastAcquiredCar` (`PlayerProfile +0x40`, `Il2CppString*`)**:
   If it equals key, call `ClearLastAcquiredCar 0x618b30(profile)` (sets it to `System.String.Empty`) or restore/clear pointer. (This field is only read by `WorkshopCarDealCondition.EvaluateHardcodedConditions 0x90cda0` and cleared by `SceneManagerFrontend.GoToRace 0x70928c`.)

4. **Fix `CurrentlySelectedCarDBKey` (`PlayerProfileData +0x2a0`) if it equals revoked key (or if the key is no longer in `CarsOwned`)**:
   - **If at least one owned car remains:** choose replacement. Recommended: pick highest PP (or first) remaining car's `CarDBKey (+0x10)`; existing helper `GetIntoFastestCar 0x622758(profile)` picks the fastest owned car via `CarsOwned` ordering and calls `set_CurrentlySelectedCarDBKey` + `CarInfoUI.SetCurrentCarIDKey`. Simpler deterministic: iterate `CarsOwned`, choose max `CarGarageInstance.CurrentPPIndex (+0xa4)` (or first), then call:
     - `PlayerProfile.set_CurrentlySelectedCarDBKey 0x611f58(profile, newKey, 0)` — sets `+0x2a0`, calls `GetCurrentCar` + `GetUpgradeSetupForCar`, stores `mCurrentCarUpgradeSetup (+0x38)`;
     - `PlayerProfile.UpdateCurrentPhysicsSetup 0x61837c(profile, 0)` — re-runs `GetCurrentCar`/`GetUpgradeSetupForCar` and updates `PlayerPhysicsSetup (+0x28)` via `CarStatsCalculator.CalculateStatsForHumanCarWithUpgradeSetup 0x836124` + `SetOutStats 0x836a38`;
     - optionally `CarInfoUI.SetCurrentCarIDKey` (`CarInfoUI.get_Instance 0x72f5e4`, then `0x72f634(ui, newKey, 0)`) like `GetIntoFastestCar` does.
     - `PlayerProfile.SelectCar 0x618e90(profile, newKey, 0)` wraps the first two: if `newKey != old`, it calls `set_CurrentlySelectedCarDBKey 0x611f58` and tail-calls `UpdateCurrentPhysicsSetup 0x61837c`. Use it when key differs; if same key, explicitly call `UpdateCurrentPhysicsSetup`.
   - **If no owned cars remain:** do **not** leave the revoked key selected. Set `+0x2a0` to `CarDataDefaults.DefaultCarAssetName` (static cell at `base + 0x1956b28`; or read from `CarDatabase.Instance->DefaultCarInfo (+0x20)->Key (+0x18)`), which is the same value `PlayerProfileData.Reset 0x853628` writes and `GiveInitialCar 0x617774` uses. Call `set_CurrentlySelectedCarDBKey(profile, defaultKey, 0)` then `UpdateCurrentPhysicsSetup(profile, 0)`. (`String.Empty` also works because `CarDatabase.GetCar`/`GetCurrentCar` fall back to `DefaultCarInfo`, but a valid default key is safer for UI/key lookups.)
   - Do **not** clear `HasBoughtFirstCar (+0x224)` (leave =1).
   - `GetCurrentCar 0x60cf78` behavior if selected key is revoked/stale: it searches `CarsOwned` via `List.Find`; if not found it **allocates a new temporary `CarGarageInstance` via `0x73b9cc` + `SetupNewGarageInstance(car, selectedKey)` and returns it without adding to `CarsOwned`**. It is non-null and built from `CarDatabase.GetCar(selectedKey)` (or `DefaultCarInfo` if key not found), so the garage/Tuning/race code will happily keep displaying/using the revoked car as a temporary instance! Hence selection must be replaced.
   - `PlayerOwnsCurrentCar 0x617920` searches `CarsOwned` for `CurrentlySelectedCarDBKey` and returns false after revoke — race/event entry checks may reject or behave inconsistently if selection is stale. `ForcePlayerIntoValidOwnedCar 0x6225f4` (called from `HomeScreen.OnActivate 0x5dcd4c`) repairs invalid selection by calling `GetIntoFastestCar`, but only if `HasBoughtFirstCar`; if garage is empty it does nothing, and other screens do not call it. Do not rely on it.

5. **Refresh cached setup / physics**:
   - `mCurrentCarUpgradeSetup` is `PlayerProfile +0x38` (cached `CarUpgradeSetup*`; `GetCurrentCarUpgradeSetup 0x618470` is just `ldr x0,[x0,#0x38]; ret`).
   - `UpdateCurrentCarSetup 0x611fa4(profile)` only rebuilds `+0x38 = GetUpgradeSetupForCar(GetCurrentCar(profile))`.
   - `UpdateCurrentPhysicsSetup 0x61837c(profile)` rebuilds both `+0x38` and `+0x28` (`PlayerPhysicsSetup`) via `CarStatsCalculator`; call this after selection change or revocation of the current car. It also handles the no-cars case (builds from temp default car).
   - If a non-selected car was revoked, selection/setup can stay as-is.

6. **Save profile**: call `PlayerProfileManager.RequestImmediateSaveActiveProfile 0x855d28` after the batch; see §4.

### EliteCar / SportsUpgrade flags

`CarGarageInstance`: `+0xb0 EliteCar` (bool), `+0xb1 SportsUpgrade` (bool). Both live **on the `CarGarageInstance` object inside `CarsOwned`**; there is no separate global ownership/elite table.
- `GiveCar`/`SetupNewGarageInstance` leaves `EliteCar=0`, `SportsUpgrade=0` (fresh managed allocation zeroed; setup writes `+0xb0=0`).
- `PlayerProfile.AwardCar 0x61e568` (and `CarBehaviour.AwardCar 0x642e28`) sets `EliteCar (+0xb0)=1`; Sports packs set `SportsUpgrade (+0xb1)=1` (e.g. `SportsPackScreen.OnConfirmBuySports 0x7026d8`).
- Removing the whole `CarGarageInstance` from `CarsOwned` discards upgrades, liveries, number plate, elite/sports flags, stats — nothing else needs clearing. Do not try to “revoke” by only clearing `+0xb0` (car remains owned). If duplicates exist, remove all matching instances.

---

## 4. Consumers, caching, UI refresh, persistence

### Persistence / dirty flags

- No per-field dirty flag on `PlayerProfileData`. `PlayerProfileManager` (type 3396) has:
  - `+0x30 _requestImmediateActiveSave` (byte)
  - `+0x31 _requestConvenientActiveSave` (byte)
- `PlayerProfileManager.get_Instance` **0x854be4** -> `PlayerProfileManager*` (no args; loads singleton static).
- `PlayerProfileManager.get_ActiveProfile 0x854c88` is just `ldr x0,[x0,#0x18]; ret`; also `PlayerProfileData` is at `PlayerProfile+0x18`.
- `PlayerProfileManager.RequestImmediateSaveActiveProfile 0x855d28(manager)` sets `manager+0x30=1`. `PlayerProfileManager.Update 0x854ff4` consumes `+0x30`, calls `PlayerProfile.Save 0x60fa0c` (serializes + writes via `PlayerProfileFile.WriteFile 0x854610`) and `PlayerProfileWeb.QueueSync 0x855398`.
- `RequestConvenientSaveActiveProfile 0x855f98(manager)` sets `+0x31=1`; `PerformConvenientSave 0x855bf8` (called from `OnScreenChanged 0x855bf4`) saves similarly.
- Normal gameplay does not necessarily request immediate save on every change, so after grant/revoke call `manager = get_Instance(); RequestImmediateSaveActiveProfile(manager);` on the main thread. Modify all fields first, then request save once.

### Post-revoke refresh needed

No ownership-changed event is emitted (`CarDatabaseUpdatedEvent` is only for DB asset load). Cache/UI sites:
- **Profile caches**: `+0x38 mCurrentCarUpgradeSetup`, `+0x28 PlayerPhysicsSetup` — refresh with `UpdateCurrentPhysicsSetup 0x61837c` when current car changes/removed.
- **`GetCurrentCar 0x60cf78`**: fallback temp instance for missing key (see above); never leave a revoked selected key.
- **`CarInfoUI`**: `get_Instance 0x72f5e4`, `_currentCarID (+0xd8)` / `SetCurrentCarIDKey 0x72f634`; `CarInfoUI.ResetCarData 0x741260` reads `CarsOwned` and `GetCurrentCar`. `GetIntoFastestCar 0x622758` already calls `CarInfoUI.SetCurrentCarIDKey`; if you set selection yourself and want the HUD car-info widget updated immediately, call `SetCurrentCarIDKey` too.
- **Garage/frontend**: `SceneManagerGarage.LoadCurrentCar 0x709cfc` calls `GetCurrentCar`; if the garage scene is currently loaded it may keep showing the old car until scene reload/selection changes. `SceneManagerFrontend.GoToRace` clears `LastAcquiredCar` and prepares current car. `HomeScreen.OnActivate 0x5dcd4c` calls `ForcePlayerIntoValidOwnedCar 0x6225f4` (repair invalid selection).
- **CarSelectScreen**: `PopulateItemLists 0x75079c` calls `CarDatabase.GetAllCars 0x684524` and builds item list on activation; `OnItemClick 0x750d60` checks `IsCarOwned` and calls `SelectCar`. Reopen/refresh screen after revoke/grant to rebuild list.
- **ShowroomScreen**: `AddCars 0x6e4bf8` builds buyable list from CarDatabase; `UpdateUI 0x6e2f00` (call `IsCarOwned 0x617d58` at 0x6e2fbc), `LateUpdate 0x6e4748` (call at 0x6e4934), `RequestBackup 0x6e5994` (call at 0x6e5b40), and `onConfirmBuy 0x6e961c` check ownership and call `CanBuyCar 0x6185a0` / `OrderCar 0x61879c` / `GiveCar 0x618ba0`. Because `IsCarOwned`/`GetOwnedCar` query `CarsOwned` directly (via `List.Find`), removal makes the car buyable again; Showroom's update loop re-evaluates ownership. **Critical:** if the old mod's `GetOwnedCar` auto-grant hook is active, showroom/any `IsCarOwned` call will immediately re-add the revoked car (see Risks).
- **Other direct consumers of `CarsOwned` / ownership**: `GetOwnedCar 0x617c4c`, `GetCarFromID 0x617b28`, `IsCarOwned 0x617d58`, `IsProCarOwned 0x617d2c`, `GetHighestCarTierOwned 0x61aca8`, `GetMaxPPOfCarOwnedInThisTier 0x61ae10`, `GetTotalGaragePP 0x61ef3c`, `HasNewCars/IsCarNew/CarSeen` (`0x617dec/0x617d74/0x617f08`), `AwardCar 0x61e568`, `GetIntoFastestCar 0x622758`, `ForcePlayerIntoValidOwnedCar 0x6225f4`, `ChooseRandomCars.filterOwnedCars 0x8441c4`, `RaceEventData.GetCompatibleCars 0x8a04a0`, `GetDailyBattleEvent 0x8a9d80`, `PlayerListScreen.GetEligibleMultiplayerCars 0x60c30c`, `StatsPlayerInfoComponent.get_CarsOwned`, `CarOwnedCountCondition`, `CarOwnedInTierCondition`, `MetricsCalculate.CumulativeCarsOwned`, achievements. Most read live on screen open/update; none hold native caches that break removal except current-car setup/physics and UI item lists.

### Thread safety

All `List<T>` mutations and all calls into IL2CPP/game objects must run on the **Unity main thread** (same thread as Unity/IL2CPP managed code and GC). The Android JNI mod-menu click handler runs on the Android UI thread, which is a different thread. Queue grant/revoke commands as pending actions (flag/struct protected by atomic) and drain them from a main-thread hook (e.g. an existing hooked function that runs on Unity's main loop, or a lightweight dedicated main-thread hook). Do not mutate lists while game code is iterating them; because `GetAllCars` returns a fresh copy, iterating the copy is safe, and do batch modifications outside UI callbacks then refresh/save. Avoid calling `GetOwnedCar`/`IsCarOwned` for membership checks inside your native helper if the old mod hook is active — scan `CarsOwned` directly.

---

## 5. Hookable sites / original bytes

First 16 bytes at entry (little-endian hex from `work/lib/arm64-v8a/libil2cpp.so`). Use 4-byte `B` at entry into a nearby code cave; only overwrite >4 bytes when the function is large enough (note `0x618b20`/`0x618b28`/`0x617d58`/`0x618470` neighbours are close).

| Address | Function | ABI (meaningful args -> return) | First 16 bytes |
|---:|---|---|---|
| `0x684524` | `CarDatabase.GetAllCars` | `x0=CarDatabase*` -> `List<CarInfo>*` | `f4 4f be a9 fd 7b 01 a9 fd 43 00 91 d4 96 00 d0` |
| `0x68d774` | `CarDatabase.GetAllCars` (overload) | `x0=db, w1=...` -> list | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x68d9fc` | `CarDatabase.GetCarNiceName` | `x0=db, x1=key string` -> `Il2CppString*` | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x68daa0` | `CarDatabase.GetCarShortName` | `x0=db, x1=key string` -> `Il2CppString*` | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x60cf78` | `PlayerProfile.GetCurrentCar` | `x0=profile` -> `CarGarageInstance*` (may be temp) | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x617774` | `PlayerProfile.GiveInitialCar` | `x0=profile` -> bool; if CarsOwned empty sets selected=default key, creates default car, adds | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x617c4c` | `PlayerProfile.GetOwnedCar` | `x0=profile, x1=key string` -> `CarGarageInstance*` or null | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x617b28` | `PlayerProfile.GetCarFromID` | `x0=profile, x1=key string` -> `CarGarageInstance*` or null | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x617d58` | `PlayerProfile.IsCarOwned` | `x0=profile, x1=key string` -> bool | `fd 7b bf a9 fd 03 00 91 bb ff ff 97 1f 00 00 f1` |
| `0x618ba0` | `PlayerProfile.GiveCar` | `x0=profile, x1=key, w2=colour, w3=alreadyOwned, x4=0` -> void | `f8 5f bc a9 f6 57 01 a9 f4 4f 02 a9 fd 7b 03 a9` |
| `0x611f58` | `PlayerProfile.set_CurrentlySelectedCarDBKey` | `x0=profile, x1=key string, x2=0` -> void (writes `+0x2a0`, rebuilds `+0x38`) | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x611fa4` | `PlayerProfile.UpdateCurrentCarSetup` | `x0=profile` -> void (rebuilds `+0x38`) | `f4 4f be a9 fd 7b 01 a9 fd 43 00 91 f3 03 00 aa` |
| `0x61837c` | `PlayerProfile.UpdateCurrentPhysicsSetup` | `x0=profile` -> void (rebuilds `+0x38` and `+0x28`) | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x618e90` | `PlayerProfile.SelectCar` | `x0=profile, x1=key string` -> void; if key != current calls set selected + UpdateCurrentPhysicsSetup | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x618b30` | `PlayerProfile.ClearLastAcquiredCar` | `x0=profile` -> void (sets `+0x40 = String.Empty`) | `f4 4f be a9 fd 7b 01 a9 fd 43 00 91 34 9a 00 d0` |
| `0x618b20` | `get_LastAcquiredCar` | `x0=profile` -> string (`ldr x0,[x0,#0x40]; ret`; next fn at +8) | `00 20 40 f9 c0 03 5f d6 01 20 00 f9 c0 03 5f d6` |
| `0x618b28` | `set_LastAcquiredCar` | `x0=profile, x1=string` -> void (next fn at +8) | `01 20 00 f9 c0 03 5f d6 f4 4f be a9 fd 7b 01 a9` |
| `0x617f08` | `PlayerProfile.CarSeen` | `x0=profile, x1=key string` -> void (`NewCars.Remove(key)`) | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x6225f4` | `PlayerProfile.ForcePlayerIntoValidOwnedCar` | `x0=profile` -> void (if current invalid -> GetIntoFastestCar) | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x622758` | `PlayerProfile.GetIntoFastestCar` | `x0=profile` -> void (select fastest owned + CarInfoUI update) | `f8 5f bc a9 f6 57 01 a9 f4 4f 02 a9 fd 7b 03 a9` |
| `0x61e568` | `PlayerProfile.AwardCar` | `x0=profile, x1=key, a2=bool elite, a3=numberPlate?`; may GiveCar/select/elite livery | `fa 67 bb a9 f8 5f 01 a9 f6 57 02 a9 f4 4f 03 a9` |
| `0x642ed4` | `PurchasableItems.CarBehaviour.Revoke` | `x0=CarBehaviour* (+0x10=profile), x1=comma-separated keys` -> void | `f6 57 bd a9 f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` |
| `0x73b9cc` | `CarGarageInstance..ctor` | `x0=new CarGarageInstance*` -> void | `f4 4f be a9 fd 7b 01 a9 fd 43 00 91 14 91 00 f0` |
| `0x73ba3c` | `CarGarageInstance.SetupNewGarageInstance` | `x0=CarGarageInstance*, x1=key string, x2=0` -> void | `fc 6f ba a9 fa 67 01 a9 f8 5f 02 a9 f6 57 03 a9` |
| `0x618124` | `PlayerProfile.GetUpgradeSetupForCar` | `x0/x1=CarGarageInstance*` -> `CarUpgradeSetup*` (x1 carries car in calls) | `fa 67 bb a9 f8 5f 01 a9 f6 57 02 a9 f4 4f 03 a9` |
| `0x618470` | `PlayerProfile.GetCurrentCarUpgradeSetup` | `x0=profile` -> `CarUpgradeSetup*` (`ldr x0,[x0,#0x38]; ret`; next fn +8) | `00 1c 40 f9 c0 03 5f d6 f6 57 bd a9 f4 4f 01 a9` |

Other useful call-only (non-hook) addresses:
- `0x854be4` `PlayerProfileManager.get_Instance` -> manager*, `0x854c88` `get_ActiveProfile` (`ldr x0,[x0,#0x18]; ret`), `0x855d28` `RequestImmediateSaveActiveProfile(manager)`, `0x855f98` `RequestConvenientSaveActiveProfile(manager)`, `0x60fa0c` `PlayerProfile.Save(profile)`.
- `0x72f5e4` `CarInfoUI.get_Instance`, `0x72f634` `CarInfoUI.SetCurrentCarIDKey(ui,key,0)`.
- `0x611ffc` `PlayerProfile.get_CarsOwned(profile)` -> List*, `0x611fd0` `set_CarsOwned(profile,list)`.
- `0x618470` getter returns cached setup; `0x618100` `FillInUpgradeSetup` also rebuilds setup (observed calling `GetUpgradeSetupForCar`; use `0x611fa4`/`0x61837c` instead).
- `0x60cac4` `get_CurrentlySelectedCarDBKey(profile)` -> string (reads `ProfileData+0x2a0`).
- `0x68cd24` `CarInfoBundleReady`, `0x68ce08` `SetupCarDatabase`, `0x68cc6c` `_Reset`, `0x68d318` `WhenReady`.
- `0x10ad4d8` `List<T>.Add`, `0x10adc24` `List<T>.Clear`, `0x10adde0` `List<T>.Find`, `0x10aeb2c` `List<T>.RemoveAll`, `0x10aeaa4` `List<T>.Remove`, `0x10adc70` `List<T>.Contains`, `0xcdac3c` `String.IsNullOrEmpty`, `0xcd1a08` `String.op_Equality`, `0xcd1d10` `String.Concat`, `0xcd7268` `String.Split`.

---

## 6. Recommended native C implementation plan

All operations execute on **Unity main thread**; the Android JNI button just enqueues `{op, key}` and the main-thread drain executes it.

### Shared helpers

```c
static void *get_manager(void) { return ((void*(*)(void))fn(0x854be4))(); }
static void *get_profile(void) {
    void *mgr = get_manager();
    return mgr ? *(void **)((char *)mgr + 0x18) : NULL; // 0x854c88 / direct
}
static void request_save(void) {
    void *mgr = get_manager();
    if (mgr) ((void(*)(void*))fn(0x855d28))(mgr); // sets manager+0x30=1
}
static int str_eq(void *a, void *b) {
    if (a == b) return 1;
    if (!a || !b) return 0;
    int la = *(int *)((char *)a + 0x10), lb = *(int *)((char *)b + 0x10);
    if (la != lb) return 0;
    return memcmp((char *)a + 0x14, (char *)b + 0x14, (size_t)la * 2) == 0;
}
static int owns_key(void *pd, void *key) {
    void *list = *(void **)((char *)pd + 0x2a8);
    if (!list) return 0;
    void *items = *(void **)((char *)list + 0x10);
    int n = *(int *)((char *)list + 0x18);
    for (int i = 0; i < n; i++) {
        void *car = *(void **)((char *)items + 0x20 + i*8);
        if (car && str_eq(*(void **)((char *)car + 0x10), key)) return 1;
    }
    return 0;
}
```

### Grant one car (on main thread)

```c
void *profile = get_profile();
if (!profile) return;
void *pd = *(void **)((char *)profile + 0x18);
void *oldSel = *(void **)((char *)pd + 0x2a0);    // snapshot selection
if (!owns_key(pd, key)) {
    ((void(*)(void*,void*,int,int,void*))fn(0x618ba0))(profile, key, 0, 0, 0);
    // Optional cleanup to avoid NEW badge / LastAcquired / auto-select:
    remove_all_from_list_string(pd + 0x2b8, key);  // NewCars
    if (str_eq(*(void **)((char *)profile + 0x40), key))
        ((void(*)(void*))fn(0x618b30))(profile);   // ClearLastAcquiredCar
    if (str_eq(oldSel, String_Empty_or_was_empty) && !str_eq(*(void**)(pd+0x2a0), oldSel)) {
        ((void(*)(void*,void*,void*))fn(0x611f58))(profile, oldSel ? oldSel : default_key(), 0);
        ((void(*)(void*))fn(0x61837c))(profile);
    }
    request_save();
}
```
For normal mod menu use you can omit the optional cleanup and just call `GiveCar(profile,key,0,0,0)` then `request_save()`; only do cleanup if you want no “NEW” badge / no LastAcquired. Never call `GiveCar` with `w3=0` if `owns_key()` is true.

### Grant all cars (main thread)

```c
void *carDb = get_car_db();                         // §1 chain
void *list = ((void*(*)(void*))fn(0x684524))(carDb); // copy of CarsInDatabase
snapshot selected key; snapshot LastAcquired;
for each CarInfo* info in list:
    void *key = *(void **)((char *)info + 0x18);
    if (!owns_key(pd, key))
        GiveCar(profile, key, 0, 0, 0);
// cleanup NewCars (each key) & restore LastAcquired/selection if desired
remove_all_newcar_keys(list);  // iterate list keys, strip from NewCars list
if changed selection -> set_CurrentlySelectedCarDBKey + UpdateCurrentPhysicsSetup
request_save();
```
Notes: `GiveCar` per car rebuilds `+0x38` each time (163 small allocations) and adds all keys to `NewCars`/sets LastAcquired to last; strip `NewCars` after the loop for a clean “all owned” state. `GetAllCars` returns a managed copy; do not modify `CarsInDatabase`. Use `CarDatabase.GetAllCars` at runtime, not the 163 JSON keys.

### Revoke one car (main thread)

```c
void *profile = get_profile();
if (!profile) return;
void *pd = *(void **)((char *)profile + 0x18);

remove_graphical_instance_from_list(pd + 0x2a8, key, /*CarGarageInstance key offset*/ 0x10); // all matches
remove_strings_from_list(pd + 0x2b8, key);            // NewCars, all matches

if (str_eq(*(void **)((char *)profile + 0x40), key))
    ((void(*)(void*))fn(0x618b30))(profile);          // ClearLastAcquiredCar

if (str_eq(*(void **)((char *)pd + 0x2a0), key) || !owns_key(pd, *(void**)((char*)pd+0x2a0))) {
    void *newKey = NULL;
    // pick replacement: first or max CurrentPPIndex (+0xa4) owned car's CarDBKey (+0x10)
    void *list = *(void **)((char *)pd + 0x2a8);
    int n = list ? *(int *)((char *)list + 0x18) : 0;
    if (n > 0) {
        // choose best/first remaining
        newKey = ...
    } else {
        newKey = get_default_car_key(); // CarDatabase.Instance->DefaultCarInfo(+0x20)->Key(+0x18)
    }
    ((void(*)(void*,void*,void*))fn(0x611f58))(profile, newKey, 0); // set selected + rebuild +0x38
    ((void(*)(void*))fn(0x61837c))(profile);                       // rebuild +0x38 and +0x28 physics
    // optional: CarInfoUI.SetCurrentCarIDKey(CarInfoUI.get_Instance(), newKey, 0)
}
request_save();
```

### Revoke all cars (main thread)

```c
void *profile = get_profile(); void *pd = profile ? *(void **)((char *)profile + 0x18) : NULL;
if (!pd) return;
List_Clear(*(List**)((char*)pd + 0x2a8));      // or set _size=0, version++ on CarsOwned
List_Clear(*(List**)((char*)pd + 0x2b8));      // NewCars
((void(*)(void*))fn(0x618b30))(profile);       // ClearLastAcquiredCar
void *defKey = get_default_car_key();
((void(*)(void*,void*,void*))fn(0x611f58))(profile, defKey, 0);
((void(*)(void*))fn(0x61837c))(profile);       // refresh setup + physics for default temp car
request_save();
```
`List.Clear 0x10adc24` (or manually `_size=0; _version++;` plus optionally null used slots) is safe; do not delete the list object itself (setter `set_CarsOwned 0x611fd0` would replace it, but clearing in place preserves references and UI list pointers). Leave `HasBoughtFirstCar (+0x224)=1`. After clearance, Showroom ownership checks see no owned cars, so every database car is back on sale; `CarSelectScreen`/garage screens should be closed/reopened to rebuild item lists and unload the old displayed car.

### Refresh order summary

- Grant: `GiveCar` (updates selected only if empty, rebuilds `+0x38`, adds NewCars/LastAcquired) -> optional cleanup -> `request_save()`.
- Revoke: remove from `CarsOwned` & `NewCars` -> clear LastAcquired if needed -> if current revoked/missing choose new key (or default when empty) -> `set_CurrentlySelectedCarDBKey` -> `UpdateCurrentPhysicsSetup 0x61837c` -> optional `CarInfoUI.SetCurrentCarIDKey` -> `request_save()` -> reopen/refresh active UI screen.
- Do not touch `Account.Cash/Gold`, `CashSpent/GoldSpent`, or any price functions.

---

## 7. Risks / gotchas

1. **Old mod `GetOwnedCar` auto-grant hook (FLAG_UNLOCK_CARS) conflicts with revoke**: `0x617c4c` is currently hooked to call `GiveCar` whenever `GetOwnedCar` returns null. That means:
   - Revoking a car while that flag is on: the next `IsCarOwned`/`GetOwnedCar` (Showroom UI, race checks, your own membership test) immediately re-adds the car, so Showroom will still show it owned, and your own revoke may loop/re-grant.
   - Resource Manager revoke must disable that hook / add a “do not auto-grant” mode / replace auto-grant with explicit batch grant; never call `0x617c4c` or `0x617d58` for membership checks in revoke path (scan `CarsOwned` directly). Also while Resource Manager grants individual cars, decide whether old Unlock Cars flag should stay off.
2. **`CarsOwned` duplicates**: because `GiveCar` has no duplicate check and old hook uses w3=0, a car may appear multiple times. Remove **all** matching instances from `CarsOwned`/`NewCars` (loop shifting) and pick replacement after all removals. If duplicates exist, `GetOwnedCar` returns first matching instance; removing only one leaves car still owned.
3. **Selected car revocation**: leaving a stale selected key makes `GetCurrentCar` construct a temporary `CarGarageInstance` for the revoked key and return it; garage/Tuning/race UI may keep using/showing the revoked car; `PlayerOwnsCurrentCar` returns false; some screens may crash/misbehave if key not in `CarsOwned`. Always replace selection with remaining owned car; if none, set default starter key (`CarDataDefaults.DefaultCarAssetName`, also in `CarDatabase.Instance->DefaultCarInfo->Key`) and call `UpdateCurrentPhysicsSetup`.
4. **`HasBoughtFirstCar`**: never reset to false on revoke; `GiveCar`'s `!HasBoughtFirstCar` branch clears `CarsOwned` and resets selection to default. Leave it true.
5. **`mCurrentCarUpgradeSetup`/`PlayerPhysicsSetup` cache**: revoking/replacing selected car without `UpdateCurrentPhysicsSetup 0x61837c` leaves stale `CarUpgradeSetup`/physics for race/Tuning/CarStatsCalculator. Existing FLAG_FREE_UPGRADES hook modifies `GetCurrentCar` / `GetCurrentCarUpgradeSetup`; calling `UpdateCurrentPhysicsSetup` after selection is still needed and may invoke those hooks, which is harmless (new setup gets maxed for new current car).
6. **Threading**: all managed list edits and IL2CPP calls on Unity main thread; mod menu JNI callback is Android UI thread. Mutating while game iterates can corrupt lists or throw `InvalidOperationException` (version changed); defer to main-thread drain hook. No native locking around IL2CPP lists.
7. **Memory / GC**: `CarsOwned` `_items` array capacity remains; clear removed slots to NULL (or leave, GC still handles, but clear prevents stale refs). Don't free managed objects (`CarGarageInstance`, strings, lists) in native code; let IL2CPP GC handle. Do not call `System.String` allocation from native; reuse existing `Il2CppString*` pointers (keys from CarInfo/old selected) and `ClearLastAcquiredCar` for empty string.
8. **UI lists are snapshots**: `CarSelectScreen.PopulateItemLists` / `ShowroomScreen.AddCars` build item lists on activation; after grant/revoke reopen/refresh those screens to update visible car lists/buttons. SceneManagerGarage may keep old model loaded until reload/selection change. Showroom `LateUpdate`/`UpdateUI` rechecks `IsCarOwned`, but active `SingleCarSelectItem`/CarSelect lists may remain stale.
9. **Display names / localisation**: `GetCarNiceName`/`GetCarShortName` depend on localisation manager; guard against null/empty and fall back to `CarInfo.Key`. `CarInfo.get_*Name` returns localisation key, not display name.
10. **Runtime list vs JSON**: static `CarMetadata.High.466.raw` / `car_fettle_data.json` has 163 keys, but `CarsInDatabase` is filtered at load; always enumerate runtime `CarDatabase.GetAllCars 0x684524`. If a key is filtered out of `CarsInDatabase`, `GetCar` returns `DefaultCarInfo`; granting/revoking it may be meaningless/broken in UI.
11. **Save timing**: changes are in managed memory; call `RequestImmediateSaveActiveProfile 0x855d28` after the batch on main thread, not from background thread. If the process is killed before `PlayerProfileManager.Update 0x854ff4` runs, changes may be lost. Do not call Save while in the middle of modifying a list.
12. **Existing `CarBehaviour.Revoke 0x642ed4`**: safe (no money) and might be usable with a fake CarBehaviour struct whose `+0x10=profile`, but it does no cleanup and allocates/splits strings; direct `CarsOwned` removal + cleanup is simpler and avoids relying on managed helper preconditions.
