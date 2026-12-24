# CSR Racing 5.1.5 arm64 — Resource Manager: Upgrades

All addresses are ELF VMAs in `work/lib/arm64-v8a/libil2cpp.so`. For `.text` (LOAD segment 0, `Offset == VirtAddr == 0`) the file offset equals the VMA. Bytes below are the original 16 bytes read from the file. LOAD segment 1 has `Offset = VirtAddr - 0x10000` for data/GOT.

## 1. Upgrade types

`CarUpgrades` (type 2283) static fields:
- `+0x00 validUpgrades` → `List<int>` (built by cctor `0xaaf8f4`: adds **0,1,2,3,4,5,6**, 7 entries)
- `+0x08 upgradeNames` → `List<string>` (8 entries, indices 0..7)
- `+0x10 upgradeNamesShort` → `List<string>` (8 entries)
- `+0x18 upgradeTextIDsForLocalisation` → `List<string>` (8 entries)

Getters (static; x0/x1 dummy, return list in x0):
`get_ValidUpgrades 0xaaf754`, `get_UpgradeNames 0xaaf7bc`, `get_UpgradeNamesShort 0xaaf824`, `get_UpgradeTextIDsForLocalisation 0xaaf88c`.

`eUpgradeType` enum names in `global-metadata.dat` are contiguous in declaration order:
`ENGINE, TURBO, INTAKE, NITROUS, BODY, TYRES, TRANSMISSION, INVALID`.
Combined with cctor 0..6 and Localisation keys (`TEXT_UPGRADES_ENGINE/TURBO/INTAKE/NITROUS/BODY/TYRES/TRANSMISSION` in `work/Localisation_EN.High.613.raw`):

| type index | enum name | UI label (EN) | meaning |
|---:|---|---|---|
| 0 | `ENGINE` | `ENGINE` | Engine / BHP |
| 1 | `TURBO` | `TURBO` | Turbo / BHP |
| 2 | `INTAKE` | `INTAKE` | Intake / BHP |
| 3 | `NITROUS` | `NITROUS` | Nitrous |
| 4 | `BODY` | `BODY` | Body / weight reduction (user-facing "Weight") |
| 5 | `TYRES` | `TIRES` | Tyres / grip |
| 6 | `TRANSMISSION` | `TRANSMISSION` | Transmission |
| 7 | `INVALID` | `NOTSET` (unused by ValidUpgrades) | sentinel/8th array slot |

Max level is **5**: `CarUpgradeData..cctor 0x83a10c` writes byte `5` to its class static `+0x10`; `CarUpgradeStatus.Convert 0x83ae20` clamps to `0..5`.

## 2. Relevant layouts

`CarGarageInstance` (type 3363):
| Off | Field |
|---:|---|
| `+0x10` | `CarDBKey` (`Il2CppString*`) |
| `+0x18` | `UpgradeStatus` (`Dictionary<int, CarUpgradeStatus>*`) |
| `+0x7c` | `MoneySpentOnUpgrades` (int32) |
| `+0x80` | `NumUpgradesBought` (int32) |
| `+0xa0` | `CurrentTier` (int32) |
| `+0xa4` | `CurrentPPIndex` (int32) |
| `+0xa8` | `TightLoopQuarterMileTime` (float; scratch cache, **not saved** by mapper) |
| `+0xac` | `TightLoopQuarterMileTimeAdjust` (float; saved) |
| `+0xb0` | `EliteCar` (bool) |
| `+0xb1` | `SportsUpgrade` (bool) |

`CarUpgradeStatus` (type 2951):
| Off | Field |
|---:|---|
| `+0x10` | `levelOwned` (uint8) |
| `+0x11` | `levelFitted` (uint8) |
| `+0x12` | `evoOwned` (uint8) |

No other fields exist on `CarUpgradeStatus`.

`CarUpgradeSetup` (type 2952): `+0x10 CarDBKey`, `+0x18 UpgradeStatus` (Dictionary<int,CarUpgradeStatus>), `+0x3c IsFettled`, etc.
`PlayerProfile` (3371): `+0x18 ProfileData`, `+0x28 PlayerPhysicsSetup`, `+0x38 mCurrentCarUpgradeSetup`.
`PlayerProfileData` (3390): `+0x2a0 CurrentlySelectedCarDBKey`, `+0x2a8 CarsOwned` (`List<CarGarageInstance>`), `+0x225 HasBoughtFirstUpgrade`.
`PlayerProfileManager`: `+0x18 ActiveProfile`, `+0x30 immediate-save flag`, `+0x31 convenient-save flag`.

IL2CPP `List<T>` layout observed in game helpers: `+0x10 _items` array, `+0x18 _size`; array length is at `array+0x18`, element data starts at `array+0x20` (8-byte elements for object refs, 4-byte for int). `List.Find` 0x10adde0 / Add 0x10ad4d8 confirm this.

## 3. Callable functions / ABIs / original bytes

Hook bytes are first 16 original bytes. **Short functions: do not overwrite past their end.** `0x618470` is only 8 bytes (`ldr x0,[x0,#0x38]; ret`), next function starts at `0x618478`, so a hook may patch only 4 bytes. `0x83a918` is 8 bytes. `0x855d28` and `0x855f98` are 12 bytes each.

| Function | Addr | ABI / result | Original first 16 bytes |
|---|---:|---|---|
| `CarGarageInstance.SetAndApplyUpgradeLevelToAllUpgrades` | `0x73ca3c` | `x0=CarGarageInstance*`, `w1=level` (0..5), void | `f85fbca9 f65701a9 f44f02a9 fd7b03a9` |
| `CarUpgradeStatus.Convert` | `0x83ae20` | static-dummy: `x0=0`, `w1=level`, `x2=0`; returns clamped int in `w0` | `f44fbea9 fd7b01a9 fd430091 348900b0` |
| `Dictionary<int,CarUpgradeStatus>.get_Item` (`sub_ff1b7c`) | `0xff1b7c` | `x0=dict*`, `w1=key`, `x2=MethodInfo*`; returns `CarUpgradeStatus*` in `x0`; **throws KeyNotFoundException if absent** | `fc6fbaa9 fa6701a9 f85f02a9 f65703a9` |
| `Dictionary<int,CarUpgradeStatus>.Add` (`sub_ff1e3c`) | `0xff1e3c` | `x0=dict*`, `w1=key`, `x2=CarUpgradeStatus*`, `x3=MethodInfo*`; void; throws if duplicate | `fc6fbaa9 fa6701a9 f85f02a9 f65703a9` |
| `CarUpgradeStatus..ctor` | `0x83a918` | `x0=obj*`, `x1=0`; just calls object ctor (no-op) | `e1031faa 9d9d1214` (8 bytes) |
| `PlayerProfile.SetUpgradeLevelFitted` | `0x617f80` | `x0=profile*`, `w1=type`, `w2=level`; void; **current car only**, rebuilds `profile+0x38` | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `PlayerProfile.SetUpgradeLevelOwned` | `0x618040` | `x0=profile*`, `w1=type`, `w2=level`; void; **current car only**, rebuilds `profile+0x38` | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `PlayerProfile.GetUpgradeLevelOwned` | `0x618478` | `x0=profile*`, `w1=type` → byte owned in `w0` (current car) | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `PlayerProfile.GetUpgradeLevelFitted` | `0x61850c` | `x0=profile*`, `w1=type` → byte fitted in `w0` (current car) | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `PlayerProfile.GetCurrentCar` | `0x60cf78` | `x0=profile*` → `CarGarageInstance*` (may be temp!) | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `PlayerProfile.GetOwnedCar` | `0x617c4c` | `x0=profile*`, `x1=Il2CppString* carID` → owned `CarGarageInstance*` or `0` | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `PlayerProfile.GiveUpgrade` | `0x61aa60` | `x0=profile*`, `x1=carID string`, `w2=type` → 1; **only increments levelOwned (+1), no fit/clamp** | `f85fbca9 f65701a9 f44f02a9 fd7b03a9` |
| `PlayerProfile.GetUpgradeSetupForCar` | `0x618124` | **car in `x1`** (x0 ignored/pass car); creates new `CarUpgradeSetup*`, returns `x0`; copies only owned/fitted | `fa67bba9 f85f01a9 f65702a9 f44f03a9` |
| `PlayerProfile.UpdateCurrentCarSetup` | `0x611fa4` | `x0=profile*`; `car=GetCurrentCar`; `profile+0x38=GetUpgradeSetupForCar(car)`; void | `f44fbea9 fd7b01a9 fd430091 f30300aa` |
| `PlayerProfile.FillInUpgradeSetup` | `0x618100` | `x0=profile*`, **`x1=CarGarageInstance*` forwarded**; same as UpdateCurrentCarSetup for supplied car. 0 callers (dead). | `f44fbea9 fd7b01a9 fd430091 f30300aa` |
| `PlayerProfile.GetCurrentCarUpgradeSetup` | `0x618470` | `x0=profile*` → `profile+0x38` | `001c40f9 c0035fd6` (**8 bytes only**) |
| `PlayerProfile.UpdateCurrentPhysicsSetup` | `0x61837c` | `x0=profile*`; rebuilds `+0x38`, sync physics via CarStatsCalculator, sets `+0x28`, calls `SetOutStats`; void | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `CarUpgradeSetup.SetFullyUpgraded` | `0x83aa44` | `x0=setup*`; sets fitted `+0x11=5` for valid types in setup; not owned/evo | `fa67bba9 f85f01a9 f65702a9 f44f03a9` |
| `CarUpgradeSetup.IsFullyUpgraded` | `0x83c07c` | `x0=setup*` → bool | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `CarGarageInstance.GetIsFullyUpgraded` | `0x73c160` | `x0=car*`; checks owned `+0x10 >= 5` for all valid types → bool | `fa67bba9 f85f01a9 f65702a9 f44f03a9` |
| `CarGarageInstance.GetIsFullyFitted` | `0x73c32c` | `x0=car*`; checks fitted `+0x11 >= 5` for all valid types → bool | `fa67bba9 f85f01a9 f65702a9 f44f03a9` |
| `CarGarageInstance.GetIsAsFittedAsPossible` | `0x73c4f8` | `x0=car*`; non-evo = GetIsFullyFitted; evo compares CarInfo evolution counts vs fitted sum | `fc6fbaa9 fa6701a9 f85f02a9 f65703a9` |
| `CarUpgrades.get_ValidUpgrades` | `0xaaf754` | static, no args → `List<int>*` | `f44fbea9 fd7b01a9 fd430091 937500b0` |
| `CarUpgrades.get_UpgradeNames` | `0xaaf7bc` | static, no args → `List<string>*` | `f44fbea9 fd7b01a9 fd430091 937500b0` |
| `CarUpgrades.get_UpgradeNamesShort` | `0xaaf824` | static, no args → `List<string>*` | `f44fbea9 fd7b01a9 fd430091 937500b0` |
| `CarUpgrades.get_UpgradeTextIDsForLocalisation` | `0xaaf88c` | static, no args → `List<string>*` | `f44fbea9 fd7b01a9 fd430091 937500b0` |
| `PlayerProfileManager.get_Instance` | `0x854be4` | static, no args → manager* | `f44fbea9 fd7b01a9 fd430091 538800d0` |
| `PlayerProfileManager.get_ActiveProfile` | `0x854c88` | `x0=manager*` → `[x0+0x18]` profile* | not hook target (16-byte fn) |
| `PlayerProfileManager.Update` | `0x854ff4` | `x0=manager*`; flushes save flags | `f44fbea9 fd7b01a9 fd430091 548800d0` |
| `PlayerProfileManager.RequestImmediateSaveActiveProfile` | `0x855d28` | `x0=manager*`; sets byte `+0x30=1`; void | `e8030032 08c00039 c0035fd6` (12 bytes) |
| `PlayerProfileManager.RequestConvenientSaveActiveProfile` | `0x855f98` | `x0=manager*`; sets byte `+0x31=1`; void | `e8030032 08c40039 c0035fd6` (12 bytes) |
| `PlayerProfileManager.PerformConvenientSave` / `OnScreenChanged` | `0x855bf8` / `0x855bf4` | `x0=manager*`; if `+0x31`, saves active profile | `f44fbea9 fd7b01a9 fd430091 548800d0` |
| `TuningScreen.get_CurrentUpgradeType` | `0x69d490` | `x0=screen*` → int type | `f44fbea9 fd7b01a9 fd430091 e1031faa` |
| `TuningScreen.get_IsCurrentPartOwned` | `0x69d618` | `x0=screen*` → bool (`selectedLevel <= GetUpgradeLevelOwned`) | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `TuningScreen.get_IsCurrentPartFitted` | `0x69d7f0` | `x0=screen*` → bool (`status+0x11 == selectedLevel`) | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `TuningScreen.get_IsCurrentPartEvoUnlocked` | `0x69d8c0` | `x0=screen*` → bool (`status+0x12 >= selectedLevel`) | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `TuningScreen.UnlockEvoToken` | `0x6a076c` | `x0=screen*`; sets `status+0x12 = selectedLevel`, RefreshAllUI, requests immediate save | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `TuningScreen.RefreshAllUI` | `0x69e408` | `x0=screen*`; rereads profile/setup and recalculates stats UI | `fa67bba9 f85f01a9 f65702a9 f44f03a9` |
| `TuningScreen.OnActivate` | `0x6a19e8` | `x0=screen*`, `w1` flag; caches car/PP and resets CarStatsCalculator | `f85fbca9 f65701a9 f44f02a9 fd7b03a9` |
| `TuningScreen.OnDeactivate` | `0x6a1db8` | `x0=screen*` | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `TuningScreen.Update` | `0x6a1e74` | `x0=screen*` | `e923ba6d fa6701a9 f85f02a9 f65703a9` |
| `TuningScreen.RequestBackup` | `0x6a2e20` | `x0=screen*`; calls UpdateCurrentPhysicsSetup + RequestImmediateSave | see disasm; not primary hook |
| `TuningScreen.FitCurrentUpgradeLevelInProfileAndRefreshUI` | `0x6a09cc` | `x0=screen*`, `w1` flag; calls SetUpgradeLevelFitted + RefreshAllUI | `f85fbca9 f65701a9 f44f02a9 fd7b03a9` |
| `TuningScreen.PurchaseUpgradeInProfile` | `0x6a0f88` | `x0=screen*`; purchase flow | `fc6fbaa9 fa6701a9 f85f02a9 f65703a9` |
| `PlayerProfile.UpdateCurrentPhysicsSetup` | `0x61837c` | see above | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `PlayerProfileManager.CurrentCarNewPP` | `0x855c8c` | dummy/static `x0=0`, `s0=qm float`, `w3=newPP`; writes `car+0xa4`,`car+0xa8` | `e923bd6d f44f01a9 fd7b02a9 fd830091` |
| `CarStatsCalculator.Update` | `0x83671c` | `x0=calc*`; calls CurrentCarNewPP when PI ready | `f85fbca9 f65701a9 f44f02a9 fd7b03a9` |
| `CarStatsCalculator.CalculateStatsForHumanCarWithUpgradeSetup` | `0x836124` | `x0=calc*`, `x1=CarUpgradeSetup*`, `x2=0`; sync physics calc (no `+0xa4` write) | `f85fbca9 f65701a9 f44f02a9 fd7b03a9` |
| `PlayerProfileMapper.GetCarUpgradeStatus` | `0x8571b4` | JSON→status, clamps all 3 bytes | `f657bda9 f44f01a9 fd7b02a9 fd830091` |
| `PlayerProfileMapper.SetUpgradeStatus` | `0x85d784` | status→JSON; writes owned always, fitted if ≠ owned, evo only if nonzero | `f657bda9 f44f01a9 fd7b02a9 fd830091` |

### Metadata-usage pointers needed for IL2CPP generic helpers

At runtime these `.got` slots hold a pointer to a `.bss` metadata cell; dereference twice to get the object:
- `get_Item` MethodInfo*: `*(void**)( *(uintptr_t*)(base + 0x1879c88) )` (slot → `0x193aaf0`)
- `Add` MethodInfo*: `*(void**)( *(uintptr_t*)(base + 0x185d590) )` (slot → `0x193c808`)
- `CarUpgradeStatus` Il2CppClass*: `*(void**)( *(uintptr_t*)(base + 0x18b0068) )` (slot → `0x19313f8`)
- `il2cpp_object_new` wrapper: `0x11ca368(x0=class*)` → new object (zero-initialized); ctor `0x83a918(obj, 0)`.

These are GOT slots; file offset = VMA − 0x10000 for them.

## 4. `CarGarageInstance.SetAndApplyUpgradeLevelToAllUpgrades` (0x73ca3c)

Full disasm checks only `CarGarageInstance` dict values and writes two bytes. Pseudo-code:

```c
void CarGarageInstance_SetAndApplyUpgradeLevelToAllUpgrades(CarGarageInstance *car, int level) {
    uint8_t lvl = (uint8_t)CarUpgradeStatus_Convert(0, level, 0); // clamp 0..5
    Dictionary *dict = *(Dictionary**)((char*)car + 0x18);
    foreach (CarUpgradeStatus *st in dict.Values) {
        st->levelOwned  = lvl;   // +0x10
        st->levelFitted = lvl;   // +0x11
    }
}
```

It does **not** update/touch:
- `evoOwned (+0x12)` — left untouched
- `CurrentPPIndex (+0xa4)` / `TightLoopQuarterMileTime (+0xa8)` / `CurrentTier (+0xa0)`
- `MoneySpentOnUpgrades (+0x7c)` / `NumUpgradesBought (+0x80)`
- `PlayerProfile.mCurrentCarUpgradeSetup (+0x38)` / `PlayerPhysicsSetup (+0x28)`
- `CarStatsCalculator` caches or profile save

With `level=0` it clamps to 0 and sets every status's owned+fitted to 0 (revocation works), but leaves `evoOwned` and all derived counters/caches unchanged. It throws if car/dict/any status is NULL. Caller must rebuild cached setup for current car (`UpdateCurrentCarSetup` or `UpdateCurrentPhysicsSetup`) and request save.

`CarGarageInstance..ctor 0x73b9cc` creates an initially empty `UpgradeStatus` dictionary; `SetupNewGarageInstance 0x73ba3c` then allocates one `CarUpgradeStatus` per entry in `ValidUpgrades` (0..6), adds it via `Dictionary.Add 0xff1e3c`, and sets owned/fitted = 0 (evo stays zero-initialized). Save loader `PlayerProfileMapper.GetCarGarageInstance 0x85732c` deserializes the dictionary using `ValidUpgrades` and `GetCarUpgradeStatus` clamps all 3 bytes. Game code (`GetUpgradeSetupForCar`, TuningScreen getters) assumes all 7 keys exist and uses `get_Item` directly, so for normal owned cars all 0..6 statuses are present.

## 5. Evo / elite / counters

- `evoOwned (+0x12)` is the only extra per-upgrade byte. It is persisted by `SetUpgradeStatus` (only writes JSON field if nonzero) and loaded/clamped by `GetCarUpgradeStatus`.
- `TuningScreen.get_IsCurrentPartEvoUnlocked 0x69d8c0` returns `status->evoOwned >= selectedLevel`; `TuningScreen.UnlockEvoToken 0x6a076c` writes `status->evoOwned = selectedLevel`, then `RefreshAllUI` + immediate save request.
- `CarInfo.UsesEvoUpgrades 0x73c7d0` checks the car DB evolution sequence list; `CarGarageInstance.GetIsAsFittedAsPossible 0x73c4f8` for evo cars compares earned evolution counts (`CarInfo.EvolutionUpgradesEarned 0x73c8f0`) vs sum of `levelFitted`.
- For **full revoke/reset to stock**: set `evoOwned = 0` as well as owned/fitted 0 (old all-upgrade function did not). For **max**: set `evoOwned = 5` (or `max(evoOwned, level)`) to match full evo unlock; harmless on non-evo cars, but cleanest is set it on all statuses or only if car uses evo upgrades.
- `CarGarageInstance.GetUpgradeSetupForCar` (`0x618124`) copies **only** bytes `+0x11` and `+0x10` from the car dict into the new setup; default setup statuses are created via `CarUpgradeSetup.SetDefaultUpgradeStatus 0x83a790`. It does **not** copy `evoOwned`; TuningScreen reads evoOwned directly from the live car dict via `sub_ff1b7c`.
- `GetIsFullyUpgraded 0x73c160` reads owned `+0x10`; `GetIsFullyFitted 0x73c32c` reads fitted `+0x11`; both compare against static max 5. `CarUpgradeSetup.SetFullyUpgraded 0x83aa44` only writes fitted `+0x11=5` in a setup (doesn't touch owned/evo/car).
- `MoneySpentOnUpgrades (+0x7c)` and `NumUpgradesBought (+0x80)` are purchase-history counters, serialized by mapper. Only `PlayerProfile.OrderUpgrade 0x61925c` increments them (MoneySpent += cash cost, NumUpgradesBought += 1; also if NumUpgradesBought==0 it calls `sub_92bc34(...,0x23,...)` and sets `ProfileData+0x225 HasBoughtFirstUpgrade=1`). `MetricsCalculate.CumulativeUpgradesBoughtForCurrentCar 0x92f578` reads `car+0x80`. They are not level state and should **not** be zeroed by grant/revoke/reset; leaving them avoids re-triggering first-upgrade metrics/tutorials and keeps achievement/metric history consistent.
- Per-car flags `EliteCar (+0xb0)` and `SportsUpgrade (+0xb1)` are classified/serialized booleans; do not modify them during level changes.

## 6. UI caching, refresh, persistence

- `PlayerProfile.SetUpgradeLevelFitted 0x617f80` / `SetUpgradeLevelOwned 0x618040`: each calls `GetCurrentCar(profile)` (twice), gets status for type from that car's dict, clamps level via Convert, writes only one byte (`+0x11` or `+0x10`), then `profile+0x38 = GetUpgradeSetupForCar(car)`. They cannot target a non-current car; each call allocates a new setup, and they don't touch evo/counters/PP/save.
- `PlayerProfile.GetUpgradeSetupForCar 0x618124` (x1=car) creates a new `CarUpgradeSetup`, copies `levelFitted` and `levelOwned` for all valid types; cached at `profile+0x38` by `UpdateCurrentCarSetup 0x611fa4` (x0=profile) or `UpdateCurrentPhysicsSetup 0x61837c`. `FillInUpgradeSetup 0x618100` forwards x1 untouched to GetUpgradeSetupForCar and has no callers; avoid.
- `UpdateCurrentPhysicsSetup 0x61837c` additionally calls `CarStatsCalculator.Instance` → `CalculateStatsForHumanCarWithUpgradeSetup(0x836124, setup)` (sync physics including `ApplyCarUpgrades 0x74a03c` using `levelFitted +0x11`), stores `profile+0x28 = get_playerCarPhysicsSetup`, and `SetOutStats 0x836a38`. It does **not** write `CarGarageInstance.CurrentPPIndex +0xa4`; use it (or at least `UpdateCurrentCarSetup`) after editing the current car.
- TuningScreen caches: on `OnActivate 0x6a19e8`, `screen+0x198 = GetCurrentCar(profile)`, `screen+0x1a0/+0x1a4` = cached PP from `car+0xa4`, and resets CarStatsCalculator stat cache (`ResetStatCache 0x835f2c`). `get_CurrentUpgradeType 0x69d490` returns current tab/type; `get_IsCurrentPartOwned/Fitted/EvoUnlocked` read live car dict / profile getters; `RefreshAllUI 0x69e408` calls `GetCurrentCarUpgradeSetup` (cached `profile+0x38`), `GetUpgradeLevelFitted`, `CarDatabase.GetCarUpgrade 0x68df0c`, then `CalculateFreshCarStatsAndUpdateTheCarStatsUI 0x69e214` → `CarStatsCalculator.CalculateStatsForUpgradeScreen 0x836f88`. `TuningScreen.Update 0x6a1e74` calls `RefreshAllUI` when internal change flags are set and triggers async PP calculation when not calculating.
- No dedicated "upgrade changed" event is needed/found; UI is pull-based. If a TuningScreen instance is available, call `RefreshAllUI(screen)` after updating profile+setup; otherwise closing/reopening TuningScreen triggers OnActivate/refresh and recalculates. Note `OnActivate` reads `car+0xa4` immediately, so displayed PP may be stale for a few frames/until `CarStatsCalculator.Update 0x83671c` finishes and calls `PlayerProfileManager.CurrentCarNewPP 0x855c8c` (which writes `car+0xa4 = newPP` and `car+0xa8 = float tight-loop time`). `CurrentTier +0xa0` is not updated by upgrade changes; it comes from `CarInfo.BaseCarTier (+0x70)` at car setup and is serialized by mapper.
- Leaving TuningScreen (`RequestBackup 0x6a2e20`) calls `UpdateCurrentPhysicsSetup 0x61837c` and `RequestImmediateSaveActiveProfile 0x855d28`. `UnlockEvoToken 0x6a076c` calls `RefreshAllUI` then `RequestImmediateSaveActiveProfile`.
- Persistence: `PlayerProfileManager.Update 0x854ff4` checks flag `manager+0x30`; when set it clears `+0x30/+0x31` and calls `PlayerProfile` save routine `0x60fa0c` (serializes `ProfileData` via `PlayerProfileMapper.ToJson 0x8624d0`, including car upgrade dictionaries through `SetCarGarageInstance 0x85d884`/`SetUpgradeStatus 0x85d784`, PP `+0xa4`, Tier `+0xa0`, MoneySpent `+0x7c`, NumBought `+0x80`, evo bytes). `RequestImmediateSaveActiveProfile 0x855d28` sets `manager+0x30=1`; `RequestConvenientSaveActiveProfile 0x855f98` sets `manager+0x31=1`, and `PlayerProfileManager.OnScreenChanged 0x855bf4` → `PerformConvenientSave 0x855bf8` saves when `+0x31` is set. Because direct memory writes bypass purchase/UI handlers that request saves, call `RequestImmediateSaveActiveProfile(manager)` after your batch (processed next `PlayerProfileManager.Update` on main thread). Closing TuningScreen also requests an immediate save.

## 7. `GetCurrentCar` may return a temporary non-owned instance

`PlayerProfile.GetCurrentCar 0x60cf78`: finds `CarsOwned (+0x2a8)` element whose `CarDBKey (+0x10)` equals `ProfileData.CurrentlySelectedCarDBKey (+0x2a0)`; if not found it allocates `new CarGarageInstance` (`0x73b9cc`) + `SetupNewGarageInstance 0x73ba3c` with the selected key and returns it **without adding it to `CarsOwned`**. It has 134 call sites (including UI/race) and returns non-null whenever profile is valid.

Resource actions must target real owned entries:
- Current owned car: `key = *(void**)(*(void**)(profile+0x18) + 0x2a0)`; `car = PlayerProfile.GetOwnedCar(profile, key) (0x617c4c, x0=profile, x1=string)` — returns 0 if not owned. Or scan `CarsOwned` for the `GetCurrentCar` pointer. Skip if not found/temporary.
- All owned cars: `profileData = *(void**)(profile+0x18)`; `list = *(void**)(profileData+0x2a8)`; `items = *(void**)(list+0x10)`; `size = *(int*)(list+0x18)`; element i = `*(void**)(items+0x20 + i*8)`.
- Never call `GiveCar`/auto-granting hooks as part of upgrade edits; iterate existing list only. Run on Unity main thread and do not mutate `CarsOwned`.

## 8. Recommended native C design

Core helpers (all calls on main thread):

```c
void *get_profile_manager(void) { return ((void*(*)(void))0x854be4)(); } // static
void *get_profile(void *mgr) { return ((void*(*)(void*))0x854c88)(mgr); } // returns mgr->+0x18
void *get_owned_current(void *profile) {
    void *pd = *(void**)((char*)profile + 0x18);
    void *key = *(void**)((char*)pd + 0x2a0);
    if (!key) return 0;
    return ((void*(*)(void*, void*))0x617c4c)(profile, key); // GetOwnedCar
}
uint8_t clamp5(int l) { return l < 0 ? 0 : (l > 5 ? 5 : (uint8_t)l); }

// runtime metadata usage
void *mi_get = *(void**)(*(uintptr_t*)(base + 0x1879c88)); // Dictionary<int,CarUpgradeStatus>.get_Item MethodInfo*
void *mi_add = *(void**)(*(uintptr_t*)(base + 0x185d590)); // .Add MethodInfo*
void *status_class = *(void**)(*(uintptr_t*)(base + 0x18b0068)); // CarUpgradeStatus Il2CppClass*

void *get_status(void *car, int type) {
    void *dict = *(void**)((char*)car + 0x18);
    return ((void*(*)(void*, int, void*))0xff1b7c)(dict, type, mi_get);
}
void set_status(void *car, int type, int level, int evo) {
    uint8_t l = clamp5(level);
    uint8_t *st = (uint8_t*)get_status(car, type);
    st[0x10] = l;      // levelOwned
    st[0x11] = l;      // levelFitted
    if (evo >= 0) st[0x12] = (uint8_t)evo; // evoOwned (pass 0 for reset, 5 for max, or l)
}

// optional missing-key fallback (normally unnecessary):
//   st = il2cpp_object_new(status_class) (0x11ca368);
//   CarUpgradeStatus_ctor(st, 0) (0x83a918);
//   DictAdd(dict, type, st, mi_add) (0xff1e3c);

void refresh_current(void *profile) {
    // full sync refresh of mCurrentCarUpgradeSetup +0x38, PlayerPhysicsSetup +0x28, CarStatsCalculator
    ((void(*)(void*))0x61837c)(profile); // UpdateCurrentPhysicsSetup
    // cheaper alternative if physics stale is acceptable:
    // ((void(*)(void*))0x611fa4)(profile); // UpdateCurrentCarSetup
}
void request_save(void *mgr) {
    ((void(*)(void*))0x855d28)(mgr); // RequestImmediateSaveActiveProfile -> flushed in manager Update
}
```

Actions:
1. **Give/revoke/arbitrary level for ONE type on current/selected car (5/0 or 0..5)**:
   - `profile=get_profile(mgr); car=get_owned_current(profile); if(!car) return;`
   - `set_status(car, type, level, level)` (owned=fitted=level; evoOwned=level; for revoke level=0 resets evoOwned too).
   - `refresh_current(profile)`; `request_save(mgr)`; optionally refresh active TuningScreen via `0x69e408` if you have its pointer.
   - For a selected non-current owned car selected from mod menu, use its real `CarGarageInstance*` from `CarsOwned`/`GetOwnedCar`; skip `refresh_current` unless it is the current owned car; still `request_save`.
2. **Max all upgrade types on current car**:
   - Loop `type=0..6`, `set_status(car,type,5,5)`; or `SetAndApplyUpgradeLevelToAllUpgrades(car,5)` then loop 0..6 to set `st[0x12]=5`.
   - `refresh_current(profile)`; `request_save(mgr)`.
3. **Reset all upgrade types on current car to 0 ("stock")**:
   - Loop `type=0..6`, `set_status(car,type,0,0)`; or `SetAndApply(car,0)` then loop 0..6 set `st[0x12]=0` (needed because SetAndApply doesn't touch evoOwned).
   - `refresh_current(profile)`; `request_save(mgr)`.
   - Leave `MoneySpentOnUpgrades`, `NumUpgradesBought`, `HasBoughtFirstUpgrade` unchanged.
4. **Max/reset all owned cars**:
   - Iterate `CarsOwned` list snapshot (`items[i]` for `i < size`); for each non-null car loop types 0..6: max → owned=fitted=evo=5; reset → 0. Avoid calling `GetCurrentCar` for each car and avoid mutating the list.
   - After the loop, determine current owned car (`get_owned_current(profile)`); if non-null call `refresh_current(profile)` once.
   - `request_save(mgr)`. Do not call `CurrentCarNewPP` with fake values; `CurrentPPIndex +0xa4` will refresh when TuningScreen/CarStatsCalculator next calculates, or leave it stale until then.

Do not use `PlayerProfile.SetUpgradeLevelOwned/Fitted` for non-current cars, and note they each rebuild setup/allocation and only target `GetCurrentCar()` (possibly temp). Do not use `GiveUpgrade` for granting levels (only +1 owned, no fit/clamp).

### Risks / notes
- `get_Item 0xff1b7c` throws on missing key; normal owned/loaded cars have all 7 statuses (game itself calls it unguarded). If editing a malformed/synthetic car, check/add missing status via `0xff1e3c`/`StatusCtor`.
- `GetCurrentCar` can return a temporary unowned object; always validate via `CarsOwned`/`GetOwnedCar` or edits are lost.
- Cached `PlayerProfile+0x38` setup and `+0x28` PlayerPhysicsSetup must be rebuilt for current car; `GetCurrentCarUpgradeSetup` is just a 2-instruction getter and will otherwise return old levels.
- `CurrentPPIndex +0xa4` / UI stats are not updated by byte writes; reopening TuningScreen (or calling `RefreshAllUI` + waiting for CarStatsCalculator.Update) recalculates them. `CurrentTier +0xa0` is not upgrade-derived and should be left untouched.
- `evoOwned` affects Evo unlock UI and is persisted; reset it to 0 for full revoke and set to 5 for max.
- Direct mutations are invisible to an already-open TuningScreen until refresh/reopen; no event/notification is needed, just request save and refresh/reopen.
- Saving is asynchronous via `PlayerProfileManager` flags; call `RequestImmediateSaveActiveProfile(manager)` and let `PlayerProfileManager.Update` write, or rely on leaving TuningScreen which triggers both physics refresh and save request. Profile mapper saves all three status bytes, PP, tier, MoneySpent and NumUpgradesBought.
- Keep all list/dict/UI operations on the Unity main thread; do not modify `CarsOwned` while UI is enumerating it.
