# CSR Racing 5.1.5 — Mechanic / Car Tuning ("Fettle") System

Scope: how the mechanic purchase (5 / 10 / 15 races for gold) works and exactly what it changes in car physics.
All addresses are ELF virtual addresses in `work/lib/arm64-v8a/libil2cpp.so` (also file offsets for `.text`).

## TL;DR

The mechanic is a per-car temporary "fettle" buff, stored as `PlayerProfileData.MechanicTuningRacesRemaining` (`+0x204`).

When you buy a package, the game:
1. Deducts the gold cost (via `PlayerProfile.SpendGold` `0x60ddb4`, which increments `PlayerProfileData.GoldSpent` at `+0x94`, reducing `GetCurrentGold` `0x614de4`).
2. Sets `MechanicTuningRacesRemaining` to **5, 10 or 15** (assignment, not addition) via `PlayerProfile.set_MechanicTuningRacesRemaining` `0x61178c`.

For each race where the event allows the mechanic and `MechanicTuningRacesRemaining > 0`:
- `RaceStateSetup.HumanSetupForRace` (`0x7dcca0`) sets `CarUpgradeSetup.IsFettled` (`+0x3c`) = true.
- `CarUpgradeSetup.CalculateFettle` (`0x83aec4`) evaluates two per-car linear curves using the car's **current Performance Index (PP)**:
  - `FettleEnginePercent = MechanicEngineFettleGraphSlope * PP + MechanicEngineFettleGraphIntercept`
  - `FettleTyreAdd = (int)(MechanicTyreGripFettleGraphSlope * PP + MechanicTyreGripFettleGraphIntercept)` (truncated toward zero)
- `CarPhysicsSetupCreator.InitialiseCarPhysics` (`0x74961c`) applies them:
  - Engine torque curve is **scaled by `1 + FettleEnginePercent / 100`** (additive torque/HP percentage).
  - Tyre grip gets **`+FettleTyreAdd` flat grip points** added to `TireGripMax`.
- `PlayerProfile.RaceCompleted` (`0x6168ec`) decrements `MechanicTuningRacesRemaining` by 1 and increments lifetime counter `MechanicFettledRaces` (`+0x144`) **only if the race event uses the mechanic**.

It is not a permanent upgrade and does not stack; buying again while active is blocked by the MechanicScreen UI.

---

## 1. Purchase data (gold costs and race counts)

### Source data

Config bundle in OBB: `assets/AppDataRoot/AssetBundles/High/CurrenciesConfiguration.High.102`
Decompressed raw: `work/CurrenciesConfiguration.High.102.raw`

Relevant JSON path:

```json
"Gold": {
  "Mechanics": {
    "Tier1Mechanic1": { "AmountOfRaces": 5,  "Cost": 3  },
    "Tier1Mechanic2": { "AmountOfRaces": 10, "Cost": 5  },
    "Tier1Mechanic3": { "AmountOfRaces": 15, "Cost": 7  },
    ...
    "Tier5Mechanic3": { "AmountOfRaces": 15, "Cost": 17 }
  }
}
```

### Full table observed in the APK

| Highest car tier owned | 5 races | 10 races | 15 races |
|---:|---:|---:|---:|
| Tier 1 | 3 gold | 5 gold | 7 gold |
| Tier 2 | 4 gold | 6 gold | 8 gold |
| Tier 3 | 5 gold | 8 gold | 11 gold |
| Tier 4 | 6 gold | 10 gold | 14 gold |
| Tier 5 | 7 gold | 12 gold | 17 gold |

Tier selection is based on the **highest tier car you own** (`PlayerProfile.GetHighestCarTierOwned` `0x61aca8`, iterates `CarsOwned`, reads `CarInfo.BaseCarTier` `+0x70`, returns max as 0-based `0..4`), not the currently selected car's tier.

### Class layouts / addresses

```text
MechanicData (type 2297):
  +0x10 AmountOfRaces (int)
  +0x14 Cost          (int)

MechanicsData (type 2298):
  +0x10.. +0x80  Tier1Mechanic1..3, Tier2Mechanic1..3, ... Tier5Mechanic1..3

GoldData (type 2301):
  +0x10 Mechanics (MechanicsData*)
  +0x18 Rewards

CurrenciesConfiguration (type 3025):
  +0x10 Gold

CurrenciesDatabase.getCurrentMechanicScreenData  0x5ba99c
  - builds List<MechanicData> with 3 entries for tier (extra Tier1 entries appended after them; UI uses indices 0..2)
```

### Screen flow (MechanicScreen, type 4667)

```text
+0x78 Button1, +0x80 Button2, +0x88 Button3
+0x90 ButtonTitleTxt1, +0x98 ButtonTitleTxt2, +0xa0 ButtonTitleTxt3
+0xa8 bodyTitle, +0xb0 bodyText
+0xc0 chosenNumberOfRaces (int)
+0xc4 chosenCost (int)
+0xc8 mechanicCostData (List<MechanicData>)
```

Methods:

```text
MechanicScreen.OnActivate                    0x920a98
MechanicScreen.SetButtonsAndText             0x9210c8
MechanicScreen.SetButtonText                 0x92162c
MechanicScreen.OnButton1/2/3                 0x921858 / 0x921aac / 0x921b5c
MechanicScreen.AttemptToPurchaseMechanic     0x921908
MechanicScreen.getPopUp_ConfirmPurchase      0x921d6c
MechanicScreen.ConfirmBuyMechanicsServices   0x921fac
```

- `SetButtonsAndText`: if `MechanicTuningRacesRemaining > 0`, shows the "active" state and disables/repurposes the three offer buttons.
- If `<= 0`, fills the three buttons from `mechanicCostData[0..2]` (5/10/15 races).
- Button press -> `AttemptToPurchaseMechanic(screen, races, cost)`:
  - checks `PlayerProfile.GetCurrentGold() < cost`; if insufficient opens gold-purchase popup;
  - otherwise opens confirm popup (`getPopUp_ConfirmPurchase` stores `chosenNumberOfRaces` at `+0xc0` and `chosenCost` at `+0xc4`).
- Confirm -> `ConfirmBuyMechanicsServices`:
  - `PlayerProfile.SpendGold(profile, chosenCost)` (`0x60ddb4`)
  - `PlayerProfile.set_MechanicTuningRacesRemaining(profile, chosenNumberOfRaces)` (`0x61178c`)
  - `AchievementChecks.ReportUseMechanicAchievement` (`0x11ede5c`)
  - refresh UI.

`PlayerProfile.SpendGold` adds `amount` to `ProfileData.GoldSpent` (`+0x94`, setter `PlayerProfile.set_GoldSpentSetAndMangle` `0x612f90`) and calls gold-spent achievement. `GetCurrentGold` (`0x614de4`) computes:

```text
GoldEarned (+0x90) + UserManager.currentAccount.Gold (+0x5c) - GoldSpent (+0x94)
```

---

## 2. When the buff is active

### PlayerProfile state

`PlayerProfileData` (type 3390):

```text
+0x144 MechanicFettledRaces            (lifetime counter / metrics)
+0x204 MechanicTuningRacesRemaining    (remaining paid races)
+0x208 HaveShownFirstMechanicPopUp
+0x358 HasHadMechanicSlowMotionIntroduction
+0x5c8 HasVisitedMechanicScreen
```

Getters/setters:

```text
PlayerProfile.get_MechanicTuningRacesRemaining   0x6117b8
PlayerProfile.set_MechanicTuningRacesRemaining   0x61178c
PlayerProfile.get_MechanicFettledRaces           0x612b28
PlayerProfile.set_MechanicFettledRaces           0x612afc
PlayerProfile.get_MechanicIsUnlocked             0x6117e0
PlayerProfile.GetMechanicServicesAvailable       0x61ac78  -> (MechanicTuningRacesRemaining > 0)
GameStateFacade.IsMechanicActive                 0x7ed7bc  -> (MechanicTuningRacesRemaining > 0)
```

### Event eligibility (`RaceEventData.IsMechanicAllowed` `0x8a173c`)

Returns false if:
- current car `CarInfo.UsesEvoUpgrades()` (`0x73c7d0`) is true;
- event is `RaceEventData.IsRaceTheWorldOrClubRaceEvent()` (`0x8a1460`) or `IsDailyBattle()` (`0x8a0dc0`);
- event is a friend race (`0x8a1698`) unless `FriendsDatabase.AllowUseMechanic()` AND `FriendRacesWon >= 1` AND `FriendRacesPlayed > 1`;
- loan-car event (`LoanCarRace` `+0x2b`) where both `loanCarUpgradeSetup` (`+0xc0`) and `loanCarGarageInstance` (`+0xc8`) are present.

Otherwise returns true.

`RaceEventInfo.ShouldCurrentEventUseMechanic` `0x8a71ec` wraps this on the current `RaceEventData`.

### Race setup (`RaceStateSetup.HumanSetupForRace` `0x7dcca0`)

```text
setup = RaceEventInfo.LocalPlayerCarUpgradeSetup
setup->IsFettled (+0x3c) = ShouldCurrentEventUseMechanic(event) && GetMechanicServicesAvailable(profile)
currentPP = PlayerProfile.GetCurrentCar().CurrentPPIndex (+0xa4)
CalculateFettle(setup, currentCarInfo, currentPP)
CalculateConsumableParams(setup, currentCarInfo, currentPP)
CarPhysicsSetupCreator...Initialise(setup)
```

### Counter consumption (`PlayerProfile.RaceCompleted` `0x6168ec`)

```text
if (ProfileData.MechanicTuningRacesRemaining >= 1
    && RaceEventInfo.ShouldCurrentEventUseMechanic(currentEvent))
{
    MechanicTuningRacesRemaining -= 1;
    MechanicFettledRaces += 1;
}
```

So races that do not allow the mechanic (Daily Battle, RaceTheWorld/Club, evo cars, etc.) do **not** consume paid races and do **not** apply the buff.

---

## 3. Exact performance effect (formulas)

### Per-car curve data (`CarInfo`, type 2947)

Extracted from bundle `assets/AppDataRoot/AssetBundles/High/CarMetadata.High.466`
Raw: `work/CarMetadata.High.466.raw`, extracted values: `work/car_fettle_data.json` (163 car entries).

```text
CarInfo:
  +0x70 BaseCarTier
  +0x74 BasePerformanceIndex
  +0xa0 MechanicEngineFettleGraphSlope
  +0xa4 MechanicEngineFettleGraphIntercept
  +0xa8 MechanicTyreGripFettleGraphSlope
  +0xac MechanicTyreGripFettleGraphIntercept
```

All tyre curve coefficients in the data are exactly ~10x the engine coefficients.

### `CarUpgradeSetup.CalculateFettle` (`0x83aec4`)

```csharp
void CalculateFettle(CarUpgradeSetup setup, CarInfo carInfo, int currentPP)
{
    setup.FettleEnginePercent = carInfo.MechanicEngineFettleGraphSlope * currentPP
                              + carInfo.MechanicEngineFettleGraphIntercept;       // float, +0x20

    setup.FettleTyreAdd = (int)(carInfo.MechanicTyreGripFettleGraphSlope * currentPP
                              + carInfo.MechanicTyreGripFettleGraphIntercept);   // int32 truncated, +0x24
}
```

Disassembly confirms `scvtf` of PP, float mul/add for engine, and `fcvtzs` truncation for tyre grip.

### `CarPhysicsSetupCreator.InitialiseCarPhysics` (`0x74961c`)

CarPhysics fields:

```text
+0x60 FettledEngineFactor (float)
+0x64 FettledTyreFactor   (int/float word)
+0x68 ConsumableTyreFactor
+0x6c ConsumableNitrousBodyFactor
```

```csharp
if (setup.IsFettled) {
    CarPhysics.FettledEngineFactor = 1.0f + setup.FettleEnginePercent / 100.0f;
    CarPhysics.FettledTyreFactor   = setup.FettleTyreAdd;
} else {
    CarPhysics.FettledEngineFactor = 1.0f;
    CarPhysics.FettledTyreFactor   = 0;
}
// Consumable fettle paths add onto the same fields:
// EngineConsumableActive: FettledEngineFactor += EngConsumableEnginePercent/100; ConsumableTyreFactor = EngConsumableTyreAdd
// TyreConsumableActive:   FettledEngineFactor += TyreConsumableEnginePercent/100; ConsumableTyreFactor += TyreConsumableTyreAdd
```

### Application to physics

`CarPhysics.Initialise` (`0x7477d8`) calls:
- `Engine.Initialise(FettledEngineFactor, engine)` (`0x5d3d6c`):
  - `InGameCurve.SetFromAnimationCurve(factor, curveCopy, EngineData.BaseTorqueCurve)` (`0x5e9a5c`)
  - every sampled torque-curve value is multiplied by `FettledEngineFactor`.
  - Therefore **engine torque/power is multiplied by `1 + FettleEnginePercent/100`** across the RPM range.
- `Wheels.Initialise(FettledTyreFactor, wheels)` (`0x906e04`):
  - sets `Wheels.ExtraFettleGrip` (`+0x4c`) to `FettleTyreAdd`.
  - `Wheels.EvaluateTyreGripFractionAtWheelSpin` (`0x9074ac`) uses `TireGripMax + ConsumableTyreFactor + ExtraFettleGrip`, so **tyre grip gets `+FettleTyreAdd`**.

Observed magnitude at each car's base PP (varies per car; current fitted PP changes it linearly):

| Car | Base PP | Effect at base PP |
|---|---:|---|
| BMW125i | 213 | +3.49% torque, +34 grip |
| MiniCooperS | 161 | +3.71% torque, +37 grip |
| AudiA1 | 165 | +4.31% torque, +43 grip |
| NissanAltima | 168 | +4.40% torque, +43 grip |
| BMWM3Coupe | 408 | +3.02% torque, +30 grip |
| NissanGTR | 502 | +5.00% torque, +50 grip |
| McLarenF1 | 509 | +5.95% torque, +59 grip |
| FerrariLaFerrari | 646 | +6.07% torque, +60 grip |
| KoenigseggAgeraR | 602 | +23.15% torque, +231 grip |

Across tiers at base PP, engine bonus is roughly 3–9% for most cars (tier4 max 23.15%, some cars near 0%), and grip bonus is the corresponding 10x engine-curve value in grip points. Because the formula uses `currentPP`, upgrading the car raises the fettle bonus linearly.

---

## 4. Practical patch hooks (if modifying)

- **Free mechanic / different costs:** edit `CurrenciesConfiguration.High.102` JSON (`Gold.Mechanics.*.Cost` / `AmountOfRaces`) in the OBB, or patch `MechanicScreen.ConfirmBuyMechanicsServices` (`0x921fac`) to skip `PlayerProfile.SpendGold` (`bl` at `0x922138`) and optionally set `MechanicTuningRacesRemaining` to a large value via `sub_61178c` at `0x922148`.
- **Always active without buying:** force `MechanicTuningRacesRemaining` getter (`0x6117b8`) or `GetMechanicServicesAvailable` (`0x61ac78`) to return a positive constant, and skip the decrement/store in `PlayerProfile.RaceCompleted` (`0x6168ec`; decrement block around `0x616b90`-`0x616bd0`).
- **Stronger buff:** patch `CarUpgradeSetup.CalculateFettle` (`0x83aec4`) to write larger `FettleEnginePercent` (`+0x20`) / `FettleTyreAdd` (`+0x24`), or patch `CarPhysicsSetupCreator.InitialiseCarPhysics` (`0x74961c`) where factors are stored to `CarPhysics+0x60/+0x64`.
- **Only player:** `HumanSetupForRace` sets `IsFettled`; `AiSetupForRace` (`0x7de0d8`) does not set it true, so the buff is player-only.

Artifacts from this analysis:

```text
work/analysis/mechanic.md
work/mechanic_dec.c, work/mech2_dec.c ... work/mech8_dec.c
work/xref_mech.txt, work/xref_mech2.txt, work/xref_mech3.txt
work/CurrenciesConfiguration.High.102.raw
work/CarMetadata.High.466.raw
work/car_fettle_data.json
```
