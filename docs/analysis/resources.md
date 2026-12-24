# CSR Racing 5.1.5 — Resource Systems Reversing (Fuel / Owned Cars / Upgrades / Super Nitrous)

Scope: fuel, owned cars, car upgrades, super nitrous. **No cash/gold balance changes** are proposed.
All addresses below are ELF virtual addresses and also file offsets for `.text` (LOAD segment 0 has `p_offset == p_vaddr`).
Original bytes were read from `work/lib/arm64-v8a/libil2cpp.so`. `work/libil2cpp.so` / APK were not modified.

Artifacts from this analysis (all under `work/analysis/`):
`resource_fields.txt` (selected type layouts), `resource_types_extra.txt` / `resource_types_account.txt`,
`resource_dec1.c` … `resource_dec8.c` (kuna output), `resource_entries.txt`, `resource_xrefs*.txt`.

---

## 1. Class layouts / field offsets (from metadata + fieldOffsets relocations)

### PlayerProfile (type 3371, instance size fields)
| Offset | Field | Notes |
|---:|---|---|
| `+0x18` | `ProfileData` | pointer to `PlayerProfileData` (confirmed by disasm in getters) |
| `+0x38` | `mCurrentCarUpgradeSetup` | cached `CarUpgradeSetup*`; `GetCurrentCarUpgradeSetup` is just `ldr x0,[x0,#0x38]; ret` |
| `+0x40` | `LastAcquiredCar` | `Il2CppString*` |
| `+0x28` | `PlayerPhysicsSetup` | |
| static helpers used everywhere | `PlayerProfileManager.get_Instance` `0x854be4`, `get_ActiveProfile` `0x854c88` | returns the live `PlayerProfile*` |

### PlayerProfileData (type 3390, 275 fields; relevant subset)
| Offset | Field | Type / notes |
|---:|---|---|
| `+0xb8` | `FuelPips` | int32 — actual fuel amount |
| `+0xbc` | `GoldFuelRefills` | int32 |
| `+0xc0` | `LastFuelAutoReplenishedTime` | DateTime (16 bytes, +0xc0..+0xcf) |
| `+0xd8` | `FreeUpgradesLeft` | int32 |
| `+0xf4` | `BoostNitrousUsed` | int32 — used count against `Account.SuperNitrous` |
| `+0x224` | `HasBoughtFirstCar` | bool |
| `+0x225` | `HasBoughtFirstUpgrade` | bool |
| `+0x2a0` | `CurrentlySelectedCarDBKey` | `Il2CppString*` |
| `+0x2a8` | `CarsOwned` | `List<CarGarageInstance>` (IL2CPP List) |
| `+0x2b0` | `CarsWonInMultiplayer` | list |
| `+0x2b8` | `NewCars` | `List<string>` of car keys |
| `+0x390` | `Consumables` | Dictionary `<eCarConsumables, ConsumableInfo>` (timed N2O/engine/tyre/PR, not Super Nitrous) |
| `+0x398` | `UnlimitedFuel` | `UnlimitedFuelInfo` inline: Expires (+0x398, 16B), ExpiresSync (+0x3a8, 16B), CmlMinutesPurchased, HasSeenRenewalPopup, RaceTeamPopupTimesSeen (ends before +0x3c8) |
| `+0x428` | `NumberOfFuelRefillsRemaining` | int32 |
| `+0x42c` | `NumberOfFuelPipsRewardsRemaining` | int32 |
| `+0x4a8` | `VideoForFuelTimestamps` | List |
| `+0x548` | `HasUpgradedFuelTank` | bool |
| `+0x549` | `HasReceivedFuelTankUpgradeRefill` | bool |
| `+0x588` | `FuelAdPromptToggles` | |
| `+0x5b8` | `WTBoostNitrousStatus` | `WorldTourBoostNitrous` inline status |

### Fuel config (`FuelData` / `CurrenciesConfiguration`)
`CurrenciesConfiguration` has `Fuel` pointer at `+0x18`; `FuelData` fields:
`+0x10 GoldToFillTank`, `+0x14 FacebookInviteGain`, `+0x18 TwitterInviteFuelGain`,
**`+0x1c FuelTankSize`**, **`+0x20 MaxAllowedFuel`**, `+0x24 RegulationRaceCost`,
`+0x28 RestrictionCost`, `+0x2c DailyBattleCost`, `+0x30 LadderRaceCost`, `+0x34 CrewBattleCost`,
`+0x38 CarSpecificCost`, `+0x3c BossBattleCost`, `+0x40 ManufacturerCost`, `+0x44 RelayRaceLegCost`,
`+0x48 DefaultOtherCost`.

### Owned car object: `CarGarageInstance` (type 3363; this is what `CarsOwned` / `GetOwnedCar` return)
| Offset | Field |
|---:|---|
| `+0x10` | `CarDBKey` (`Il2CppString*`, the car ID) |
| `+0x18` | `UpgradeStatus` — Dictionary `<int upgradeType, CarUpgradeStatus>` |
| `+0x44` | `NitrousLengthPowerRatio` |
| `+0x48` | `AppliedColourIndex` |
| `+0x7c` | `MoneySpentOnUpgrades` (int) |
| `+0x80` | `NumUpgradesBought` (int) |
| `+0x90` | `BaseNitrousData` |
| `+0xa0` | `CurrentTier` |
| `+0xa4` | `CurrentPPIndex` |
| `+0xb0` | `EliteCar` (bool; `IsProCarOwned` reads this) |
| `+0xb1` | `SportsUpgrade` (bool) |

### Upgrades
`CarUpgradeStatus` (type 2951): `+0x10 levelOwned` (uint8), `+0x11 levelFitted` (uint8), `+0x12 evoOwned` (uint8).
`CarUpgradeSetup` (type 2952): `+0x10 CarDBKey`, `+0x18 UpgradeStatus` (Dictionary `<int, CarUpgradeStatus>`), `+0x3c IsFettled`, `+0x3d EngineConsumableActive`, `+0x3e TyreConsumableActive`, `+0x3f NitrousConsumableActive`, `+0x40 ModifiedCarMass`.
`CarUpgradeData` (type 2950): `+0x1c NitrousTime`, `+0x28 NitrousHPBoost`, `+0x2c IsNitrousContinuous`, `+0x30 ExtraRPMAvailable`, `+0x48 DragCoeffDifference`, `+0x4c WeightDifference`, `+0x50 GripDifference`, `+0x54 GearShiftTimeDifference`, `+0x58 UpgradeType`, `+0x5c UpgradeLevel`.
Max upgrade level is **5**, initialized by `CarUpgradeData..cctor` (`0x83a10c`) which writes byte 5 to the class static field at `static_fields+0x10`. `CarUpgradeStatus.Convert` (`0x83ae20`) clamps level to `0..5`.
`CarUpgrades.ValidUpgrades` (`0xaaf754`) returns static list of upgrade type IDs (built in `0xaaf8f4`, 7 entries 0..6); upgrade loops iterate this list.

### Super Nitrous / Account
**Super Nitrous count is NOT a PlayerProfileData field.** It lives in the online `Account` object:
| Type / Offset | Field |
|---|---|
| `Account` (type 3632) `+0x5c` / `+0x60` / **`+0x64`** / `+0x68` | `Gold` / `Cash` / **`SuperNitrous` (int32)** / `RaceCrew` |
| `UserManager` (type 3646) `+0x48` | `currentAccount` (`Account*`) |
| `CSRProduct` (type 3693) `+0x2c` | `NumSuperNitros` (IAP product grant amount) |
| `PlayerProfileData +0xf4` | `BoostNitrousUsed` (used count) |
| `Engine` (type 2752) `+0x80` / `+0x84` | `SuperNitrousAvailable` (bool) / `SuperNitrousFactor` (float) |
| `NitrousData` (type 2769) `+0x10/+0x14` | normal `Duration` / `HorsePowerIncrease` |
| `NitrousData +0x1c/+0x20/+0x24` | `SuperNitrousDuration` / `SuperNitrousHorsePowerIncrease` / `SuperNitrousExtraTyreGrip` |
| `Wheels +0x38` | `SuperNitrousExtraGripAvailable` (bool) |

---

## 2. Function behavior summaries

### Fuel
- `PlayerProfile.GetFuel` **`0x616224`**: checks `UserManager.get_Instance()/currentAccount` etc (returns 0 if profile absent), then loads `ProfileData` and returns `*(int32*)(ProfileData + 0xb8)` (`FuelPips`). Actual load is at `0x6162dc: ldr w0,[x19,#0xb8]`.
- `PlayerProfile.SpendFuel(this, amount)` **`0x616114`**: checks profile; if `FuelPips - amount <= -1` (i.e. `amount > FuelPips`) returns 0; else `FuelPips -= amount` and returns 1. Only caller: `FuelManager.SpendFuel` `0x8288dc` (`bl` at `0x828934`).
- `PlayerProfile.AddFuel(this, amount)` **`0x615b60`**: gets `FuelData.MaxAllowedFuel` (from `GameDatabase` -> `CurrenciesConfiguration.Fuel + 0x20`), clamps `amount` to `max - FuelPips`, adds to `+0xb8`, calls `EnableFuelAdPrompt` for pips. Not needed for infinite fuel.
- `PlayerProfile.FuelTankIsFull` **`0x617c00`**: `return GetFuel() == FuelManager.CurrentMaxFuel();` (`bl 0x616224`, `bl 0x8286fc`).
- `FuelManager.CurrentMaxFuel` **`0x8286fc`**: if `ProfileData.HasUpgradedFuelTank (+0x548)` then returns `IAPDatabase.UpgradedGasTankSize` (`0x5e86ec` via `GameDatabase.get_IAPs`), else returns `CurrenciesConfiguration.Fuel.FuelTankSize` (`FuelData+0x1c`).
- `FuelManager.FillTank` **`0x82866c`**: computes `CurrentMaxFuel() - GetFuel()` and calls `FuelManager.AddFuel` -> `PlayerProfile.AddFuel`.
- `FuelManager.SpendFuel` **`0x8288dc`**: calls `PlayerProfile.SpendFuel`; on success emits events and if `GetFuel() == CurrentMaxFuel() - amount` calls `SetFuelAutoReplenishTimestampToNow` (`0x615f30`).
- `FuelManager.UpdateAutoReplenish` **`0x828338`**, `IsWaitingToReplenish` **`0x828a20`**: use `GetFuel`, `GetFuel`/Max comparisons.
- `UnlimitedFuelManager.IsActive` **`0x6a95dc`**: `GetTimeRemaining() > TimeSpan.Zero`; `TimeRemaining` **`0x6a965c`** uses `ProfileData.UnlimitedFuel` (+0x398/+0x3a8) and server/CSR time. `GiveMinutes` **`0x6a99b4`**, `Apply` **`0x6a9918`**, `SetExpireTime` **`0x6a9db8`**.

### Cars
- `PlayerProfile.GetOwnedCar(this, carID)` **`0x617c4c`**: allocates an anon-storey predicate with `carID` at `+0x10` and calls `List.Find` (`sub_10adde0`) on `ProfileData.CarsOwned (+0x2a8)` using the element's `CarDBKey` (field `+0x10`). Returns `CarGarageInstance*` or null.
- `PlayerProfile.IsCarOwned(input)` **`0x617d58`**: `GetOwnedCar(this, carID) != 0` (tiny wrapper).
- `PlayerProfile.GetCarFromID` **`0x617b28`**: same List.Find logic (duplicate path).
- `PlayerProfile.GetCurrentCar` **`0x60cf78`**: List.Find on `CarsOwned` for `ProfileData.CurrentlySelectedCarDBKey (+0x2a0)`; if not found constructs a new `CarGarageInstance` (`CarGarageInstance..ctor` `0x73b9cc`, `SetupNewGarageInstance` `0x73ba3c`) and returns it (not added to list). Returns non-null when profile is valid.
- `PlayerProfile.IsCarNew` **`0x617d74`**: `ProfileData.NewCars (+0x2b8)` List.Contains. `IsProCarOwned` **`0x617d2c`**: `GetOwnedCar != null && car->EliteCar (+0xb0) != 0`.
- `PlayerProfile.GiveInitialCar` **`0x617774`**: if `CarsOwned` empty, sets selected key to default car, constructs `CarGarageInstance` and adds it.
- `PlayerProfile.GiveCar(this, carID, colourOrA2, skipOrA3)` **`0x618ba0`**:
  - if `!ProfileData.HasBoughtFirstCar (+0x224)` : `List.Clear(CarsOwned)`, set `CurrentlySelectedCarDBKey +0x2a0` to first default car key, set `HasBoughtFirstCar=1`.
  - if currently selected key equals default key, set selected = `carID`.
  - if `(a3 & 1) != 0` **returns early** (does not add).
  - otherwise creates `CarGarageInstance` (`0x73b9cc`), sets its key (`0x73ba3c`), sets `+0x48 = a2`, adds to `CarsOwned` (`sub_10ad4d8`), refreshes `this->mCurrentCarUpgradeSetup (+0x38) = GetUpgradeSetupForCar(GetCurrentCar(this))`, adds `carID` to `NewCars (+0x2b8)`, sets `LastAcquiredCar (+0x40) = carID`.
  - ABI: `x0=PlayerProfile*`, `x1=Il2CppString* carID`, `w2=colour/param`, `w3=bool` (**pass 0 to actually add the car**).
- `PlayerProfile.CanBuyCar(...)` **`0x6185a0`**: returns 0 = affordable/not owned, 1 = already owned, 2 = not enough cash (action 1), 3 = not enough gold (action 2), 6 = blocked (restriction/type). Checks affordability by calling `GetCurrentCash` `0x614f18` / `GetCurrentGold` `0x614de4` against car prices.
- `PlayerProfile.OrderCar(this, CarInfo* a1, carKey a2, ... a3, buyAction w4)` **`0x61879c`**: reads cash price via `CarInfo.get_BuyPrice 0x73f9e8`, gold price via `CarInfo.get_GoldPrice 0x73fa88`; records `LastBoughtCarRacesEntered`; if `w4==1` calls `PlayerProfile.SpendCash 0x60dd08` at `0x618854`; if `w4==2` calls `SpendGold 0x60ddb4` at `0x618864`.
- `PlayerProfile.DeliverCarNow` **`0x618f44`**: checks gold cost and calls `SpendGold` for instant delivery (used by `DeliverNow.doDeliverCar 0x5c7f1c`).
- `ShowroomScreen.onConfirmBuy` **`0x6e961c`**: calls `OrderCar` (at `0x6e9830`), then later `GiveCar` at `0x6e9de8`/other delivery path; `ShowroomScreen.OnBuyButton 0x6e85b8` calls `CanBuyCar` at `0x6e88b0`.
- `CarDatabase.GetAllCars(CarDatabase*)` **`0x684524`** returns a new `List<CarInfo>` copy of `CarDatabase.CarsInDatabase` (field `+0x28`); `CarDatabase.GetAllCars(CarDatabase*, tier)` **`0x68d774`** filters a list. `CarDatabase.Instance` is static field offset 0 of type 2934. `CarInfo.Key` is at `+0x18`.

### Upgrades
- `PlayerProfile.GetCurrentCarUpgradeSetup` **`0x618470`**: `return this->mCurrentCarUpgradeSetup (this+0x38)` (exactly 2 instructions, `001c40f9 c0035fd6`).
- `PlayerProfile.UpdateCurrentCarSetup` **`0x611fa4`**: `car=GetCurrentCar(this); this->+0x38 = GetUpgradeSetupForCar(car)` (disasm: `bl 0x60cf78; mov x1,x0; bl 0x618124; str x0,[x19,#0x38]`).
- `PlayerProfile.FillInUpgradeSetup` **`0x618100`**: `this->+0x38 = GetUpgradeSetupForCar(GetCurrentCar(this))`.
- `PlayerProfile.SetCurrentlySelectedCarDBKey` **`0x611f58`**: sets `ProfileData+0x2a0 = key`, then `this->+0x38 = GetUpgradeSetupForCar(GetCurrentCar(this))`.
- `PlayerProfile.GetUpgradeSetupForCar` **`0x618124`**: takes a `CarGarageInstance*` (observed ABI: real argument is in `x1` in call sites, `x0` also holds car because caller just returned it; old static-dummy ABI); creates a new `CarUpgradeSetup` via ctor `0x83a718`, sets `CarDBKey = car->CarDBKey (+0x10)`, creates default `CarUpgradeStatus` entries for all `CarUpgrades.ValidUpgrades` via `SetDefaultUpgradeStatus 0x83a790`, then copies `levelFitted (+0x11)` and `levelOwned (+0x10)` from the car's `UpgradeStatus` dictionary into the setup's dictionary.
- `PlayerProfile.GetUpgradeLevelOwned(this, type)` **`0x618478`** / `GetUpgradeLevelFitted` **`0x61850c`**: read `GetCurrentCar()->UpgradeStatus (+0x18)` dictionary entry for `type`, return byte at `+0x10` / `+0x11` respectively.
- `PlayerProfile.SetUpgradeLevelFitted(this, type, level)` **`0x617f80`** / `SetUpgradeLevelOwned` **`0x618040`**: get current car dictionary status (`sub_ff1b7c`), clamp level via `CarUpgradeStatus.Convert 0x83ae20`, write byte at `status+0x11` / `+0x10`, then refresh `this+0x38 = GetUpgradeSetupForCar(GetCurrentCar(this))`.
- `PlayerProfile.GiveUpgrade(this, carID, upgradeType)` **`0x61aa60`**: List.Find car in `CarsOwned`, get status from car->UpgradeStatus (+0x18) for upgradeType, **increment `levelOwned (+0x10)` by 1**, return 1. (Does not fit it.)
- `PlayerProfile.CanBuyUpgrade(profile, upgradeType?, cost?, goldCost?, action)` **`0x6191d0`**: returns 0/1 based on action: action 1/3 compare `GetCurrentCash < a2`; action 2/3 compare `GetCurrentGold < a3`; action 4 (free upgrade) returns 1. Called from `TuningScreen.OnBlueBuyButton` at `0x69ff3c`.
- `PlayerProfile.OrderUpgrade(this, a1, action w2, a3, a4)` **`0x61925c`**:
  - action 1/3: `SpendCash(this,a3)` (`bl 0x60dd08` at `0x6192a8`), then `car->MoneySpentOnUpgrades (+0x7c) += a3`; if action 3 also `SpendGold(this,a4)`.
  - action 2: `SpendGold(this,a4)` (`bl 0x60ddb4` at `0x6192fc`).
  - action 4: `SubtractFreeUpgrade(this)` (`0x615a6c`, decrements `ProfileData.FreeUpgradesLeft +0xd8`).
  - then `car->NumUpgradesBought (+0x80) += 1`, sets `ProfileData.HasBoughtFirstUpgrade (+0x225)=1`, returns 1. **Does not itself set upgrade levels.**
- `TuningScreen.FitCurrentUpgradeLevelInProfileAndRefreshUI` **`0x6a0610`/`0x6a09cc`**: reads desired level (`sub_896d70`), calls `PlayerProfile.SetUpgradeLevelFitted(this, type, level)` (`bl 0x617f80` at `0x6a0b0c` / `0x6a0b28` inside 0x6a09cc), updates `a0->field_0x1a4 = currentCar->CurrentPPIndex (+0xa4)`, refreshes UI.
- `TuningScreen.PurchaseUpgradeInProfile` **`0x6a0f88`**: computes cash/gold cost via `TuningScreen.GetCashPrice 0x69dbc8` / `GetGoldPrice 0x69dc8c` -> `CarUpgradeData.get_CostInCash 0x838d80` / `get_GoldPrice 0x838e20`; calls `OrderUpgrade 0x61925c` (`bl` at `0x6a1140`); for normal upgrades (`else` branch) calls `PlayerProfile.GiveUpgrade 0x61aa60` (`bl` at `0x6a123c`) incrementing levelOwned and then `FitCurrentUpgradeLevelInProfileAndRefreshUI` (`bl 0x6a09cc` at `0x6a1488`); for import parts goes through delivery flow (`DeliverUpgradeNow 0x619110`, `GetUpgradeDeliveryCost 0x618ff4`, `sub_120e920/120dc80` delivery queue).
- `CarGarageInstance.SetAndApplyUpgradeLevelToAllUpgrades(car, level)` **`0x73ca3c`**: clamps `level` via `Convert 0x83ae20` (0..5), gets car->UpgradeStatus dictionary (`+0x18`), iterates all values and sets **`status->levelOwned (+0x10)` and `status->levelFitted (+0x11)` = clamped level**. Does not set `evoOwned (+0x12)`. ABI verified: `x0=CarGarageInstance*`, `w1=level` (`mov w20,w1` at `0x73ca5c`).
- `CarUpgradeSetup.SetFullyUpgraded(setup)` **`0x83aa44`**: iterates `CarUpgrades.ValidUpgrades`, for each status in setup->UpgradeStatus (`+0x18`) sets **`levelFitted (+0x11) = 5`** (reads static byte 5 from `CarUpgradeData` cctor result). Does not set `levelOwned`.
- `CarUpgradeSetup.IsFullyUpgraded` **`0x83c07c`**: computes all statuses check (uses `CarUpgradeSetup.<IsFullyUpgraded>m__0 0x83c164`).
- `CarPhysicsSetupCreator.ApplyCarUpgrades(Creator*, CarUpgradeSetup*)` **`0x74a03c`**: iterates `ValidUpgrades` and calls `ApplyDeltaCarUpgrade`/`sub_74a1d4` using **`*(byte*)(status+0x11)` = levelFitted**. So race physics uses `levelFitted` from the `CarUpgradeSetup`.
- `CarUpgradeData.get_CostInCash` **`0x838d80`** calls `CurrenciesDatabase.CostInCash` (`sub_873aac` via `GameDatabase.get_CurrenciesDatabase`); `get_GoldPrice` **`0x838e20`** calls `sub_873af4`. Both take `this x0` and return uint32 cost in `w0`.
- `CarInfo.get_BuyPrice` **`0x73f9e8`** and `get_GoldPrice` **`0x73fa88`**: return car cash/gold price in `w0`.

### Super Nitrous
- `CSRProduct.get_NumSuperNitros` **`0x5b6440`** / `set_NumSuperNitros` **`0x5b6448`**: field at `CSRProduct+0x2c` (int). `UserManager.UpdateUserAccountFromPurchaseResult` **`0x6af554`** adds `CSRProduct.NumSuperNitros` to `Account.SuperNitrous (+0x64)` at `0x6af670` (+ also gold/cash/racecrew). `ProductManager.InAppPurchasesReady` **`0x63b998`** populates CSRProduct fields from IAP database.
- `UserManager.get_currentAccount` **`0x6abf78`**: `ldr x0,[x0,#0x48]; ret` (instance `UserManager*` in `x0`, returns `Account*` in `x0`). `get_Instance` `0x6abe9c`.
- `BoostNitrous.HaveBoostNitrous()` **`0x67341c`** (static no args): `profile = PlayerProfileManager.ActiveProfile; account = UserManager.Instance.currentAccount; return profile.BoostNitrousUsed (+0xf4) < account.SuperNitrous (+0x64);`
  - Callers: `HighStakesChallengeScreen.OnActivate/Update/OnBlueButton` (`0x5d9af0`, `0x5d9c7c`, `0x5d9cb4`, `0x5d9e2c`), `RaceCar.Initialise` (`0x647f28`), `ShopScreen.Update` (`0x72ab40`), `RaceStateRace.RaceComplete` (`0x7d9c44`), `RaceStateSetup.HumanSetupForRace` (`0x7dcfe0`).
- `BoostNitrous.TryGetBossChallenge` **`0x673890`**: iterates boss challenge events; uses `Account.SuperNitrous` and `profile.BoostNitrousUsed`; when used >= count resets used to count and marks event state (`sub_611204` setter at `0x673ae4`, `sub_61168c`), otherwise returns matching event ID. **This directly reads account count**, so patching only `HaveBoostNitrous` may not suffice for HighStakes UI when count is 0.
- `BoostNitrous.DoRaceReward` **`0x674278`**: before awarding, if `BoostNitrousUsed < Account.SuperNitrous` then increments `BoostNitrousUsed` via setter `0x611204` (`bl` at `0x6743d8` / `0x674408`); also handles boss car reward (`AwardBossCar 0x673c70`) and `WTBoostNitrous` status (`0x913540`). **This is where super nitrous is consumed** (once per eligible race reward, not per frame).
- `RaceCar.Initialise` **`0x647d84`**: at `0x647f28` calls `HaveBoostNitrous`; if true and current event passes `sub_8a13b4` (super-nitrous eligible), calls `CarPhysicsSetupCreator.ApplySuperNitrous` **`0x749f88`** with factor `1.0f` if the `a6` flag is set (else 0.0, and `ApplySuperNitrous` returns early for factor 0).
- `CarPhysicsSetupCreator.ApplySuperNitrous(float factor, Creator*, ...)` **`0x749f88`**: if factor == 0 returns; else sets `Engine.SuperNitrousAvailable (+0x80) = 1` (`0x5d3d1c`), `Engine.SuperNitrousFactor (+0x84) = factor` (`0x5d3d30`), and `Wheels.SuperNitrousExtraGripAvailable (+0x38) = 1` (`0x906dec`).
- `Engine.ResetSuperNitrous` **`0x5d3f48`** (called from `Engine.ResetEngine 0x5d3e64` at `0x5d3f2c`): if `SuperNitrousAvailable (+0x80)` true, uses `NitrousData.SuperNitrousDuration (+0x1c)` and `SuperNitrousHorsePowerIncrease (+0x20)` multiplied by `SuperNitrousFactor (+0x84)` to override `Engine.NitrousTimeLeft (+0x4c)` / `NitrousHorsePowerIncrease (+0x58)` / `NitrousTimeLeftAtStart (+0x54)`. `Engine.get_SuperNitrousAvailable 0x5d3d14` is read in `CarPhysics.CalculateWeightTransfer` (`0x748ae8`) and `RaceHUDController.Update` (`0x8b26f4`).
- `ShopScreen.OnJustBoughtSuperNitro` **`0x72cb40`** sets `GameStateFacade.canOfferSuperNitrous` static byte = 1; `ShopScreen.OnBuySuperNitrous` **`0x72cddc`** checks `ShopScreen._superNitroProduct (+0x2c)` and calls `ShopScreen.MakePurchase 0x72a9f0` or `DisplayErrorPopup 0x72ce20`. `GameStateFacade.get/set_CanOfferSuperNitrous` `0x7ebd1c/0x7ebd24` (`+0x10` bool).
- `PlayerProfile.get/set_BoostNitrousUsed` **`0x611230`/`0x611204`** access `ProfileData+0xf4`.

---

## 3. Ranked hook / patch plan

Notes for hook entries:
- For toggleable hooks, overwrite **4 bytes at function entry** with an ARM64 `b <cave>` (`0x14000000 | ((cave-entry)>>2)`), put the trampoline (original overwritten bytes + `b entry+4`) and logic in an executable code cave **within ±128 MB** (in-module cave or injected code mapped near libil2cpp). For simple always-on patches, exact replacements below are given.
- Preserve callee-saved registers (`x19-x28`, `x29`, `x30`) and 16-byte SP alignment in caves. Call original/trampoline with `bl` and restore `x0` result.
- Original first 16 bytes are listed for relocation/trampoline setup.
- Direct static patch encodings:
  - `mov w0,#1 ; ret` = `20008052 c0035fd6` (bytes `20 00 80 52 c0 03 5f d6`)
  - `mov w0,#0 ; ret` = `00008052 c0035fd6`
  - `nop` = `1f2003d5`

### A. Fuel (highest confidence, lowest risk)

| Rank | Site | Original bytes (first 16) | Proposal | ABI / behavior |
|---:|---|---|---|---|
| 1 | `PlayerProfile.SpendFuel` **`0x616114`** | `f657bda9 f44f01a9 fd7b02a9 fd830091` | Static patch `20008052 c0035fd6` (or hook: toggle on => return 1; off => run original trampoline) | `x0=PlayerProfile*`, `w1=amount`, returns bool `w0`. Returning 1 without touching `ProfileData+0xb8` means races always start/restart; `FuelManager.SpendFuel` success path runs normally. Fuel amount never decreases. |
| 2 | `PlayerProfile.GetFuel` **`0x616224`** late hook at **`0x6162dc`** | at `0x6162dc`: `60ba40b9` (`ldr w0,[x19,#0xb8]`), next `0x6162e0: 02000014` (`b 0x6162e8`) | Replace 4 bytes at `0x6162dc` with `b <cave>`. Cave: if toggle on: `bl 0x8286fc` (`FuelManager.CurrentMaxFuel`), `b 0x6162e8`; if off: `ldr w0,[x19,#0xb8]`, `b 0x6162e8`. | At that point original checks already passed: `x19 = ProfileData*`; return value `w0` is fuel int. Calls `CurrentMaxFuel`, which ignores incoming `x0` and reads profile/config; safe after profile load. This makes UI pips and `FuelTankIsFull` see always-full fuel; pair with #1 so spends are also accepted. |
| 3 | `PlayerProfile.FuelTankIsFull` **`0x617c00`** | `f44fbea9 fd7b01a9 fd430091 86f9ff97` | Optional static patch `20008052 c0035fd6` (or rely on #2, which makes comparison true) | `x0=PlayerProfile*` -> bool `w0`. Only external caller found is `WorkshopFacebookFuelCondition.EvaluateHardcodedConditions` (`0x90d898`). |
| 4 | `UnlimitedFuelManager.IsActive` **`0x6a95dc`** | `f44fbea9 fd7b01a9 fd430091 b39500b0` | Alternative/optional static patch `20008052 c0035fd6` | Static no-arg predicate -> bool `w0`. Callers include `FuelManager.UpdateAutoReplenish` (0x8283a0), `FuelNavBarUI`, `PrizeOMaticRewardsManager.CanWinFuelPips`, conditions. May make UI expect `TimeRemaining` (still computed by `0x6a965c`, can be zero/negative) — prefer #1+#2. |

Fuel cave note for #2: `GetFuel` frame is already set up; `0x6162e8` is its epilogue restoring `x29/x30/x20/x19`. Cave must save `x30` before `bl` if using `bl`, but epilogue restores original `x30` from stack, so simply `bl 0x8286fc; b 0x6162e8` works as long as `x19` is untouched. If cave is outside ±128 MB use literal `blr`.

### B. Car upgrades (highest-value route: max fitted+owned; free purchases optional)

| Rank | Site | Original bytes (first 16) | Proposal | ABI / behavior |
|---:|---|---|---|---|
| 1 | `PlayerProfile.GetCurrentCar` **`0x60cf78`** (hook) + optional `CarGarageInstance.SetAndApplyUpgradeLevelToAllUpgrades` **`0x73ca3c`** (call target) | `f657bda9 f44f01a9 fd7b02a9 fd830091` | Hook entry with `b <cave>` (trampoline executes copied first instruction then `b 0x60cf7c`). Cave: save `this/caller`; call original; if toggle and `x0 != 0`: save returned car, call `0x73ca3c(car, w1=5)`, restore `x0=car`; return. | `GetCurrentCar(this x0) -> CarGarageInstance* x0`. Calling `SetAndApplyUpgradeLevelToAllUpgrades` sets every `CarUpgradeStatus` in the current car's dict to `levelOwned=5, levelFitted=5`. Because `GetUpgradeSetupForCar` is always called after `GetCurrentCar` in `UpdateCurrentCarSetup`/`set_CurrentlySelectedCarDBKey`/`GiveCar`, the cached setup copies 5/5, and `GetUpgradeLevelOwned/Fitted` read 5. Persists in profile save. `x1=5` is max (verified in `CarUpgradeData..cctor 0x83a10c`). |
| 2 | `CarUpgradeSetup.SetFullyUpgraded` **`0x83aa44`** call from hook on `PlayerProfile.GetCurrentCarUpgradeSetup` **`0x618470`** | `0x618470`: `001c40f9 c0035fd6` (`ldr x0,[x0,#0x38]; ret`), next function begins `0x618478` | Patch only 4 bytes at `0x618470` with `b <cave>` (do **not** overwrite 8+ bytes: next function starts at `+8`). Cave: `ldr x0,[x0,#0x38]`; `cbz x0,done`; save `x0`/`x30`; `bl 0x83aa44` with `x0=setup`; restore `x0=setup`; ret. | `x0=PlayerProfile*` -> returns `CarUpgradeSetup*`; `SetFullyUpgraded(setup x0)` sets all statuses in setup->UpgradeStatus (+0x18) to `levelFitted=5`. Cheap, no allocation; guarantees TuningScreen/CarStatsCalculator/RaceEventInfo see max fitted even if cached setup was built before #1 or for cars not fetched via GetCurrentCar. Pair with #1 for owned+fitted consistency. |
| 3 | `CarUpgradeData.get_CostInCash` **`0x838d80`** and `CarUpgradeData.get_GoldPrice` **`0x838e20`** | both `f44fbea9 fd7b01a9 fd430091 348900f0` | Static patch each: `00008052 c0035fd6` (`mov w0,#0; ret`). Or hook with toggle. | `x0=CarUpgradeData*`, returns uint32 cost in `w0`. Makes all upgrade cash/gold prices 0, so `TuningScreen.GetCashPrice/GetGoldPrice` return 0, `CanBuyUpgrade` affordability passes (`GetCurrentCash >= 0`), `OrderUpgrade` calls `SpendCash/SpendGold(...,0)` which are no-ops (`if (1 <= amount)`), so upgrades are granted/fitted through normal flow without changing cash/gold balances. Downside: UI displays 0 prices (may look odd / affect `GetExpressModeUpgradeGoldCost`). |
| 4 | `PlayerProfile.OrderUpgrade` **`0x61925c`** spend sites: `0x6192a8` and `0x6192fc`, plus `PlayerProfile.CanBuyUpgrade` **`0x6191d0`** | `0x6192a8`: `97ffd298` (`bl 0x60dd08 SpendCash`); `0x6192fc`: `97ffd2ae` (`bl 0x60ddb4 SpendGold`); `CanBuyUpgrade` entry: `f657bda9 f44f01a9 fd7b02a9 fd830091` | Patch both `bl` instructions to `nop` (`1f2003d5`); patch `CanBuyUpgrade` (or hook it) to return 1 (`20008052 c0035fd6`) if you want free upgrades while keeping original displayed prices. | `OrderUpgrade`: `x0=this`, `w2=action`, `w3=cash`, `w4=gold`; nop'ing the SpendCash/SpendGold calls preserves cash/gold balances while still incrementing car metrics and returning success. `CanBuyUpgrade` returns bool `w0`, called at `0x69ff3c` in `TuningScreen.OnBlueBuyButton`; forcing 1 bypasses insufficient cash/gold. Note: TuningScreen UI button state may also directly compare cost vs wallets; if it still disables the button, use #3 instead or additionally zero costs. |

### C. Owned cars

| Rank | Site | Original bytes (first 16) | Proposal | ABI / behavior |
|---:|---|---|---|---|
| 1 | `PlayerProfile.GetOwnedCar` **`0x617c4c`** (hook) calling `PlayerProfile.GiveCar` **`0x618ba0`** | `f657bda9 f44f01a9 fd7b02a9 fd830091` | Hook entry with `b <cave>`; trampoline copies first instruction and branches to `0x617c50`. Cave: save `this` (`x0`) and `carID` (`x1`); call trampoline; if `x0 != 0` return it; else call `0x618ba0(this, carID, w2=0, w3=0)`; then call trampoline again with saved `this,carID`; return result. | `GetOwnedCar(x0=PlayerProfile*, x1=Il2CppString* carID) -> CarGarageInstance* x0`. Any car ID looked up via `IsCarOwned`/`GetOwnedCar` is auto-created in `CarsOwned` (persisted) and then returned, making all cars owned as they are queried. Pass `w3=0` to GiveCar (with `a3=1` GiveCar returns early without adding). Side effects: sets `HasBoughtFirstCar`, adds key to `NewCars`, may update `CurrentlySelectedCarDBKey` to default/carID per GiveCar logic. Risk: modifying `CarsOwned` during UI iteration; test per screen. |
| 2 | Batch unlock helper (mod-menu action) | n/a | Obtain `CarDatabase.Instance` (static field offset 0 of type 2934), iterate `CarDatabase.CarsInDatabase` (instance `+0x28`, `List<CarInfo>`; or call `CarDatabase.GetAllCars 0x684524` which returns a copy), for each `CarInfo.Key` (`+0x18` string) if `!IsCarOwned(profile,key)` call `GiveCar(profile,key,0,0)`. Run on Unity main thread. | Safest full "unlock all cars": fills `CarsOwned` with real `CarGarageInstance` objects for every car in DB. Use list APIs (`List<T>` get_Count/get_Item or fields `_items`/`_size`) rather than hardcoding generic layout if possible. Profile is `PlayerProfileManager.get_ActiveProfile(PlayerProfileManager.get_Instance())`; `0x854be4`/`0x854c88`. |
| 3 | Free car purchase: `PlayerProfile.CanBuyCar` **`0x6185a0`** branches `0x6186d0`, `0x6186f0`; `PlayerProfile.OrderCar` **`0x61879c`** spend sites `0x618854`,`0x618864` | `0x6186d0`: `6a000054` (`b.ge 0x6186dc`); `0x6186f0`: `6a000054` (`b.ge 0x6186fc`); `0x618854`: `97ffd52d` (`bl SpendCash`); `0x618864`: `97ffd554` (`bl SpendGold`) | Replace both `0x6186d0`/`0x6186f0` with unconditional `b +0xc` (`03000014`) so affordability checks always pass; replace spend `bl`s at `0x618854`/`0x618864` with `nop` (`1f2003d5`). | Makes `CanBuyCar` never return 2/3 for insufficient cash/gold and `OrderCar` never deduct balances, while preserving normal price display and `ShowroomScreen.onConfirmBuy` -> `GiveCar` flow. Pair with `DeliverCarNow`/`DeliverUpgradeNow` cost handling if instant delivery requires gold (those check `GetCurrentGold - cost >= 0`; could also patch `SpendGold` site there or nop; delivery wait still exists unless choose immediate branch). |
| 4 | Car price getters: `CarInfo.get_BuyPrice` **`0x73f9e8`**, `CarInfo.get_GoldPrice` **`0x73fa88`** | both `f44fbea9 fd7b01a9 fd430091 f49000f0` | Static patch each `00008052 c0035fd6` (return 0) | Simpler free-car patch (prices displayed as 0, affordability passes, Balance untouched via `SpendCash/SpendGold(0)`). Risk: `ShowroomScreen.CurrentlySelectedCarIsGoldOnly` (`0x6ea724`, calls `get_BuyPrice` at `0x6ea7b4`) may misclassify cash cars as gold-only when BuyPrice==0; test. Prefer #3 or #1/#2. |
| 5 | `PlayerProfile.IsCarOwned` **`0x617d58`** | `fd7bbfa9 fd030091 bbffff97 1f0000f1` | Not recommended alone: static `mov w0,#1; ret` (`20008052 c0035fd6`) | Would report all cars owned to UI, but `CarsOwned` remains empty so `GetCurrentCar`/garage selection/physics may construct temp car and events may still filter. Use with batch grant (#2) only if you also want to hide ownership checks for special cars. |

### D. Super Nitrous (full "unlimited + count" plan)

| Rank | Site | Original bytes (first 16) | Proposal | ABI / behavior |
|---:|---|---|---|---|
| 1 | `BoostNitrous.HaveBoostNitrous` **`0x67341c`** | `f44fbea9 fd7b01a9 fd430091 e0031faa` | Static patch `20008052 c0035fd6` (`mov w0,#1; ret`) or toggle hook. | Static no-arg predicate returns bool `w0`. Forces `profile.BoostNitrousUsed < account.SuperNitrous` check true everywhere: `RaceCar.Initialise 0x647f28` applies super nitrous (when event supports and `a6` flag true), HighStakesChallengeScreen/ShopScreen/RaceState see it available. Consumption in `DoRaceReward` may still increment `BoostNitrousUsed`, but this check ignores it. |
| 2 | `UserManager.get_currentAccount` **`0x6abf78`** | `002440f9 c0035fd6 012400f9 c0035fd6` (next function `set_currentAccount` starts at `+8`) | Patch **only 4 bytes** at `0x6abf78` with `b <cave>`. Cave: `ldr x0,[x0,#0x48]`; `cbz x0, ret`; write configurable `w8` count to `[x0,#0x64]` (`str w8,[x0,#0x64]`); ret. Toggle off => just ldr/ret. | `x0=UserManager*` -> returns `Account*` in `x0`. Sets `Account.SuperNitrous` (`+0x64`, adjacent to Cash +0x60 and Gold +0x5c — **do not touch those**) to desired count (e.g., 99) on every account fetch. Needed because `BoostNitrous.TryGetBossChallenge 0x673890` and `DoRaceReward 0x674278` read `Account.SuperNitrous` directly; `HaveBoostNitrous` alone won't help if count is 0 in HighStakes UI. For "unlimited", either set count high (99) and/or combine with #1. For "add N" one-time, compare current value / use a static flag or set `max(current,N)` inside cave. |
| 3 | `PlayerProfile.get_BoostNitrousUsed` **`0x611230`** (optional) | `f44fbea9 fd7b01a9 fd430091 130c40f9` | Optional static patch `00008052 c0035fd6` (return 0) | `x0=PlayerProfile*` -> int `w0`; returns 0 used count. Only useful together with a positive `Account.SuperNitrous` (see #2); `HaveBoostNitrous` compares it. Does not change saved `+0xf4`. |
| 4 | `BoostNitrous.DoRaceReward` **`0x674278`** (optional no-consumption) | `f85fbca9 f65701a9 f44f02a9 fd7b03a9` | Hook/patch the `set_BoostNitrousUsed` call (`bl 0x611204` at `0x674408`, and increment path at `0x6743d8`) to no-op if you want saved `BoostNitrousUsed` never increase. | Same effect as #1 for eligibility; #1 is simpler and also covers direct checks. Useful if other UI reads `BoostNitrousUsed` count. |
| 5 | `CarPhysicsSetupCreator.ApplySuperNitrous` **`0x749f88`** (optional force-on) | `?` (entry begins `d10043d6...`; not needed unless event check fails) | Not recommended unless trying to force super nitrous in non-eligible events; `RaceCar.Initialise` already gates on `sub_8a13b4(event)` and `a6` flag. | `x0=float factor` (passed in s0? verified call `sub_749f88(v1,v13,0)` where v1=0x3f800000 = 1.0f), `x1=CarPhysicsSetupCreator*`. Sets engine/wheels fields. |

---

## 4. Risky / unknown items

1. **GetOwnedCar auto-grant (#C1) has profile side effects**: `GiveCar` sets `HasBoughtFirstCar`, may overwrite `CurrentlySelectedCarDBKey` when equal to default, adds to `NewCars`, sets `LastAcquiredCar`, and refreshes `mCurrentCarUpgradeSetup`. Calling it during a `List` enumeration/UI refresh could cause collection-modified issues or auto-select behavior. Safer for a mod-menu toggle: batch-grant all cars on main thread from `CarDatabase.CarsInDatabase` (#C2), and leave `GetOwnedCar` unpatched.
2. **Free car/upgrade price-zero patches** change UI-visible prices and may affect business logic that branches on price (e.g., `ShowroomScreen.CurrentlySelectedCarIsGoldOnly` checks `get_BuyPrice`; express upgrade gold cost uses `get_GoldPrice`; `AgentCarDealFreeUpgrades` calculations use these). Prefer targeted nop of spend calls (#C3/#B4) when UI behavior matters.
3. **Upgrade max hook via `GetCurrentCar`**: called very frequently (~100 call sites including UI/race/achievements). Each call will run a dictionary iteration (`SetAndApplyUpgradeLevelToAllUpgrades`) when toggle is on; watch performance and re-entrancy. It writes `levelOwned=5`/`levelFitted=5` to the current car's `UpgradeStatus` dictionary; `evoOwned (+0x12)` is not touched, so Evo/sports/elite upgrade systems or import-part delivery logic may behave unexpectedly. Cars are maxed lazily when they become current/selected, not all owned cars at once. Also `GetCurrentCar` may return a newly constructed temp `CarGarageInstance` not in `CarsOwned` if lookup fails; maxing its dict is harmless but not persistent.
4. **UpdateCurrentCarSetup / cached setup**: `GetCurrentCarUpgradeSetup` returns the cached setup pointer (`this+0x38`). If you only hook `GetCurrentCar`, a setup already cached before maxing may remain low until rebuilt; hence pair with #B2 (`SetFullyUpgraded` in `GetCurrentCarUpgradeSetup` hook) or call `UpdateCurrentCarSetup`/reassign `+0x38`. `SetFullyUpgraded` only sets `levelFitted` (which is what `ApplyCarUpgrades`/race physics uses via `status+0x11`), not `levelOwned`.
5. **GetFuel hook point (#A2)** assumes `0x8286fc` (`CurrentMaxFuel`) can safely be called after `GetFuel`'s profile checks; it dereferences `ProfileData.HasUpgradedFuelTank (+0x548)` and configs (`GameDatabase`/`IAPDatabase`). If profile/config not initialized yet, original `GetFuel` early-return path at `0x6162e4` still returns 0, but if the late point is reached profile is loaded. Still test cold-start UI.
6. **Super Nitrous is tied to the dead online `Account` object**: `Account.SuperNitrous` is deserialized/saved by `UserManager` (`SaveCurrentAccount 0x6ad418`, login flow `UpdateUserAccountFromLogin 0x6adda8`). Hooking `get_currentAccount` overwrites it every time, so it is runtime-only unless account is saved after setting; server is dead/dev build so account likely local cache. `BoostNitrous.TryGetBossChallenge` also mutates `BoostNitrousUsed` and boss challenge state (`sub_61168c`); forcing `HaveBoostNitrous=1` without setting account count may still fail HighStakes availability checks because `TryGetBossChallenge` compares `Account.SuperNitrous <= BoostNitrousUsed` directly. Use S1 + S2 together and test race/HighStakes flows.
7. **Hook code-cave distance**: many hot functions are only 8 bytes apart (`0x618470` -> `0x618478`, `0x6abf78` -> `0x6abf80`). Do not overwrite >4 bytes at these entries. A 4-byte `b` requires the cave within ±128 MB of the branch instruction; allocate an in-module code cave (e.g., executable padding/repurposed region in libil2cpp or an injected library mapped near it). If using external library, use a 16-byte absolute branch only where 16 bytes are free, and relocate overwritten instructions into a trampoline.
8. **`GetUpgradeSetupForCar` ABI**: observed callers pass the `CarGarageInstance*` in `x1` (with `x0` coincidentally also car in `UpdateCurrentCarSetup`); old IL2CPP static-dummy ABI. Avoid hooking this function unless you follow call sites; the `GetCurrentCar` + `GetCurrentCarUpgradeSetup` hooks avoid this ambiguity.
9. **No LC/asset edits needed**: all offsets/max levels are native (`CarUpgradeData` max level 5 is set by cctor, not config). Fuel tank config values live in `CurrenciesConfiguration.Fuel` (`FuelData +0x1c/+0x20`) in asset bundles; if you prefer data editing instead of #A2, `FuelTankSize`/`MaxAllowedFuel` would be the fields, but then `SpendFuel` still deducts unless #A1 is applied or `UnlimitedFuelManager` expiry is hacked.
10. **No runtime test was performed in this subagent session**; all findings are static (kuna + objdump + metadata field offsets). Test on an app-cloned APK as noted in `CSR_REVERSING_REPORT.md`, especially car selection, TuningScreen purchase/fit, race completion rewards, and HighStakes/Shop screens.
