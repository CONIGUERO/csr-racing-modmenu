# CSR Racing 5.1.5 — Race feature reversing (Auto Perfect Shift, Instant Win)

Target: `work/lib/arm64-v8a/libil2cpp.so`, Android arm64-v8a, Unity 2017.4.40f1 IL2CPP.
All addresses below are **module-relative virtual addresses** (first ELF LOAD has file offset == vaddr for `.text`; add the runtime base from `dladdr` / `/proc/self/maps`).

Related decompiled files saved in `work/analysis/`:
- `a_OrderedUpdate.c/.dis`, `a_CalculateForRace.c`, `a_CalculateChangeGearRating.c`, `a_GearUp.c/.dis`, `a_GearShiftUp.c/.dis`, `a_HandleInputs.c/.dis`, `a_RunCarPhysics.c`
- `b_RaceStateRace_FixedUpdate.c`, `b_RaceComplete.c`, `b_RaceStateRace_Enter.c`, `b_RaceStateEnd_Enter.c`, `b_RaceStateEnd_FixedUpdate.c`, `b_FinishRace.c`, `b_LaunchRaceResultsScreen.c`, `b_7da76c.c`, `b_ExtrapolateFinish.c`, `b_RSR_dis1.txt`, `b_RSR_dis2.txt`
- `dump_fields.py` (lightweight metadata field-offset dumper; note TypeDefinition counts are `uint16_t`, and field offsets come from relocated pointers in `.rela.dyn`)

---

## 0. Important metadata correction (affects `GearChangeLogic.state`)

In this metadata v24 build, `TypeDefinition` counts at offset 80 are **8 x uint16**, not int32.
Also, `GearChangeLogic.state` at `+0x4c` is **not an enum** — it is an inline value-type struct **`OutputState`** (nested type 2757, 28 bytes) whose fields are:

```text
GearChangeLogic +0x4c  state.normalisedLightsNumber   float  (normalized RPM)
GearChangeLogic +0x50  state.earlyGearStartNumber     float  (earlyStart)
GearChangeLogic +0x54  state.goodGearStartNumber      float  (goodStart)
GearChangeLogic +0x58  state.lateGearStartNumber      float  (lateStart)
GearChangeLogic +0x5c  state.perfectGearStartNumber   float  (perfectStart)
GearChangeLogic +0x60  state.perfectGearEndNumber     float  (perfectEnd)
GearChangeLogic +0x64  state.inNeutralGear            bool   (true when gearbox current gear == 0)
```

The actual enum state is:
```text
GearChangeLogic +0x28  gearChangeRating   int32 GearChangeRating
GearChangeLogic +0x2c  RPMregion          int32 RPMRegion
GearChangeLogic +0x30  oldRPMRegion       int32 RPMRegion
```

Enums confirmed from code:
```text
GearChangeRating: SlowLaunch=0 OkayLaunch=1 GoodLaunch=2 PerfectLaunch=3
                  WheelspinLaunch=4 VeryEarly=5 Early=6 Good=7
                  Perfect=8 Late=9 NotSet=10
RPMRegion:        NotReady=0 NearlyReady=1 Ready=2 Now=3 Late=4 NotSet=5
```

---

# A) Auto Perfect Shift

## A.1 Frame flow in `CarPhysics.RunCarPhysics` / `GearChangeLogic.OrderedUpdate`

`CarPhysics.RunCarPhysics` @ `0x748310` order (decompiled `a_RunCarPhysics.c`):
1. `CarPhysics.HandleInputs` (`0x748780`) — handles throttle/nitrous/downshift/upshift.
2. Engine/gearbox/wheels updates (`GearBox.OrderedUpdate` -> `UpdateClutch`).
3. `GearChangeLogic.OrderedUpdate` (`0x7f5d18`) at `0x7488fc` call site.
4. `SpeedMileStoneTimer.OrderedUpdate` (`0x6ff6b8`) at end.

`GearChangeLogic.OrderedUpdate` (`0x7f5d18`, this in `x0`, kept in `x19`):
- Computes normalized RPM: `gcl->state.normalisedLightsNumber (+0x4c) = (Engine.CurrentRPM - CarPhysics.IdleRPM) * gcl->RPMRangeReciprocal (+0x90)`.
- Sets `gcl->gearChangeRating (+0x28) = 10` (NotSet) each frame.
- Sets `state.inNeutralGear (+0x64) = (GearBox.mCurrentGear (+0x28) == 0)`.
- Clutch gate: if `GearBox.mClutch (+0x38) < 1.0f` and (`currentGear != 0` or `clutch != 0`), writes `state.normalisedLightsNumber = -1.0f` (`0xbf800000`) and returns (rating stays 10).
- If current gear == 0 (neutral/launch branch):
  - `CalculateForLaunch` (`0x7f5fe8`)
  - `CalculateChangeGearRating` (`0x7f6308`)
  - tail-call `CalculateLaunchGearRating` (`0x7f63b8`) (overwrites launch rating)
- If current gear != 0 (race branch):
  - Reads `GearBox.calculatedOptimalGearChangeMPHArray (+0x40)`; if `currentGear == array.length (+0x18)` (top gear) -> write normalisedLightsNumber=-1, rating=10, return.
  - If `CarPhysics.HasHadWheelSpinStart (+0x58)` -> `CalculateWheelSpinStart` (`0x7f6500`), else `CalculateForRace` (`0x7f65d8`).
  - Calls `CalculateChangeGearRating` (`0x7f6308`) at **`0x7f5f1c`** (returns at `0x7f5f20`).
  - Then redline timer logic: if `Engine.RedLineRPM <= Engine.CurrentRPM` sets `redlineTouched (+0x8c)=1`; while redlineTouched increments `shiftTimer (+0x94)` by deltaTime and sets `shouldShowLateMessage (+0x8d)=1` once `shiftTimer > perfectShiftTimeTolerance (+0x98)`.

`CalculateForRace` (`0x7f65d8`) writes thresholds in `OutputState`:
```text
normalized RPM n = state.normalisedLightsNumber (+0x4c)

if (RPMforPerfectShift + goodGearChangeBand*perfectGearChangeBandFraction > RedLineRPM - 10):
    RPMforPerfectShift -= overflow

earlyStart   (+0x50) = (RPMforPerfectShift - goodBand*0.5 - leadUpBand - IdleRPM) * reciprocal
goodStart    (+0x54) = (RPMforPerfectShift - goodBand*0.5 - IdleRPM) * reciprocal
lateStart    (+0x58) = (RPMforPerfectShift + goodBand*0.5 - IdleRPM) * reciprocal
perfectStart (+0x5c) = (RPMforPerfectShift - goodBand*perfectBandFraction*0.5 - IdleRPM) * reciprocal
perfectEnd   (+0x60) = (RPMforPerfectShift + goodBand*perfectBandFraction*0.5 - IdleRPM) * reciprocal
```
(Wheelspin mode uses fixed 0.5 / 0.8 / 0.825 / 0.875 / 0.9 in `CalculateWheelSpinStart`.)

`CalculateChangeGearRating` (`0x7f6308`) sets rating + region (it writes 8 bytes at `+0x28`, i.e. both int32s):
- `n > lateStart (+0x58)` OR `shouldShowLateMessage (+0x8d)`:
  `gearChangeRating=9 (Late)`, `RPMregion=4 (Late)`.
- else `n > goodStart (+0x54)`:
  `gearChangeRating=7 (Good)`, `RPMregion=3 (Now)`.
  If `perfectStart (+0x5c) <= n <= perfectEnd (+0x60)`:
  `gearChangeRating=8 (Perfect)`, `RPMregion=3 (Now)`.
- else `n > earlyStart (+0x50)`:
  `gearChangeRating=6 (Early)`, `RPMregion = 2 (Ready)` if `(n-earlyStart) > (goodStart-earlyStart)*0.666...`, else `1 (NearlyReady)`.
- else: `gearChangeRating=5 (VeryEarly)`, `RPMregion=0 (NotReady)`.

**Perfect detection after this function is therefore exact and simple:**
```
*(int32_t*)(gcl + 0x28) == 8   // Perfect
&& *(int32_t*)(gcl + 0x2c) == 3 // Now (implied by rating==8, sanity check)
&& *(float*)(gcl + 0x4c) >= *(float*)(gcl + 0x5c)
&& *(float*)(gcl + 0x4c) <= *(float*)(gcl + 0x60)
```
Rating is set **inside** `CalculateChangeGearRating` before it returns, so any hook after the call at `0x7f5f20`, or a wrapper around `CalculateChangeGearRating`, sees the fresh rating for the current frame.

## A.2 Calling convention and exact upshift sequence

### `GearBox.GearShiftUp` @ `0x7f4118`
Original bytes: `f6 57 bd a9` = `stp x22, x21, [sp, #-0x30]!`.

Calling convention:
- `x0 = GearBox* this`
- no managed args (`x1=0` at call sites; ignored)
- returns `uint64_t`/`bool` in `x0`: `1` accepted, `0` rejected.
- It does **NOT** call `GearChangeLogic.GearUp`.

Exact behavior:
```c
if (currentGear == GearBoxData.GearRatios.length) return 0; // top gear reject (GearBoxData+0x10 -> array, length at +0x18)
if (currentGear >= 1 && clutch != 1.0f) return 0;           // already shifting reject
mClutch (+0x38) = 0.0f;
mClutchDelay (+0x34) = currentGear==0 ? GearBoxData.ClutchDelayFirstGear (+0x2c)
                                     : GearBoxData.ClutchDelay (+0x28);
mPreviousGear (+0x2c) = mCurrentGear (+0x28);
mCurrentGear (+0x28) += 1;
Engine.CalculateEngineForce(engine);  // via CarPhysics+0x38, 0x5d4090
Wheels.CalculateWheelSpin(wheels);    // via CarPhysics+0x48, 0x90739c
return 1;
```

### `GearChangeLogic.GearUp` @ `0x7f6a68`
Original bytes: `f4 4f be a9` = `stp x20, x19, [sp, #-0x20]!`.

Calling convention:
- `x0 = GearChangeLogic* this`
- `x1 = bool fromNeutral` (low bit used; true when shifting from neutral to 1st gear so `NumGearChanges` is not incremented; `x2=0` dummy).
- returns void.

Behavior:
```c
redlineTouched (+0x8c) = 0;
shouldShowLateMessage (+0x8d) = 0;
shiftTimer (+0x94) = 0;
RPMregion (+0x2c) = 5; oldRPMRegion (+0x30) = 5;   // one 64-bit store 0x0000000500000005 at +0x2c
if (FireGearChangeUpEvent (+0x10) != null) invoke with old rating (+0x28)
if (!fromNeutral) NumGearChanges (+0x34)++;
switch (gearChangeRating(+0x28)):
  case 3: DidGreatLaunch (+0x38)=1;
  case 6: NumEarlyChanges (+0x40)++;
  case 7: NumGoodChanges (+0x44)++;
  case 8: NumPerfectChanges (+0x3c)++;
  case 9: NumLateChanges (+0x48)++;
  default: DidGreatLaunch (+0x38)=0;
FireGearSounds(gcl);          // 0x7f6d74; only plays for human/local competitor
CalculateOptimalShiftPoint(gcl); // 0x7f6f04; updates RPMforPerfectShift (+0x7c)
```

### `CarPhysics.HandleInputs` @ `0x748780` upshift path
Fields of `CarPhysics` used:
```text
+0x28 mDriverInputs (inline DriverInputs struct: +0x28 Throttle float,
      +0x2c GearChangeUp bool, +0x2d GearChangeDown bool, +0x2e Nitrous bool)
+0x38 mEngine
+0x40 mGearBox
+0x48 mWheels
+0x50 GearChangeLogic
+0xdc ableToStart
```
At asm `0x748870..0x74896c`:
1. Check `mDriverInputs.GearChangeUp (+0x2c) && ableToStart (+0xdc)`.
2. Optional pre-change event veto: `CarPhysics.DoPreChangeGearUpEvent(this, CurrentChangeGearRating())` @ `0x747460`; if event list says veto (`sub_1095270`), return. (No subscribers in normal gameplay; only tutorial/lesson scripts potentially block shifts.)
3. `if (GearBox.GearShiftUp(gearbox, 0) & 1)`:
   - `Engine.set_BustingTheEngine(engine, false)` (`0x5d3c9c`, call site sets `x0=engine,x1=0,x2=0`)
   - `isFromNeutral = (GearBox.CurrentGear == 1)` (after increment)
   - `GearChangeLogic.GearUp(gcl, isFromNeutral, 0)` (tail call at `0x74896c`).

**Therefore calling `GearShiftUp` alone is not enough** — it updates gear/clutch and engine/wheel force but does not reset the GCL redline timer, fire gear-change events/sounds, count perfect shifts, or recalculate optimal shift point. A direct auto-shift must call the same sequence as `HandleInputs`:
```c
if (GearShiftUp(gearbox, 0)) {
    Engine_set_BustingTheEngine(engine, false);   // matches HandleInputs
    int fromNeutral = (gearbox->mCurrentGear == 1);
    GearChangeLogic_GearUp(gcl, fromNeutral, 0);
}
```
(Skipping `DoPreChangeGearUpEvent` is intentional/acceptable; if exact tutorial behavior is needed, replicate the pre-event veto check. Auto-shift bypasses `mDriverInputs.GearChangeUp`, which is fine.)

## A.3 Hook plan A — recommended: hook `GearChangeLogic.CalculateChangeGearRating` entry

Address: **`0x7f6308`**
Original first instruction bytes: **`08 2c 40 b9`** (`b9402c08` = `ldr w8, [x0, #0x2c]`)
ABI: `x0 = GearChangeLogic* this`; returns void. Called only from two sites in `OrderedUpdate`:
- `0x7f5ecc` — neutral/launch branch (skip because gearbox currentGear == 0)
- `0x7f5f1c` — race branch (desired)

Install as a normal function-entry inline hook (Dobby/ShadowHook style, replacing the first instruction(s) and calling original via trampoline). Since the function's return is a tail-call to `FireRPMRegionEvents` (`b 0x7f6794`), the original pointer returned by the hook library must execute the original function body (trampoline) and return normally to the wrapper.

C-like replacement:
```c
typedef void (*CalcRatingFn)(void* gcl);
static CalcRatingFn orig_CalcChangeGearRating;

static inline void* il2cpp_base(void); // from dladdr(&some_sym_in_libil2cpp) or /proc/self/maps

// Optional: get the human car so AI cars are not auto-shifted too.
// CompetitorManager singleton: metadata usage cell at base+0x18af978 -> Il2CppClass* -> +0xa0 static_fields -> Instance (+0)
static void* get_local_human_carphysics(uintptr_t base) {
    void* slot = *(void**)(base + 0x18af978);
    if (!slot) return NULL;
    void* klass = *(void**)slot;                 // metadata usage cell holds Il2CppClass*
    if (!klass) return NULL;
    void* statics = *(void**)((char*)klass + 0xa0);
    if (!statics) return NULL;
    void* mgr = *(void**)statics;                // CompetitorManager.Instance (static offset 0)
    if (!mgr) return NULL;
    // CompetitorManager.get_LocalCompetitor @ base+0x848b88 (x0=mgr, x1=0)
    void* (*getLocal)(void*, uint64_t) = (void*(*)(void*,uint64_t))(base + 0x848b88);
    void* local = getLocal(mgr, 0);
    if (!local) return NULL;
    // RaceCompetitor.get_CarPhysics @ base+0x89d818 is just: ldr x0,[x0,#0x10]; ret
    return *(void**)((char*)local + 0x10);
}

static int g_autoPerfectShift = 1; // mod menu toggle

static void hook_CalculateChangeGearRating(void* gcl) {
    orig_CalcChangeGearRating(gcl);             // computes rating/region/thresholds

    if (!g_autoPerfectShift || !gcl) return;

    // Must be the race (non-neutral) path:
    if (*(int32_t*)((char*)gcl + 0x28) != 8) return;   // Perfect
    if (*(int32_t*)((char*)gcl + 0x2c) != 3) return;   // RPMRegion.Now (sanity)

    void* car = *(void**)((char*)gcl + 0xa0);          // GCL->CarPhysics
    if (!car) return;

    // Optional player-only gate. If resolution fails, allow (safe during race).
    uintptr_t base = (uintptr_t)il2cpp_base();
    void* humanCar = get_local_human_carphysics(base);
    if (humanCar && humanCar != car) return;

    void* gearBox = *(void**)((char*)car + 0x40);      // CarPhysics->mGearBox
    if (!gearBox) return;

    // OrderedUpdate race branch is only entered when clutch == 1 and currentGear != 0;
    // guard anyway (gear == 0 is launch branch, top gear is filtered by GearShiftUp).
    int curGear = *(int32_t*)((char*)gearBox + 0x28);
    if (curGear < 1) return;
    float clutch = *(float*)((char*)gearBox + 0x38);
    if (clutch < 1.0f) return;

    typedef uint64_t (*GearShiftUpFn)(void*, uint64_t);
    typedef void (*EngineSetBustingFn)(void*, uint64_t, uint64_t);
    typedef void (*GearUpFn)(void*, uint64_t, uint64_t);

    GearShiftUpFn gearShiftUp = (GearShiftUpFn)(base + 0x7f4118);
    if (!(gearShiftUp(gearBox, 0) & 1)) return;        // top gear / rejected

    void* engine = *(void**)((char*)car + 0x38);       // CarPhysics->mEngine
    if (engine)
        ((EngineSetBustingFn)(base + 0x5d3c9c))(engine, 0, 0); // Engine.set_BustingTheEngine(false)

    int newGear = *(int32_t*)((char*)gearBox + 0x28);
    ((GearUpFn)(base + 0x7f6a68))(gcl, (uint64_t)(newGear == 1), 0); // GearChangeLogic.GearUp
}
```

Why this works:
- In the launch branch (`gear==0`) our `curGear < 1` guard prevents any shift.
- In the race branch, `rating==8` can only be produced when `perfectStart <= normalisedRPM <= perfectEnd`, so the upshift happens in the exact perfect window, before the redline timer logic runs.
- `GearUp` uses rating 8 -> increments `NumPerfectChanges` (+0x3c), resets `redlineTouched/shouldShowLateMessage/shiftTimer`, puts `RPMregion/oldRPMRegion=5`, fires events, plays perfect-shift sound (human only), and updates `RPMforPerfectShift` for the next gear.
- After returning to `OrderedUpdate` at `0x7f5f20`, it compares `Engine.CurrentRPM` with `RedLineRPM`; `redlineTouched` was just zeroed and RPM is below redline, so the function returns cleanly.
- No recursion: `GearShiftUp`/`GearUp` never call `CalculateChangeGearRating`.

## A.4 Hook plan A — alternative exact post-call point in `OrderedUpdate`

If you prefer to hook only the race branch after `CalculateChangeGearRating` returns:

Address: **`0x7f5f20`** (immediately after `0x7f5f1c: bl 0x7f6308`)
Original instruction bytes: **`74 52 40 f9`** (`f9405274` = `ldr x20, [x19, #0xa0]`)
Next instruction at `0x7f5f24`: `b5000054` (`cbnz x20, 0x7f5f2c`).

Register context at `0x7f5f20`:
- `x19` = `GearChangeLogic* this` (callee-saved, preserved across the call to `CalculateChangeGearRating`)
- `x0` is NOT guaranteed to hold `this` after the call (tail-call to `FireRPMRegionEvents` clobbers caller-saved regs)
- `x29/x30`, `d8-d15` belong to `OrderedUpdate` frame; `x19` is the only live GPR across this point. Subsequent code reloads `x20`, `s8`, `s0`, etc.
- `sp` is 16-byte aligned in the function frame.

Also alternative: patch the `bl` at **`0x7f5f1c`** (bytes **`fb 00 00 94`**) to call a wrapper, because at that call site `x0 = x19 = GCL`; wrapper calls original `0x7f6308` and then runs the auto-shift logic. Note return address becomes `0x7f5f20`.

Inline patch requires a nearby trampoline (B/BL range ±128 MiB) or an inline-hook library. A mid-function asm thunk for `0x7f5f20`:

```asm
; Patched instruction at 0x7f5f20 becomes a B to this thunk (or Dobby inline hook at 0x7f5f20)
; On entry: x19 = GearChangeLogic*, x29/x30/d8-d15 callee-saved frame state.
hook_point_7f5f20:
    sub sp, sp, #0x120              ; keep SP 16-byte aligned
    stp x0,  x1,  [sp, #0x00]
    stp x2,  x3,  [sp, #0x10]
    stp x4,  x5,  [sp, #0x20]
    stp x6,  x7,  [sp, #0x30]
    stp x8,  x9,  [sp, #0x40]
    stp x10, x11, [sp, #0x50]
    stp x12, x13, [sp, #0x60]
    stp x14, x15, [sp, #0x70]
    stp x16, x17, [sp, #0x80]
    str x18,      [sp, #0x90]
    stp q0,  q1,  [sp, #0xa0]
    stp q2,  q3,  [sp, #0xb0]
    stp q4,  q5,  [sp, #0xc0]
    stp q6,  q7,  [sp, #0xd0]

    mov x0, x19                     ; GCL* arg for C helper
    bl  auto_perfect_shift_c        ; same logic as hook_CalculateChangeGearRating() above
                                    ; (no orig call needed here)

    ldp q6,  q7,  [sp, #0xd0]
    ldp q4,  q5,  [sp, #0xc0]
    ldp q2,  q3,  [sp, #0xb0]
    ldp q0,  q1,  [sp, #0xa0]
    ldr x18,      [sp, #0x90]
    ldp x16, x17, [sp, #0x80]
    ldp x14, x15, [sp, #0x70]
    ldp x12, x13, [sp, #0x60]
    ldp x10, x11, [sp, #0x50]
    ldp x8,  x9,  [sp, #0x40]
    ldp x6,  x7,  [sp, #0x30]
    ldp x4,  x5,  [sp, #0x20]
    ldp x2,  x3,  [sp, #0x10]
    ldp x0,  x1,  [sp, #0x00]
    add sp, sp, #0x120

    ldr x20, [x19, #0xa0]           ; original instruction f9405274
    b   0x7f5f24                    ; resume OrderedUpdate
```
Notes:
- The C helper obeys AAPCS64, so it preserves `x19-x28`, `x29/x30`, `d8-d15` (including `x19` and the `OrderedUpdate` frame). The thunk saves caller-saved GPR/FP regs anyway for safety; strictly only `x19` must survive and the subsequent code reloads everything else.
- If using a hook library at `0x7f5f20`, its replacement function/trampoline must handle `x19` as an implicit input; a normal 1-arg C replacement won't receive it (only `x0`), which is why the recommended hook is at `CalculateChangeGearRating` entry (`0x7f6308`) where `x0=this`.
- Do not patch a 4-byte `B` whose target is >±128 MiB from `0x7f5f20`; use a near trampoline/code cave or an inline-hook library that allocates near the module.

## A.5 Full field offsets used by A

`CarPhysics` (type idx 2746):
```text
+0x28 mDriverInputs        (inline DriverInputs: +0x28 Throttle float,
                            +0x2c GearChangeUp, +0x2d GearChangeDown, +0x2e Nitrous)
+0x30 <IsNetworkPlayer>
+0x38 mEngine
+0x40 mGearBox
+0x48 mWheels
+0x50 <GearChangeLogic>
+0x58 <HasHadWheelSpinStart>
+0x5c <CarTier>
+0x78 GearBoxData
+0x80 EngineData
+0x88 TireData
+0x90 ChassisData
+0x98 NitrousData
+0xb8 mDistanceTravelled        float
+0xbc <PreviousFrameDistanceTravelled> float
+0xc0 <Velocity>                float
+0xc8 <SpeedMS>                 float
+0xcc <PreviousFrameSpeedMS>    float
+0xd0 mPosition                 Vector3 (x+0xd0, y+0xd4, z+0xd8)
+0xdc ableToStart               bool
+0xe8 <OptimalLaunchRPM>        float
+0xf0 <SpeedMileStoneTimer>
+0xf8 <FrontendMode>            bool
+0xfc <NormalisedRPMForAudio>   float
+0x114 startTimer               bool
+0x128 GearShifts               List
+0x130 PreChangeGearUpEventDelegateList
```
`GearBox` (type idx 2753):
```text
+0x18 <GearBoxData>
+0x20 mCarPhysics
+0x28 mCurrentGear     int
+0x2c mPreviousGear    int
+0x30 <NumGears>       int
+0x34 mClutchDelay     float
+0x38 mClutch          float (0=shifting, 1=engaged)
+0x40 calculatedOptimalGearChangeMPHArray
```
`GearBoxData` (type idx 2768):
```text
+0x10 GearRatios (float[])
+0x18 DebugChangeGearAtMPH (float[])
+0x20 FinalGearRatio float
+0x24 RPMToShiftAutomatic float
+0x28 ClutchDelay float
+0x2c ClutchDelayFirstGear float
```
`GearChangeLogic` (type idx 2756) + inline `OutputState` (type 2757) as listed in §0:
```text
+0x10 FireGearChangeUpEvent (delegate)
+0x18 FireEnterRPMRegionEvent
+0x20 FireGearChangeDownEvent
+0x28 gearChangeRating int
+0x2c RPMregion int
+0x30 oldRPMRegion int
+0x34 <NumGearChanges> int
+0x38 <DidGreatLaunch> bool
+0x3c <NumPerfectChanges> int
+0x40 <NumEarlyChanges> int
+0x44 <NumGoodChanges> int
+0x48 <NumLateChanges> int
+0x4c state (OutputState inline, 0x1c bytes): 0x4c normalisedLightsNumber,
     0x50 earlyGearStartNumber, 0x54 goodGearStartNumber, 0x58 lateGearStartNumber,
     0x5c perfectGearStartNumber, 0x60 perfectGearEndNumber, 0x64 inNeutralGear
+0x68 launchGreenBand
+0x6c perfectLaunchBandFraction
+0x70 launchWindowLeadupBand
+0x74 okayLaunchBand
+0x78 slowStartBandMin
+0x7c RPMforPerfectShift
+0x80 leadUpToGearChangeBand
+0x84 goodGearChangeBand
+0x88 perfectGearChangeBandFraction
+0x8c redlineTouched bool
+0x8d shouldShowLateMessage bool
+0x90 RPMRangeReciprocal
+0x94 shiftTimer
+0x98 perfectShiftTimeTolerance
+0xa0 <CarPhysics>
```
`Engine` (type idx 2752) relevant:
```text
+0x18 mThrottle; +0x1c NitrousInput bool; +0x20 mCarPhysics;
+0x2c mCurrentRPM; +0x38 mEngineData; +0x70 TrueRedLineRPM;
+0x78 RedLineRPM; +0x7c IdleRPM; +0x5c bustingTheEngine
```

---

# B) Instant Win Race

## B.1 Race state flow and winner handling

`RaceController.FixedUpdate` @ `0x89e0ac` calls `RaceStateMachine.FixedUpdate` @ `0x7d8784` if static `PauseGame.paused` is false. `RaceStateMachine.FixedUpdate` dispatches to `current` state's vtable `FixedUpdate` slot (`*current + 0x170`).

State ids are assigned in `RaceStateMachine.Initialise` @ `0x7d8604` in order 1..7 for state objects `*dat_1869fd0, *dat_186e758, *dat_188e598, *dat_1864f08, *dat_188e058, *dat_18775c0, *dat_18a2608`. **State id 6 is `RaceStateEnd`** (confirmed: `RaceStateRace.FixedUpdate` calls `RaceStateMachine.SetState(machine, 6)` at `0x7d94cc`; `RaceController.EndRace` also `SetState(machine,6)`).

`RaceStateMachine` fields: `+0x10 controller`, `+0x18 states`, `+0x20 <current>`.
`RaceStateBase` fields (inherited): `+0x10 id int`, `+0x18 machine`.

### `RaceStateRace.Enter` @ `0x7d8d48`
- `humanPhys (+0x20) = CompetitorManager.LocalCompetitor.RaceCompetitor.CarPhysics` (calls `0x848b88` -> `0x89d818`).
- If `CompetitorManager.OtherCompetitor` exists: `aiPhys (+0x28) = its CarPhysics`; `aiTimer (+0x38) = aiPhys.SpeedMileStoneTimer`.
- `humanTimer (+0x30) = humanPhys.SpeedMileStoneTimer`.
- `camSeqGo (+0x58)`.
- `raceDistance (+0x40)`:
  - if `RaceEventInfo.CurrentEvent` exists: `dat_129e7b8[event.IsHalfMile]` = `{402.325f, 804.650f}`
  - else fallback `0x43c9299a` = `402.325f`.
- `raceStarted (+0x60)=0`, `humanTimeSet (+0x50)=0`, `aiTimeSet (+0x51)=0`, `finishTimer (+0x54)=0`.

### `RaceStateRace.FixedUpdate` @ `0x7d8fd0` (asm `b_RSR_dis1.txt` / `b_RSR_dis2.txt`)
Key logic/order:
1. `0x7d9010`: if `raceStarted (+0x60)==0`: set true and fire `RaceStarted` event (`RaceEvents.FireEvent` via `RaceController.Events`).
2. `0x7d9068..0x7d908c`: `CompetitorManager.UpdateRaceFixedUpdate` -> `LocalCompetitor.UpdateRaceFixedUpdate` -> `CarPhysics.RunCarPhysics` for cars. This updates physics, `CarPhysics.mDistanceTravelled (+0xb8)`, and `SpeedMileStoneTimer.OrderedUpdate` (sets `mQuarterMileTime +0x2c`, `mHalfMileTime +0x30`, `SpeedAtQuarter +0x40`, `SpeedAtHalf +0x44` when distance crosses 402.325 / 804.65).
3. `0x7d90f4..0x7d9108`: reads `humanPhys.get_DistanceTravelled()` into `s8`; `s9 = raceDistance (+0x40)`.
4. `0x7d9110..0x7d9124`: if `humanTimeSet (+0x50)==0` and `humanDist > raceDistance`:
   - checks PauseGame paused flag (`*dat_18ae2d8` static class; if paused calls `PauseGame.UnPause 0x787cb0` and returns)
   - sets `humanTimeSet (+0x50)=1`
   - picks `humanTimer + (CurrentEvent.IsHalfMile ? 0x30 : 0x2c)` (i.e. `mHalfMileTime` / `mQuarterMileTime`) and stores it to `humanFinishTime (+0x44)`
   - `RaceHUDAnimator.DismissHUD` (`0x89e864`).
5. `0x7d9258`: if `humanTimeSet (+0x50)!=0`:
   - reads `aiPhys (+0x28)`; if aiPhys exists (`Object.op_Implicit` check `0x111e820`):
     - `v10 = CurrentEvent.IsHalfMile` (event+0x5c)
     - `finishTimer (+0x54) += Time.fixedDeltaTime` (`0x112906c`)
     - `aiDist = aiPhys.get_DistanceTravelled()`
     - if `finishTimer <= 0.2f` (`dat_129d048 = 0.2f`): if `aiDist > raceDistance`, set `aiTimeSet=1`, copy aiTimer time/speed to `aiFinishTime (+0x48)` / `aiFinishSpeed (+0x4c)`; then jump to label.
     - if `finishTimer > 0.2f`: if `aiDist < raceDistance`, `aiFinishTime (+0x48) = CalculateEstimatedAIFinishTime(a0, ...)` and `aiTimeExtrapolated (+0x52)=1`; else copy aiTimer time/speed.
   - sets `aiTimeSet (+0x51)=1` (label `0x7d9478`; for no-AI case also sets it).
6. `0x7d9480`: if `humanDist > raceDistance` AND `humanTimeSet (+0x50)` AND `aiTimeSet (+0x51)`:
   - `RaceComplete(a0)` (`0x7d95ec`)
   - `RaceStateMachine.SetState(machine (+0x18), 6)` (`0x7d5b94`) -> enters `RaceStateEnd`.

`RaceStateRace.CalculateEstimatedAIFinishTime` (`0x7d94e8`) tail-calls `CarPhysicsCalculations.ExtrapolateApproximateFinishTime` (`0x749108`), which uses `aiPhys.mDistanceTravelled (+0xb8)`, `SpeedMS (+0xc8)`, `PreviousFrameSpeedMS (+0xcc)`, `SpeedMileStoneTimer` current time (`+0x20`), acceleration clamped via constants at `0x129d038/0x129d03c`; with AI moving it returns a positive race time (~normal race duration), much larger than a tiny forced human finish time.

### `RaceStateRace.RaceComplete` @ `0x7d95ec`
Builds `RaceResultsData` You object (`v29`), via `RaceResultsTracker.set_You` (`0x8b9e40`):
- Winner flag: `v81 = RaceTimesManager.IsPlayerRaceTimeWinner(humanFinishTime, ..., &aiFinishTime, ...)` (`0x7da76c`) if `aiTimer (+0x38)` exists; otherwise `v81 = 1`.
  - Normal branch of `0x7da76c`: `return humanTime <= aiTime;` (with a 0.001f near-tie snap and event-specific adjustment); so humanFinishTime=0.001f wins against any normal/extrapolated AI time >0.001f.
  - Stored at `RaceResultsData.IsWinner (+0x10)`.
- `RaceResultsData` offsets (type 3418):
```text
+0x10 IsWinner bool          (from v81)
+0x14 RaceTime float         (= a0->humanFinishTime +0x44)
+0x1c TopRaceSpeedMPH        (= humanPhys.MaxSpeedMPH)
+0x28 SpeedWhenCrossingFinishLine (= humanTimer+0x40/0x44)
+0x2c Nought60Time, +0x30 Nought100Time
+0x34 WheelSpinDistance
+0x38 NumberOfChanges, +0x3c NumberOfEarlyChanges, +0x40 NumberOfGoodChanges,
+0x44 NumberOfOptimalChanges (= NumPerfectChanges), +0x48 NumberOfLateChanges
+0x4c GreatLaunch, +0x4d UsedNitrous, +0x4e HadBoostNitrousAvailable
+0x50 CarTierEnum, +0x54 PerformancePotential, +0x58 TimeWasExtrapolated,
+0x5c EventID
```
- Fires `RaceResultsTracker.set_You(v29)` and `set_Them(v66)` (AI mirror result) via `0x8b9e40`/`0x8b98d4`, fires events, updates profile distance counters (`ActiveProfile` + `humanPhys.DistanceTravelled`), etc.

### `RaceStateEnd`
Fields (type 3428, base RaceStateBase):
```text
+0x18 machine (base)
+0x20 bestRaceTimeText
+0x28 timer float
+0x2c showResults bool
+0x2d triggeredWinLose bool
+0x2e shownTaunt bool
+0x30 MusicToPlay int
```
- `RaceStateEnd.Enter` @ `0x7d5f20`: `timer=0`, `showResults=1`, `triggeredWinLose=0`; `NitrousTutorial.EndOfRace`; time scale `sub_89853c(1.0f)`; `MusicToPlay = get_You().IsWinner ? 9 : 10`; sets a tutorial-ish flag.
- `RaceStateEnd.FixedUpdate` @ `0x7d60f8`: `timer += deltaTime`; returns while `timer < 0.1f` (`dat_129d04c`). On first tick >=0.1s reads `RaceResultsTracker.get_You()` (`0x8b5b74`) -> `IsWinner (+0x10)` and fires win/lose music/SFX/metrics, sets `triggeredWinLose=1`. At `timer >= 2.0f`, calls `RaceStateEnd.FinishRace` (`0x7d67d0`) if `showResults (+0x2c)` is set (unless a tutorial/lesson blocks).
- `FinishRace` @ `0x7d67d0`: calls `PlayerProfile.RaceCompleted(ActiveProfile, RaceResultsTracker.get_You(), RaceResultsTracker.get_Them())` at `0x6168ec` (uses `You.IsWinner` for rewards/progression), then calls `RaceStateEnd.LaunchRaceResultsScreen` (`0x7d735c`) or returns to frontend (`RaceController.BackToFrontend 0x89e8e0`) as normal.

`RaceController.RaceIsRunning` @ `0x89ba94` is a static getter returning `*(bool*)(RaceController.static_fields + 8)` (field `raceIsRunning +0x8`). It is set true/false by `RaceController.SetRaceRunning(bool)` @ `0x89e870`; it is only informational for our hook and does not need modification.

`CSRPostRaceScreen.DidPlayerWin` @ `0x5b4f4c` reads the global win result (via a static result object/flag) — with the normal `RaceComplete` flow `RaceResultsTracker.You.IsWinner==true`, so it naturally reports a win; no need to patch it.

## B.2 Recommended instant win hook

Best approach: **force the human finish fields early in `RaceStateRace.FixedUpdate`**, then let the game's own flow (`RaceComplete` -> `RaceStateEnd` -> `FinishRace` -> `PlayerProfile.RaceCompleted` -> results screen) process the win and rewards normally. Do **not** call `RaceComplete`/`SetState(6)` directly (would skip result construction/events), and do not just zero AI distance (still requires human to finish normally).

Hook point: **`RaceStateRace.FixedUpdate` entry `0x7d8fd0`**
Original first instruction bytes: **`eb 2b bb 6d`** (`6dbb2beb` = `stp d11, d10, [sp, #-0x50]!`)
Signature: `void RaceStateRace_FixedUpdate(RaceStateRace* this)` (`x0=this`).

Use a normal function-entry hook (Dobby/ShadowHook replacement) and call the original via trampoline. C replacement:
```c
typedef void (*RaceStateRaceFixedUpdateFn)(void* self);
static RaceStateRaceFixedUpdateFn orig_RaceStateRace_FixedUpdate;
static int g_instantWin = 0;          // mod menu toggle
static float g_forcedFinishTime = 0.001f; // small positive time; must be <= AI time

static void hook_RaceStateRace_FixedUpdate(void* self) {
    if (g_instantWin && self) {
        char* rsr = (char*)self;
        void* human = *(void**)(rsr + 0x20);       // RaceStateRace.humanPhys
        if (human && *(uint8_t*)(rsr + 0x50) == 0) { // !humanTimeSet
            float raceDist = *(float*)(rsr + 0x40);
            // Force CarPhysics.mDistanceTravelled above raceDistance.
            // (must be strictly > raceDistance in float; +0.01 is safely representable at ~400/800)
            float cur = *(float*)((char*)human + 0xb8);
            if (cur <= raceDist) {
                *(float*)((char*)human + 0xb8) = raceDist + 0.01f;
            }
            // Prevent SpeedMileStoneTimer.OrderedUpdate from deriving a bogus/negative
            // finish time from the forced distance when speed is ~0 at race start.
            void* timer = *(void**)(rsr + 0x30);   // humanTimer (SpeedMileStoneTimer)
            if (timer) {
                *(float*)((char*)timer + 0x2c) = g_forcedFinishTime; // mQuarterMileTime
                *(float*)((char*)timer + 0x30) = g_forcedFinishTime; // mHalfMileTime
                // optional: fill SpeedAtQuarter/Half (+0x40/+0x44) from current SpeedMS*2.23694
                float speedMS = *(float*)((char*)human + 0xc8);
                *(float*)((char*)timer + 0x40) = speedMS * 2.23694f;
                *(float*)((char*)timer + 0x44) = speedMS * 2.23694f;
            }
            // Mark human as having finished with a tiny positive race time.
            // RaceStateRace.FixedUpdate then skips the crossing block, lets the AI block
            // run/extrapolate aiFinishTime after 0.2s, then calls RaceComplete + SetState(6).
            *(float*)(rsr + 0x44) = g_forcedFinishTime; // humanFinishTime
            *(uint8_t*)(rsr + 0x50) = 1;                // humanTimeSet
        }
    }
    orig_RaceStateRace_FixedUpdate(self);
}
```
Why setting at entry works even though physics runs later in the function:
- `RaceStateRace.FixedUpdate` uses `humanPhys.mDistanceTravelled` in `RaceStateRace` logic after `CompetitorManager.UpdateRaceFixedUpdate` runs physics. Physics (`CarPhysics.IntegrateEuler` @ `0x7489a8`) only does `mPreviousFrameDistanceTravelled = mDistanceTravelled; mDistanceTravelled += Velocity*dt`, so `raceDist+0.01` stays > `raceDist`.
- Because `humanTimeSet` is already 1 before the function reads it (`0x7d9098`/`0x7d9110`), it uses our `humanFinishTime=0.001f` and skips copying from the timer; the crossing-line condition at `0x7d9480` (`humanDist > raceDistance && humanTimeSet && aiTimeSet`) is satisfied as soon as the AI block sets `aiTimeSet` (immediately if no AI, or after `finishTimer > 0.2s` via normal AI extrapolation).
- Setting both `SpeedMileStoneTimer.mQuarterMileTime/mHalfMileTime` to 0.001 avoids `SpeedMileStoneTimer.OrderedUpdate` (`0x6ff6b8`) overwriting them with `mTimer - (distance-threshold)/SpeedMS` (which could be negative/inf when SpeedMS≈0 at the first race frame). Note `SpeedMileStoneTimer.OrderedUpdate` only sets these if they equal `-1.0f`; pre-filling them blocks that.
- `RaceComplete` will call `IsPlayerRaceTimeWinner` with `humanFinishTime=0.001f` vs AI extrapolated time >0.2s+ (or no AI -> unconditional win), set `RaceResultsData.IsWinner=1`, `RaceTime=0.001f`, build all result stats, update `RaceResultsTracker.You`, and fire events.
- `RaceStateEnd` then uses `You.IsWinner` for win music/flow and after 2.0s `FinishRace` calls `PlayerProfile.RaceCompleted` with the real You/Them results, so cash/XP/event progression/rewards run through the normal win path.

If you prefer a mid-function hook after physics (at **`0x7d9090`**, just after `0x7d908c bl 0x849648 CompetitorManager.UpdateRaceFixedUpdate`), original instruction bytes **`f6 85 00 90`** (`900085f6` = `adrp x22, 0x1895000`) — note this is PC-relative, so if you relocate/inline-patch it you must fix up the ADRP (or use a hook library that relocates PC-relative instructions); register `x19 = RaceStateRace*`. The logic is identical (force `x19+0x20` CarPhysics `+0xb8` > `+0x40`, set `+0x44=0.001f`, `+0x50=1`, optionally set timer fields). However the entry hook at `0x7d8fd0` avoids mid-function PC-relative relocation and is recommended.

If you need a raw byte patch to disable a tutorial/lesson block in `FinishRace` or `RaceStateEnd`, don't do it: with the above hook the state machine and all flags proceed normally. `RaceController.raceIsRunning` stays correct; state transitions happen through `SetState(machine, 6)` inside `RaceStateRace.FixedUpdate`.

## B.3 Relevant offsets for B

`RaceStateRace` (type 3433, inherits `RaceStateBase` +0x10/+0x18):
```text
+0x10 id int
+0x18 machine (RaceStateMachine*)
+0x20 humanPhys (CarPhysics*)
+0x28 aiPhys (CarPhysics*)
+0x30 humanTimer (SpeedMileStoneTimer*)
+0x38 aiTimer (SpeedMileStoneTimer*)
+0x40 raceDistance float
+0x44 humanFinishTime float
+0x48 aiFinishTime float
+0x4c aiFinishSpeed float
+0x50 humanTimeSet bool
+0x51 aiTimeSet bool
+0x52 aiTimeExtrapolated bool
+0x54 finishTimer float
+0x58 camSeqGo
+0x60 raceStarted bool
```
`SpeedMileStoneTimer` (type 2771):
```text
+0x10 SpeedMilestones (float[])
+0x18 mTimeToReachMilestone (float[])
+0x20 mTimer float
+0x24 mStarted bool
+0x28 mSpeedMileStoneIndex int
+0x2c mQuarterMileTime float   (init -1.0f; set on crossing 402.325m)
+0x30 mHalfMileTime float      (init -1.0f; set on crossing 804.65m)
+0x34 mMileTime float
+0x38 mCarPhysics
+0x40 SpeedAtQuarter float
+0x44 SpeedAtHalf float
+0x48 SpeedAtMile float
```
`RaceResultsData` (type 3418) and `RaceResultsTracker` (type 3420):
```text
RaceResultsData:
+0x10 IsWinner bool
+0x14 RaceTime float
+0x1c TopRaceSpeedMPH float
+0x28 SpeedWhenCrossingFinishLine float
+0x2c Nought60Time, +0x30 Nought100Time, +0x34 WheelSpinDistance
+0x38 NumberOfChanges, +0x3c NumberOfEarlyChanges, +0x40 NumberOfGoodChanges,
+0x44 NumberOfOptimalChanges, +0x48 NumberOfLateChanges
+0x4c GreatLaunch bool, +0x4d UsedNitrous bool, +0x4e HadBoostNitrousAvailable bool
+0x50 CarTierEnum, +0x54 PerformancePotential, +0x58 TimeWasExtrapolated bool,
+0x5c EventID int
RaceResultsTracker (static fields):
+0x00 Them, +0x08 Last, +0x10 Best, +0x18 _you,
+0x20 _carUsedToSetBest, +0x28 _wasBestHalfMile, +0x29 _wasDailyRace
```
`RaceController` (type 3415):
```text
+0x00 Instance (static offset 0)
+0x08 raceIsRunning (static bool at static_fields+8)
+0x18 RaceIsRestart, +0x20 Events, +0x28 raceStateMachine, +0x30 Inputs, +0x38 resetInputs
```
`RaceStateMachine` (type 3424): `+0x10 controller`, `+0x18 states`, `+0x20 current`.
`RaceStateEnd` (type 3428): `+0x10 id`, `+0x18 machine`, `+0x20 bestRaceTimeText`, `+0x28 timer`, `+0x2c showResults`, `+0x2d triggeredWinLose`, `+0x2e shownTaunt`, `+0x30 MusicToPlay`.

Useful constants in `.rodata`:
```text
0x129d048 = 0.2f    (AI extrapolation delay after human finish)
0x129d04c = 0.1f    (RaceStateEnd initial timer delay)
0x129e7b8 = 402.325f  (quarter mile raceDistance)
0x129e7bc = 804.65f   (half mile raceDistance)
0x129d4e4 = 402.325f  (SpeedMileStoneTimer quarter threshold)
0x129d958 = 804.65f   (SpeedMileStoneTimer half threshold)
0x129d0fc = 0.001f  (IsPlayerRaceTimeWinner tie tolerance)
```

---

## C) Quick summary of patch/hook addresses and original bytes

| Feature | Hook target | Address | Original bytes | Notes |
|---|---|---:|---|---|
| Auto perfect shift (recommended) | `GearChangeLogic.CalculateChangeGearRating` entry | `0x7f6308` | `08 2c 40 b9` (`ldr w8,[x0,#0x2c]`) | `x0=GCL*`, full-function hook, call orig via trampoline then run auto-shift logic |
| Auto perfect shift (alternative exact point) | after call in `GearChangeLogic.OrderedUpdate` | `0x7f5f20` | `74 52 40 f9` (`ldr x20,[x19,#0xa0]`) | `x19=GCL*`; needs asm thunk/read x19; execute original insn before returning to `0x7f5f24` |
| Auto perfect shift (alternative call wrapper) | `bl CalculateChangeGearRating` | `0x7f5f1c` | `fb 00 00 94` (`bl 0x7f6308`) | `x0=GCL*` at call; wrapper must call original and return to `0x7f5f20` |
| Upshift primitive | `GearBox.GearShiftUp` | `0x7f4118` | `f6 57 bd a9` | `x0=GearBox*`, returns bool in x0; call with `x1=0` |
| Upshift completion | `GearChangeLogic.GearUp` | `0x7f6a68` | `f4 4f be a9` | `x0=GCL*, x1=fromNeutral bool, x2=0` |
| Engine flag | `Engine.set_BustingTheEngine` | `0x5d3c9c` | `28 00 00 12` | `x0=Engine*, x1=0` |
| Instant win (recommended) | `RaceStateRace.FixedUpdate` entry | `0x7d8fd0` | `eb 2b bb 6d` (`stp d11,d10,[sp,#-0x50]!`) | `x0=RaceStateRace*`; full-function hook, call orig |
| Instant win (alternative mid-func) | after `CompetitorManager.UpdateRaceFixedUpdate` | `0x7d9090` | `f6 85 00 90` (`adrp x22,0x1895000`) | `x19=RaceStateRace*`; PC-relative ADRP needs relocation fixup |
| Winner check | `RaceTimesManager.IsPlayerRaceTimeWinner` | `0x7da76c` | — | compares `humanTime <= aiTime` with 0.001 tie tolerance |
| Race result builder | `RaceStateRace.RaceComplete` | `0x7d95ec` | `eb 2b b8 6d` | called by FixedUpdate when flags/distance condition true |
| End state | `RaceStateEnd.Enter` | `0x7d5f20` | `f4 4f be a9` | state id 6 |
| Reward/profile finish | `RaceStateEnd.FinishRace` | `0x7d67d0` | `f8 5f bc a9` | calls `PlayerProfile.RaceCompleted` `0x6168ec` |

No files `work/lib/arm64-v8a/libil2cpp.so` or APK were modified while producing this report.
