# Super Nitrous in ALL races — reversing + implementation

Binary: `work/lib/arm64-v8a/libil2cpp.so` (ELF LOAD #0 has `p_offset == p_vaddr`, `0..0x1701f6c` R E, so all `.text` addresses below are both VA and file offset). No mod/APK files were modified.

## 1. Exact eligibility gates (why vanilla only works in some events)

### `RaceStateSetup.HumanSetupForRace` @ `0x7dcca0`
Flow (disasm):
1. Active profile via `PlayerProfileManager.get_Instance/get_ActiveProfile` (`0x854be4/0x854c88`).
2. Gets `CarUpgradeSetup*` from `RaceEventInfo.get_LocalPlayerCarUpgradeSetup` (`0x8a718c`, reads `RaceEventInfo+0x60`; falls back to `CarUpgradeSetup.get_NullCarSetup` `0x837684`). Applies mechanic/consumable setup: `CarUpgradeSetup.CalculateFettle` `0x83aec4`, `SetupConsumableParams` `0x83a920`; writes setup bytes `+0x3c..+0x3f`.
3. **Event gate A** at `0x7dcfb0`: `bl RaceEventData.IsHighStakesEvent` (`0x8a13b4`); at `0x7dcfb4: tbz w0,#0,0x7dd030`.
   Only if true:
   - `0x7dcfe0: bl BoostNitrous.HaveBoostNitrous` (`0x67341c`); at `0x7dcfe4: tbz w0,#0,0x7dd030`.
   - `0x7dcffc..0x7dd02c`: gets setup->UpgradeStatus (`setup+0x18`), lookup key `w1=3` (`eUpgradeType.NITROUS`: 0 ENGINE, 1 TURBO, 2 INTAKE, **3 NITROUS**, 4 BODY, 5 TYRES, 6 TRANSMISSION) via `0xff1b7c`, and if `status->levelFitted (+0x11) == 0` writes `1`.
4. `0x7dd040..0x7dd058`: calls `RaceCar.Initialise` (`0x647d84`):
   `x0=RaceCar*` (component on `_humanCar`), `x1=humanInfo/arg`, `x2=RaceCarVisuals*`, **`w3=1`**, `x4=CarUpgradeSetup*`, `x5=0`.
5. After return (`0x7dd05c..`): sets up HUD (`RaceHUDManager.Initialise/CreateHUD`, sets `RaceController.Inputs` via `0x89dbc4`), and at `0x7dd290` sets `RaceStateSetup+0x38 = 1` (`_isHumanCarFullySetup`).

Callers: `RaceStateSetup.HumanTakeSnapshot` tail-branch `0x7dc890`, and `<HumanTakeSnapshot>c__AnonStorey2.<>m__1` tail-branch `0x7de54c`. RaceStateSetup flow: `Enter` `0x7da8e0` → `StartHumanCarLoading` `0x7dacec` (via `FixedUpdate` `0x7daa7c` at `0x7dab0c`) → `HumanCarLoaded` `0x7db3f8`→`HumanLoadLivery` `0x7db3fc`→`HumanLiveryLoaded` `0x7dba2c`→visual/snapshot callback→`HumanSetupForRace`. Every normal human race (career/regulation/crew/daily/relay/tutorial) uses this path.

### `RaceCar.Initialise` @ `0x647d84`
ABI: `void Initialise(RaceCar* x0, void* x1, RaceCarVisuals* x2, bool human w3, CarUpgradeSetup* x4, void* x5)`.
`x0` is `RaceCar*`; `RaceCar+0x18 = CarPhysics*`, `+0x20 = carAudio`, `+0x28 = carVisuals`. `w3` (saved to callee-saved `w19`) is the human/isPlayer flag, not an "a6" separate field; bit0 (`w19 & 1`) is tested for the human-only gear-speed calc and for the super-nitrous factor.

Flow:
- `0x647d84..0x647de4`: prologue; stores `x2` to `RaceCar+0x28`; gets gameObject `0xeb6c48`; gets/creates `CarPhysics*` component (`0xae3b48` class at metadata cell `0x18b0000+0x3b8`), stores to `RaceCar+0x18`; calls `CarPhysics.set_FrontendMode(false)` `0x7473d4`.
- `0x647e2c..0x647e50`: allocates `CarPhysicsSetupCreator` and calls ctor `0x74938c(creator, x1, CarPhysics* from RaceCar+0x18, 0)`. Creator is local in `x22` (not stored on RaceCar; `CarPhysicsSetupCreator+0x10 = CarPhysics*`).
- `0x647e54..0x647e90`: `CarPhysicsSetupCreator.InitialiseCarPhysics(creator, setup)` `0x74961c`; `ApplyCarUpgrades(creator, setup)` `0x74a03c`.
- `0x647e94..0x647ee4`: **only if `w19 & 1`** (human): `get_CarPhysics` `0x7493d8`, `OptimalGearChangeSpeedCalculator..ctor` `0x7928bc`, `CalculateGearChangeSpeeds` `0x792978`. AI skips this.
- **Super Nitrous block**:
  - `0x647f20: mov x0,xzr; x1,xzr; bl HaveBoostNitrous` `0x67341c`
  - `0x647f2c: tbz w0,#0,0x647f94` (skip if no boost nitrous)
  - `0x647f30..0x647f60`: gets `RaceEventInfo.CurrentEvent` (`0x89c9c4`) with IL2CPP null-check.
  - **THE second gate** `0x647f64: bl RaceEventData.IsHighStakesEvent` `0x8a13b4`; `0x647f68: tbz w0,#0,0x647f94`.
  - `0x647f6c: tst w19,#1; fmov s0=0; fmov s1=1.0; fcsel s8,s1,s0,ne` → human factor `1.0f`, AI factor `0.0f`.
  - `0x647f84..0x647f90`: `x0=x22 (creator), s0=factor; bl CarPhysicsSetupCreator.ApplySuperNitrous` `0x749f88`.
- `0x647fa4: bl SetStatsAfterUpgrade` `0x749de8` (reads creator stats & calls `Engine.CalculatePeakHorsePower` `0x5d3fc4`; that function does **not** read `Engine+0x80/+0x84`, so ordering relative to super nitrous does not alter PP calc). Rest of function sets audio/visuals/gear box etc.

### `RaceEventData.IsHighStakesEvent` @ `0x8a13b4`
Actual implementation (this is the event eligibility predicate):
```c
bool IsHighStakesEvent(RaceEventData* e) {
    int tier = *(int*)(e + 0x84); // EventID
    if (BoostNitrous.IsLegacyBoostNitrousEvent(0, tier, 0)) return true;   // 0x673534
    if (!RaceEventData.IsWorldTourRace(e)) return false;                   // 0x8a126c
    PinDetail* pin = *(PinDetail**)(e + 0xa8);
    return pin != NULL && *(uint8_t*)(pin + 0x58) != 0;                    // IsSuperNitrous
}
```
`RaceEventData.IsHalfMile (+0x5c)` is **not** used in any super-nitrous gate (only race distance/timers). There is no other event-type check around super nitrous.

Callers of `IsHighStakesEvent` (12): `0x6169cc` `PlayerProfile.RaceCompleted`, `0x647f64` `RaceCar.Initialise`, `0x7cf344` `RaceRewardScreen.UpdateProfile`, `0x7d9c14` `RaceStateRace.RaceComplete`, `0x7dcfb0` `HumanSetupForRace`, `0x8a5d80/0x8a5d98` `RaceEventInfo.SetEventType`, `0x8b6280` `RaceReCommon.TryMechanicIntro`, `0x8b823c` `RaceReCommon.OnExitScreenTakeControl`, `0x8f00a0` `CrewProgressionSetup.PostRaceSetupForNarrativeScene`, `0x8f3698` `CrewStateDismissScreenWithSuperNitrousCheck.OnExit`, `0x11ecc40` `AchievementChecks...`.

### `CarPhysicsSetupCreator.ApplySuperNitrous` @ `0x749f88`
ABI: `x0 = CarPhysicsSetupCreator*`, **`s0 = float factor`** (NOT x0=float as earlier reported). Disasm:
```c
void ApplySuperNitrous(CarPhysicsSetupCreator* this, float factor /*s0*/) {
    if (factor == 0.0f) return;                       // 0x749fa0..0x749fb4
    CarPhysics* p = *(CarPhysics**)(this + 0x10);
    Engine* eng = *(Engine**)(p + 0x38);
    Engine_set_SuperNitrousAvailable(eng, true);      // 0x5d3d1c -> Engine+0x80 = 1
    Engine_set_SuperNitrousFactor(eng, factor);       // 0x5d3d30 -> Engine+0x84 = factor
    Wheels* w = *(Wheels**)(p + 0x48);
    Wheels_set_SuperNitrousExtraGripAvailable(w,true);// 0x906dec -> Wheels+0x38 = 1
}
```
Only caller: `0x647f90`.

### Engine lifecycle that consumes those fields
- Field offsets: `Engine+0x80 SuperNitrousAvailable` (bool), `+0x84 SuperNitrousFactor` (float), `+0x1c NitrousInput` (bool), `+0x4c NitrousTimeLeft` (float), `+0x54 NitrousTimeLeftAtStart`, `+0x58 NitrousHorsePowerIncrease`, `+0x90 NitrousInputAtAnyPointInRace`. `Wheels+0x38 SuperNitrousExtraGripAvailable`. `NitrousData+0x1c SuperNitrousDuration`, `+0x20 SuperNitrousHorsePowerIncrease`, `+0x24 SuperNitrousExtraTyreGrip`.
- `CarPhysics.Initialise` `0x7477d8` calls `Engine.Initialise` `0x5d3d6c` at `0x747a18`; `Engine.Initialise` **clears** `Engine+0x80/+0x84` (`0x5d3e44/0x5d3e48`). This runs inside `InitialiseCarPhysics`/`ApplyCarUpgrades` **before** the super-nitrous block in `RaceCar.Initialise`, so the original order is important.
- `Engine.ResetEngine` `0x5d3e64` does not clear `+0x80`; at `0x5d3f2c` it calls `Engine.ResetSuperNitrous` `0x5d3f48`: if `Engine+0x80 != 0`, writes `Engine+0x4c = NitrousData+0x1c * factor`, `Engine+0x58 = NitrousData+0x20 * factor`, `Engine+0x54 = NitrousTimeLeft`.
- `CarPhysics.ResetPhysics` `0x747eec` calls `ResetEngine` at `0x748024`. Callers include `RaceStateEnter.PositionCars` (`0x7d7a84`, `0x7d7c68`) — i.e. after `RaceStateSetup.HumanSetupForRace`, before green light — and tight-loop PP simulation (`0x7ba98c`).

**Conclusion for part 1:** with `HaveBoostNitrous` forced true, the only thing stopping human car from getting super nitrous in normal events is `0x647f68` (`IsHighStakesEvent` branch). Bypassing that branch at this single call-site causes the original code to call `ApplySuperNitrous(creator, 1.0f)` for humans (`w19&1`), setting `Engine+0x80=1`, `Engine+0x84=1.0f`, `Wheels+0x38=1`; AI passes `w3=0` so factor is `0.0f` and `ApplySuperNitrous` returns early (AI unaffected).

## 2. Activation/input/UI path — no extra gate

- Nitrous button: `InputManager.UIPressedNitrous` `0x5ee3b8` sets `InputManager+0x24 (UINitrous)=1`; `InputManager.PollInputs` `0x5edcec` populates `CarPhysics.mDriverInputs.Nitrous` (inline at `CarPhysics+0x28`; `Nitrous` bool at **`CarPhysics+0x2e`**).
- `CarPhysics.HandleInputs` `0x748780`:
  - reads `CarPhysics+0x2e` at `0x7487e0`; calls `Engine.set_NitrousInput` `0x5d3be0` (`w1 = bool != 0`) → `Engine+0x1c`.
  - if held, sets `CarPhysics+0x72 HasUsedNitrous = 1` (`0x748800..0x74880c`).
- `Engine.OrderedUpdate` `0x5d4344` at `0x5d44e8` checks `Engine+0x1c` (or `+0x90 NitrousInputAtAnyPointInRace`; continuous nitrous path). If active and `Engine+0x4c NitrousTimeLeft > 0` (`0x5d4524..0x5d4564`), sets `CarPhysics+0x70 IsUsingNitrous=1` (via `0x7471a4`), decrements `Engine+0x4c`, and `CalculateNitrousEffect` `0x5d4ae0`/`CalculateEngineForce` use `+0x4c`/`+0x58`. Holding the nitrous button is sufficient; no extra button/event/UI flag.
  - `CarPhysics.HandleInputs` has no nitrous-availability gate itself; `Engine` consumes whichever `NitrousTimeLeft`/`NitrousHorsePowerIncrease` `ResetSuperNitrous` installed.
- HUD: `RaceHUDController.Update` `0x8b2480`:
  - `0x8b26b4` calls `CarPhysics.get_NitrousAvailable` `0x7471b8` (reads `CarPhysics+0x71`).
  - Else `0x8b26f4` calls `Engine.get_SuperNitrousAvailable` `0x5d3d14` (reads `Engine+0x80`).
  - Stores result `w20` into `hudNitrousDisplay+0x20 (anyNitrousAvailable)`, `hudNitrousButtonDisplay+0x20`, etc. (`0x8b2708`, `0x8b272c`).
  Thus once `Engine+0x80` is set, the HUD shows nitrous/super-nitrous available automatically, including normal career/regulation races. No tutorial gate in this path (`IngameTutorial` only controls first tutorial prompts); `PlayerProfile.HasSeenNitrousTutorial` is unrelated to availability.
- `CarPhysics+0x71 NitrousAvailable` is set initially from `NitrousData.Duration > 0` at `0x747a6c` (`CarPhysics.Initialise`) and per-frame from `Engine.NitrousTimeLeft > 0` at `0x7484f4` (`RunCarPhysics`). After `ResetPhysics→ResetEngine→ResetSuperNitrous`, `Engine+0x4c` is `SuperNitrousDuration * 1.0`, so it is >0 independent of normal nitrous upgrade level.
- **Optional parity:** vanilla HighStakes also sets NITROUS upgrade `levelFitted` to at least 1 in the `RaceEventInfo.LocalPlayerCarUpgradeSetup` object before `RaceCar.Initialise` (`0x7dcfb4..0x7dd02c`). This only affects normal nitrous duration/HP delta and `HasAnyNitrousUpgradeBeenFitted`; super-nitrous duration/HP are separate `NitrousData+0x1c/+0x20` and are not gated by it. Not required for activation because HUD checks `SuperNitrousAvailable` and `ResetSuperNitrous` overrides duration/HP.

## 3. `RaceCar.Initialise` callers / AI vs human

Callers found (4):
| Caller | Address | `w3` human | Notes |
|---|---:|---:|---|
| `RaceStateSetup.HumanSetupForRace` | `0x7dd058` (site), call at `0x7dd058` | `1` | Real human race car |
| `RaceStateSetup.AiSetupForRace` (`0x7de0d8`) | `0x7de348` | `0` | AI car; factor 0.0 → no super nitrous |
| `CalculateUpgradeSetsTimes.DoPhysicsRun` (`0x684594`) | `0x68491c` | `1` | Temporary PP/QM physics simulation; developer/setup calculation path (`CalculateUpgradeSetsTimes.Calculate` `0x683b04` has no callers; only called by its Calculate* helpers) |
| same `DoPhysicsRun` alternate null branch | `0x684940` | `1` | same as above |

- `w3` is passed as `w19`; `w3=0` for AI means `fcsel` picks `0.0f` and `ApplySuperNitrous` returns at `0x749fa4..0x749fb4`; additionally AI skips gear-speed calc. **AI cars never get super nitrous** with a fix that respects `w19 & 1` (which the existing `0x647f68` gate naturally does).
- If hooking `RaceCar.Initialise` broadly, `DoPhysicsRun` also passes `w3=1`; this only matters if that debug calculation function is ever invoked. To be extra safe in a hook, gate on `(human & 1) && x4 == RaceEventInfo.get_LocalPlayerCarUpgradeSetup(CurrentEvent)` or use the call-site patch below which leaves other callers untouched anyway.

## 4. Recommended implementation (toggleable, no cash/gold changes)

### Recommendation A (best): dynamic 4-byte patch at `0x647f68` (the second gate)
Current `modmenu.c` already toggles:
- `UserManager.get_currentAccount` hook writes `999` to `Account+0x64` only (Gold `+0x5c`, Cash `+0x60` untouched).
- `PlayerProfile.get_BoostNitrousUsed` hook returns 0.
- `g_dyn[4]` patches `BoostNitrous.HaveBoostNitrous` `0x67341c` to `mov w0,#1; ret` while `FLAG_SUPER_NITROUS` (id 3) is on, restored when off.

Add one dynamic patch entry and apply it with the same flag:
```c
/* modmenu.c g_dyn[] after entry 4 (HaveBoostNitrous) */
/* RaceCar.Initialise 0x647f68: tbz w0,#0,0x647f94 -> nop
   Only reached when HaveBoostNitrous returned true. Lets normal events
   fall through to ApplySuperNitrous; w19&1 still selects factor 1.0
   for humans and 0.0 for AI. */
{ 0x647f68u, { 0x36000160u, 0 }, { 0xd503201fu, 0 }, 1 },

static void apply_flag_patches(void) {
    int cars = flag_on(FLAG_UNLOCK_CARS);
    int nitro = flag_on(FLAG_SUPER_NITROUS);
    apply_one_dyn(0, cars);
    apply_one_dyn(1, cars);
    apply_one_dyn(2, cars);
    apply_one_dyn(3, cars);
    apply_one_dyn(4, nitro);   /* HaveBoostNitrous -> mov w0,#1; ret */
    apply_one_dyn(5, nitro);   /* NEW: RaceCar.Initialise event gate NOP */
}
```
- Original bytes at `0x647f68`: `60 01 00 36` = `36000160` (`tbz w0,#0x0,0x647f94`). Patched: `1f 20 03 d5` = `d503201f` (`nop`).
- `0x647f64` is `14 65 09 94` = `bl 0x8a13b4`, untouched; `IsHighStakesEvent` still executes but its false result is ignored after NOP.
- With flag off, `apply_one_dyn` restores exact `36000160`; `HaveBoostNitrous` is also restored by entry 4 → vanilla eligibility. Runtime toggleable, no permanent patch, no static cave/hook needed.
- Exact original-order behavior preserved: `Engine.Initialise` clears `Engine+0x80/+0x84` earlier inside `InitialiseCarPhysics`; `ApplySuperNitrous` runs before `SetStatsAfterUpgrade`; `ResetPhysics` later calls `ResetEngine→ResetSuperNitrous`; HUD reads `Engine+0x80`; input works via normal nitrous button.
- Optional parity patch if desired (not required): `0x7dcfb4` `e0 03 00 36` (`360003e0 tbz w0,#0,0x7dd030`) → `nop` (`d503201f`), tied to same mode, would also run the NITROUS upgrade-levelFitted=1 block in `HumanSetupForRace` for normal events (requires `HaveBoostNitrous` patch true). Leave off unless testing shows a specific car needs the NITROUS level=1 setup.

### Recommendation B (alternative if preferring a hook): hook `RaceCar.Initialise` entry `0x647d84`
- `mod_hook_install_b_offset(&h_racecar_init, 0x647d84u, hook_racecar_init)` — 4-byte B hook is safe: first instruction `eb 2b b9 6d` (`6db92beb stp d11,d10,[sp,#-0x70]!`) is not PC-relative; `hook.c` trampoline copies that one instruction and jumps to `0x647d88`.
- C wrapper ABI must match 6 args:
```c
static void (*orig_racecar_init)(void*, void*, void*, int, void*, void*);
static void hook_racecar_init(void* self, void* a1, void* a2, int human, void* setup, void* a5) {
    orig_racecar_init(self, a1, a2, human, setup, a5);
    if (!flag_on(FLAG_SUPER_NITROUS) || !self || !(human & 1)) return;
    void* car = *(void**)((char*)self + 0x18);       // RaceCar.physics (CarPhysics*)
    if (!car) return;
    void* eng = *(void**)((char*)car + 0x38);        // CarPhysics->mEngine
    void* wh  = *(void**)((char*)car + 0x48);        // CarPhysics->mWheels
    if (eng) {
        *(uint8_t*)((char*)eng + 0x80) = 1;          // SuperNitrousAvailable
        *(float*)((char*)eng + 0x84) = 1.0f;         // SuperNitrousFactor
    }
    if (wh) *(uint8_t*)((char*)wh + 0x38) = 1;       // SuperNitrousExtraGripAvailable
}
```
  (Or call setters `(void(*)(void*,uint64_t))(base+0x5d3d1c)`, `(void(*)(void*,uint64_t))(base+0x5d3d30)` with float bits, `(void(*)(void*,uint64_t))(base+0x906dec)`; do not call `ApplySuperNitrous` from this wrapper because creator pointer is local in original and not stored on RaceCar. `RaceCar+0x18` is CarPhysics, **not** the creator.)
- Caveats: runs after `SetStatsAfterUpgrade` (safe because `CalculatePeakHorsePower` doesn't read `+0x80/+0x84`), and also touches `DoPhysicsRun` w3=1 calls (dev-only). Hook is always installed but checks flag at runtime, so toggle off works.
- `mod_hook_install` (16-byte version) also works on `0x647d84` because first 4 insns are all STP (no PC-rel), but `mod_hook_install_b` is lighter and matches existing mod style.

### Do NOT hook `IsHighStakesEvent` `0x8a13b4` globally
It has 12 callers including `RaceRewardScreen.UpdateProfile` (`0x7cf344`), `RaceStateRace.RaceComplete` (`0x7d9c14`), `PlayerProfile.RaceCompleted` (`0x6169cc`), `RaceEventInfo.SetEventType` (`0x8a5d80/0x8a5d98`), crew progression/dismiss checks, achievement checks. Returning true globally would alter normal event types, result flags, rewards, UI and boss-challenge checks. Patch only the single `0x647f68` branch (or hook `RaceCar.Initialise`).

## 5. Reward / progression / boss-challenge side effects in normal races

- **`BoostNitrous.DoRaceReward` `0x674278`**: single caller is `RaceRewardScreen.UpdateProfile` at `0x7cf3bc`. That method first calls `RaceEventData.IsHighStakesEvent` at `0x7cf344`; `0x7cf348: tbz w0,#0,0x7cf3c0` skips the entire `HaveBoostNitrous`/`RaceResultsTracker.get_You`/`DoRaceReward` block for normal events. Therefore in normal races `DoRaceReward` is **not called**, so:
  - `BoostNitrousUsed` (`ProfileData+0xf4`) is not incremented.
  - `BoostNitrous.AwardBossCar` (`0x673c70`), `WorldTourBoostNitrous.SetRaceFinished` (`0x913540`), and boss-challenge state are not mutated.
  - `TryGetBossChallenge` (`0x673890`) is only called from `0x673bf0` inside `BoostNitrous.CheckAndPushBossChallenge` (`0x673b94`), whose only caller is `HomeScreen.OnStartButton` `0x5e01ac`; not part of normal race completion/reward.
  - `set_BoostNitrousUsed` (`0x611204`) callers are only `TryGetBossChallenge` (`0x673ae4`), `DoRaceReward` (`0x674408`), and `CareerModeMapScreen.ShowWorldTourHighStakesIfRequired` (`0x737320`). None run in normal race completion.
- **`RaceStateRace.RaceComplete` `0x7d95ec`**: at `0x7d9c14` it checks `IsHighStakesEvent` on `CurrentEvent`; for normal events the branch is skipped and `RaceResultsData+0x4e HadBoostNitrousAvailable` is set to 0 at `0x7d9c58` (via `w21=0` path `0x7d9c50`). It does **not** call `TryGetBossChallenge` or expect a non-null boss event. `UsedNitrous` (`RaceResultsData+0x4d`, set at `0x7d9...` from `CarPhysics.get_HasUsedNitrous` `0x7471d8` reading `CarPhysics+0x72`) becomes true because holding nitrous sets `+0x72=1`; that's just a result-stat flag.
- **`PlayerProfile.RaceCompleted` `0x6168ec`**: uses `IsHighStakesEvent` at `0x6169cc` only for the normal best-stat/profile update branch; event remains normal because we did not alter `IsHighStakesEvent`. No super-nitrous-specific null/check path is entered; normal win/loss/rewards/progression run unchanged. Super nitrous only improves race time/speed (and `UsedNitrous` flag) via normal physics.
- **Conclusion:** using super nitrous in a normal race causes no exception/check, no `BoostNitrousUsed` increment, no boss challenge state mutation, and no reward break. Cash/gold remain untouched by the suggested change. High-stakes/boss events still follow their existing path unchanged.

## 6. Original bytes / relocation safety for hook/patch targets

`work/modkit/hook.c` details:
- `mod_hook_install_b` (4-byte `B <near relay>`): requires target 4-byte aligned and **only first instruction non-PC-relative**; allocates nearby page (≤120 MiB), relay `ldr x17,#8; br x17; .quad replacement`, trampoline copies **only the first 4 bytes** then absolute jumps to `target+4` via `ldr x17,#8; br x17`. Safe for 4-byte hooks where adjacent functions are 4/8 bytes away.
- `mod_hook_install` (16-byte absolute stub `ldr x17,#8; br x17; .quad replacement`): rejects if **any of the first 4 instructions** is PC-relative (`B/BL`, `B.cond`, `CBZ/CBNZ`, `TBZ/TBNZ`, `ADR/ADRP`, `LDR literal`); trampoline copies first 16 bytes then jumps to `target+16`.
- `mod_patch_words` writes raw 4-byte words with `mprotect` RWX + `__builtin___clear_cache`; existing `g_dyn` logic checks `orig`/`patched` words before applying/restoring.

| Target | Address | First 16 bytes (hex) | First words | PC-rel issues / notes |
|---|---:|---|---|---|
| **Recommended patch: `RaceCar.Initialise` event gate** | `0x647f68` | `60 01 00 36 7f 02 00 72 e0 03 27 1e 01 10 2e 1e` | `36000160 7200027f 1e2703e0 1e2e1001` | Target is 4-byte `tbz w0,#0,0x647f94`; replace 4 bytes with `nop` `1f 20 03 d5` (`d503201f`). Surrounding `0x647f64: 14 65 09 94` (`bl 0x8a13b4`) untouched. No relocation. |
| Alternative hook: `RaceCar.Initialise` entry | `0x647d84` | `eb 2b b9 6d e9 23 01 6d fa 67 02 a9 f8 5f 03 a9` | `6db92beb 6d0123e9 a90267fa a9035ff8` | All 4 insns STP, non-PC-rel; safe for 4-byte or 16-byte hook. Trampoline resumes `0x647d88` (4-byte) / `0x647d94` (16-byte). |
| Optional parity: `HumanSetupForRace` event gate | `0x7dcfb4` | `e0 03 00 36 08 84 00 f0 08 95 46 f9 00 01 40 f9` | `360003e0 f0008408 f9469508 f9400100` | Target insn `360003e0` = `tbz w0,#0,0x7dd030`; NOP optional. Note 2nd insn at +4 is ADRP, so do not 16-byte patch here. |
| Reference hook: `HumanSetupForRace` entry | `0x7dcca0` | `e9 23 bb 6d f8 5f 01 a9 f6 57 02 a9 f4 4f 03 a9` | `6dbb23e9 a9015ff8 a90257f6 a9034ff4` | All STP non-PC-rel; 4-byte or 16-byte hook safe; next function `0x7dd2ac`. |
| Reference: `ApplySuperNitrous` entry | `0x749f88` | `e9 23 bd 6d f4 4f 01 a9 fd 7b 02 a9 fd 83 00 91` | `6dbd23e9 a9014ff4 a9027bfd 910083fd` | Non-PC-rel; only caller `0x647f90`. Not needed to hook. |
| Do not globally hook: `IsHighStakesEvent` entry | `0x8a13b4` | `f4 4f be a9 fd 7b 01 a9 fd 43 00 91 f4 85 00 d0` | `a9be4ff4 a9017bfd 910043fd d00085f4` | 4th insn is ADRP (PC-rel), so 16-byte `mod_hook_install` rejects; a 4-byte B hook would technically pass first-insn check but globally changing this predicate is unsafe. |
| Existing: `HaveBoostNitrous` entry | `0x67341c` | `f4 4f be a9 fd 7b 01 a9 fd 43 00 91 e0 03 1f aa` | `a9be4ff4 a9017bfd 910043fd aa1f03e0` | Already dynamically patched to `mov w0,#1; ret` (`20 00 80 52 c0 03 5f d6`) by `g_dyn[4]` in current mod. |

All above are in ELF LOAD #0 with file offset == virtual address (`readelf -l`: Offset `0x0`, VirtAddr `0x0`, FileSiz `0x1701f6c`, R E).

## Recommended native change summary (for implementer)
1. In `work/modkit/modmenu.c`, add `g_dyn` entry for `0x647f68` (`orig` `0x36000160` → `patched` `0xd503201f`, count 1).
2. Call `apply_one_dyn(5, flag_on(FLAG_SUPER_NITROUS))` in `apply_flag_patches()` (or include it in the existing nitro flag path). Keep `g_dyn[4]` (`HaveBoostNitrous` patch), `get_currentAccount` hook (`Account+0x64=999`, Gold/Cash untouched), and `get_BoostNitrousUsed` hook (`return 0`).
3. No hook.c changes required. Optional: add `0x7dcfb4` NOP entry for NITROUS upgrade parity only if in-game test shows a car without a NITROUS upgrade fails to show/activate super nitrous; otherwise leave it off.
4. Test: toggled ON → enter a normal career/regulation race → HUD nitrous shows super nitrous and holding nitrous button activates it with extended duration/horsepower and extra grip; AI does not get it; race completion/results/reward screen completes normally without `BoostNitrousUsed` increment (unless event itself is vanilla high-stakes, where existing DoRaceReward flow still applies). Toggled OFF → `0x647f68` restored to `tbz` and `HaveBoostNitrous` restored; vanilla behavior.
5. Risks: (a) toggling while a race setup is mid-flight can affect only that/next setup, same as existing dynamic patches; (b) `DoPhysicsRun` (`w3=1`, dev-only) would also get super nitrous if gate NOP is active while invoked; (c) non-high-stakes results show `UsedNitrous=true` and faster times (expected); (d) if any car has `NitrousData.SuperNitrousDuration == 0` in assets, super nitrous timer would be 0 — would show in test; optional parity patch or asset edit would be needed, but vanilla super-nitrous events rely on these config values being >0.
