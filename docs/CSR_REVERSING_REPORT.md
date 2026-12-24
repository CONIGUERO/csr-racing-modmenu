# CSR Racing 5.1.5 — IL2CPP Reversing & Patching Report

This is a working report for future agents who need to modify `csr-racing-v5.1.5-freeiap.apk` again. It covers the IL2CPP layout, useful addresses, the two systems reversed here (gear-shift timing and Daily Battle clock status), Android packaging pitfalls, and the practical workflow that worked on this device.

Target was treated as an owned/abandoned offline game. The server is dead, so all findings are based on static analysis plus local runtime testing.

---

## 1. Target summary

| Item | Value |
|---|---|
| APK | `csr-racing-v5.1.5-freeiap.apk` |
| Package | `com.naturalmotion.csrracing` |
| Version | `5.1.5`, versionCode `20251202` |
| minSdk / targetSdk | 21 / 35 |
| Unity | 2017.4.40f1 (IL2CPP) |
| ABI | `arm64-v8a` |
| Main ELF | `lib/arm64-v8a/libil2cpp.so` (26,330,608 bytes) |
| Metadata | `assets/bin/Data/Managed/Metadata/global-metadata.dat`, version 24 |
| Extra | `libcscaller.so`, `assets/csr.dat`, huge `assets/csr.txt` |

`assets/csr.txt` (485,057,100 bytes) is itself a ZIP:

```text
main.20251202.com.naturalmotion.csrracing.obb   (stored)
androidoyunclub/
androidoyunclub/androidoyunclub
```

The inner `.obb` is another ZIP with 5,302 entries. It contains Unity AssetBundles and configuration assets:

```text
assets/AppDataRoot/asset_database_Default_Android
assets/AppDataRoot/AssetBundles/High/*.High.<n>
assets/AppDataRoot/AssetBundles/Low/*.Low.<n>
```

Useful config bundles:

```text
DailyBattleConfiguration.High.69
FlowConditionsConfiguration.High.29
ProgressionPopupsConfiguration.High.123
Localisation_EN.High.613
```

These are UnityFS bundles. They use LZMA blocks; see §9 for the decompression format.

---

## 2. Environment that worked

Termux on Android 14, aarch64:

```bash
pkg install python apktool apksigner
# apksigner pulls openjdk-21
```

Also used:

- `kuna` (decompiler) on PATH
- `objdump`, `readelf`, `unzip`
- Python 3
- `apksigner 37.0.0`
- `apktool 3.0.3-dirty`
- OpenJDK 21

Termux quirks encountered:

- `/tmp` did not exist. Use `work/` or `/data/data/com.termux/files/usr/tmp/opencode`.
- Termux has no root and no `adb`.
- `pm install` from Termux cannot install normally:
  - `/sdcard` paths fail with SELinux `fuse` context issues.
  - `/data/local/tmp` is not writable by Termux.
  - stdin install (`pm install -S ... -`) is rejected/permission-denied.
- Package installation therefore goes through the Android package installer UI, or an app cloner.
- `apksigner` includes no `zipalign` binary. Its `--alignment-preserved` / `--lib-page-alignment` options exist, but the original APK was already mostly unaligned and still installed.

---

## 3. IL2CPP metadata layout (v24)

Global metadata header starts with:

```text
0x0000: uint32 sanity = 0xFAB11BAF
0x0004: uint32 version = 24
```

Relevant offsets in this exact metadata file:

| Table | Offset | Size |
|---|---:|---:|
| String literals | `0x000110` | `0x0F9C8` |
| String literal data | `0x00FAD8` | `0x288D0` |
| Strings | `0x0383A8` | `0xA7B68` |
| Methods | `0x0FCCF8` | `0x1D2E50` |
| Parameters | `0x2F4688` | `0x73460` |
| Fields | `0x367AE8` | `0x5ABF0` |
| Type definitions | `0x3FCE28` | `0x7D9B8` |
| Images | `0x47D278` | `0x380` |

Important sizes:

- `MethodDefinition` = **56 bytes** (v24, not the common 40-byte layout).
- `TypeDefinition` = **104 bytes**.
- `FieldDefinition` = **16 bytes**.
- `ParameterDefinition` = **16 bytes**.
- `ImageDefinition` = **32 bytes**.

### MethodDefinition (56 bytes)

```c
struct MethodDef {
    int32 nameIndex;
    int32 declaringType;
    int32 returnType;
    int32 parameterStart;
    int32 customAttributeIndex;
    int32 genericContainerIndex;
    int32 methodIndex;          // index into CodeRegistration.methodPointers
    int32 invokerIndex;
    int32 delegateWrapperIndex;
    int32 rgctxStartIndex;
    int32 rgctxCount;
    uint32 token;
    uint16 flags;
    uint16 iflags;
    uint16 slot;
    uint16 parameterCount;
};
```

`methodIndex == 0xFFFFFFFF` means no direct method pointer (generic/shared implementation). Non-generic methods use `0..31952` in this build.

### TypeDefinition (104 bytes)

Field order:

```text
nameIndex, namespaceIndex, customAttributeIndex,
byvalTypeIndex, byrefTypeIndex,
declaringTypeIndex, parentIndex, elementTypeIndex,
rgctxStartIndex, rgctxCount,
genericContainerIndex, flags,
fieldStart, methodStart, eventStart, propertyStart,
nestedTypesStart, interfacesStart, vtableStart, interfaceOffsetsStart,
method_count, property_count, field_count, event_count,
nested_type_count, vtable_count, interfaces_count,
interface_offsets_count, bitfield, token
```

### Images (32 bytes)

```c
struct ImageDef {
    int32 nameIndex;
    int32 assemblyIndex;
    int32 typeStart;
    int32 typeCount;
    int32 exportedTypeStart;
    int32 exportedTypeCount;
    int32 entryPointIndex;
    uint32 token;
};
```

Image table has 28 assemblies. The two important ones:

- `Assembly-CSharp-firstpass.dll`: types 2267..2659
- `Assembly-CSharp.dll`: types 2660..4946

Most gameplay classes are in `Assembly-CSharp.dll`.

### Field offsets

`Il2CppMetadataRegistration.fieldOffsets` is at `0x1915248` in this binary.
It is an array of pointers, one per type definition. Each pointer points to an array of `int32` field offsets for that type.

Use this to avoid guessing field layout:

```python
field_offsets_ptr = read_u64(0x1915248 + type_index * 8)
offset = read_i32(field_offsets_ptr + field_index * 4)
```

This revealed exact offsets such as:

```text
PlayerProfileData.DailyBattlesDoneToday              0x110
PlayerProfileData.DailyBattlesLastEventAt            0x118 (DateTime)
PlayerProfileData.DailyBattlesConsecutiveDaysCount   0x128
PlayerProfileData.DailyBattlesWonLast                0x12c
PlayerProfileData.UTCLastClockChange                 0x360
PlayerProfileData.UnconfirmedDailyBattleResults      0x570
PlayerProfileData.DailyBattleGoldConfirmed           0x578
PlayerProfileData.DailyBattleCashConfirmed           0x57c
PlayerProfileData.DailyBattleRewardsRemoved          0x580
```

EventPane offsets:

```text
TimerText                         0x110
DailyBattleTimerText               0x118
TimerTitle                         0x120
TimerTitleText                     0x128
LockedRaceButton                   0x130
RestrictionPanel                   0x1b0
EventData                          0x1f0
_dailyBattleEvent                  0x234
_isDailyBattleEventAvailable       0x235
m_DailyBattleNextDayTimerTitleText 0x238
m_DailyBattleThisDayTimerTitleText 0x240
m_DailyBattleLastUpdate            0x268
m_RaceStarted                      0x278
```

GearChangeLogic offsets:

```text
gearChangeRating                   0x28
RPMregion                          0x2c
oldRPMRegion                       0x30
NumGearChanges                     0x34
DidGreatLaunch                     0x38
NumPerfectChanges                  0x3c
NumEarlyChanges                    0x40
NumGoodChanges                     0x44
NumLateChanges                     0x48
state (OutputState)                0x4c
launchGreenBand                    0x68
perfectLaunchBandFraction          0x6c
launchWindowLeadupBand             0x70
okayLaunchBand                     0x74
slowStartBandMin                   0x78
RPMforPerfectShift                 0x7c
leadUpToGearChangeBand             0x80
goodGearChangeBand                 0x84
perfectGearChangeBandFraction      0x88
redlineTouched                     0x8c
shouldShowLateMessage              0x8d
RPMRangeReciprocal                 0x90
shiftTimer                         0x94
perfectShiftTimeTolerance          0x98
CarPhysics                         0xa0
```

---

## 4. Mapping IL2CPP methods to code addresses

The important tables in `libil2cpp.so`:

| Item | Address |
|---|---:|
| `CodeRegistration.methodPointersCount` | `0x1853408` |
| `CodeRegistration.methodPointers` | `0x17EC1C0` |
| method pointer count | `31953` |
| metadata field-offset array | `0x1915248` |

Mapping:

```text
metadata method.methodIndex -> 0x17EC1C0 + methodIndex * 8 -> code address
```

Validation: all 31,953 method addresses fall inside `.text` and inside one of the ranges in `SymbolMap-ARM64`.

`SymbolMap-ARM64` format:

```text
uint32 count = 72032
repeat count:
    uint64 address
    uint32 size
```

It is sorted by address and is useful for function boundaries, but it does **not** contain names. Names come from metadata.

### Reusable artifacts from this session

```text
work/method_map.txt          address <TAB> fully-qualified method name
work/method_map.json         same mapping as JSON
work/key_addrs.txt           selected gameplay methods with addresses
work/rebuild_apk.py          raw-copy APK rebuild replacing libil2cpp.so
work/replace_apk_entry.py    raw-copy APK rebuild replacing one entry
work/clone_manifest.py       binary AXML package-rename helper
work/libil2cpp.dailybattle-patched.so
```

`method_map.txt` is version-specific. Regenerate if the binary changes.

### Kuna usage

Batch-decompile selected method addresses:

```bash
printf '0x7f5d18\n0x7f6a68\n0x7f6308\n' > addrs.txt
kuna decompile-all work/lib/arm64-v8a/libil2cpp.so \
  --addr @addrs.txt --mode reliable --max-fn-seconds 90
```

Single function:

```bash
kuna decompile work/lib/arm64-v8a/libil2cpp.so 0x7f6308 --addr
```

Kuna was very reliable on these small IL2CPP methods. For big methods it may truncate at no-return-looking calls; cross-check with `objdump` when semantics matter.

### Old IL2CPP ABI gotcha

This Unity 2017 build has an old generated-method ABI:

- Static methods often have a placeholder leading argument in `x0` (usually `0`).
- Metadata parameters can appear starting at `x1`.
- The hidden trailing `RuntimeMethod*` argument is often ignored.
- Instance methods use `x0 = this`, parameters from `x1`.

This is why some decompiled calls look like they have an extra dummy first argument, e.g. `sub_73ceb4` and the `CarGearChangeLightRangesData` methods. Do not assume the first decompiler argument is a real managed parameter; verify with metadata parameter names/types and with the call site.

---

## 5. Gear-shift timing logic (for wider gameplay work)

Namespace/class names are empty in metadata for these gameplay types, but the classes/method symbols are:

### Key methods

```text
0x7f5594  GearChangeLogic..ctor
0x7f5c5c  GearChangeLogic.Setup
0x7f5cf0  GearChangeLogic.Reset
0x7f5d18  GearChangeLogic.OrderedUpdate
0x7f5fe8  GearChangeLogic.CalculateForLaunch
0x7f6308  GearChangeLogic.CalculateChangeGearRating
0x7f63b8  GearChangeLogic.CalculateLaunchGearRating
0x7f6500  GearChangeLogic.CalculateWheelSpinStart
0x7f65d8  GearChangeLogic.CalculateForRace
0x7f6794  GearChangeLogic.FireRPMRegionEvents
0x7f6a68  GearChangeLogic.GearUp
0x7f7024  GearChangeLogic.GearDown
0x7f6d74  GearChangeLogic.FireGearSounds
0x7f6f04  GearChangeLogic.CalculateOptimalShiftPoint
```

GearBox:

```text
0x7f3da8  get_CurrentGear
0x7f3db8  get_NumGears
0x7f3e04  GearRatio
0x7f3e9c  get_IsGearShifting
0x7f3f04  CalculatedOptimalGearChangeMPHArray
0x7f3fa4  get_IsInNeutral
0x7f4074  UpdateClutch
0x7f4118  GearShiftUp
0x7f4220  GearShiftDown
```

CarPhysics:

```text
0x748310  RunCarPhysics
0x748780  HandleInputs
0x747eec  ResetPhysics
```

AI:

```text
0x11fc568 AIRacingBehaviour..ctor
0x11fc598 AIRacingBehaviour.Update
0x11fc648 AIRacingBehaviour.ShallWeChangeGear
0x11fc594 AIRacingBehaviour.Begin
```

### Frame order

`CarPhysics.RunCarPhysics()` calls:

```text
HandleInputs
Engine.OrderedUpdate
GearBox.OrderedUpdate -> UpdateClutch
Wheels.OrderedUpdate
GearChangeLogic.OrderedUpdate
```

`HandleInputs` calls `GearBox.GearShiftUp/Down`; if the gearbox accepts the shift, it calls `GearChangeLogic.GearUp/GearDown`.

### Gearbox clutch gating

- `GearShiftUp` rejected at top gear.
- Rejected if already shifting (`Clutch != 1`) unless leaving neutral.
- Sets `Clutch = 0`; delay = `ClutchDelayFirstGear` from neutral, else `ClutchDelay`.
- `UpdateClutch`: `Clutch = clamp01(Clutch + deltaTime / delay)`.
- `GearChangeLogic.OrderedUpdate` suppresses ratings/lights while `Clutch < 1`.

### Rating enums

```csharp
GearChangeRating {
  SlowLaunch=0, OkayLaunch=1, GoodLaunch=2, PerfectLaunch=3,
  WheelspinLaunch=4, VeryEarly=5, Early=6, Good=7,
  Perfect=8, Late=9, NotSet=10
}

RPMRegion {
  NotReady=0, NearlyReady=1, Ready=2, Now=3, Late=4, NotSet=5
}
```

### Race thresholds

`CalculateOptimalShiftPoint` derives `RPMforPerfectShift` from:

```text
optimalMPH = GearBox.calculatedOptimalGearChangeMPHArray[currentGear-1]
m/s        = optimalMPH * 0.44722718
wheelRPM   = m/s * 60 / (2*pi*TireData.WheelRadius)
RPMtarget  = wheelRPM * GearBox.CombinedGearRatio
```

`CalculateForRace` then:

```text
if target + goodGearBand*perfectFraction > Engine.RedLineRPM - 10:
    target = (RedLineRPM - 10) - goodGearBand*perfectFraction

earlyStart   = (target - goodBand/2 - leadUp - idleRPM) * reciprocal
goodStart    = (target - goodBand/2 - idleRPM) * reciprocal
perfectStart = (target - goodBand*perfectFraction/2 - idleRPM) * reciprocal
perfectEnd   = (target + goodBand*perfectFraction/2 - idleRPM) * reciprocal
lateStart    = (target + goodBand/2 - idleRPM) * reciprocal
```

Normalized RPM is `(CurrentRPM - IdleRPM) / (RedLineRPM - IdleRPM)`.

`CalculateChangeGearRating`:

- `n > lateStart` or `shouldShowLateMessage` -> `Late`, region `Late`.
- `n > goodStart` -> `Good`, region `Now`; inside perfect band -> `Perfect`.
- `n > earlyStart` -> `Early`; region is `Ready` past 66% of early→good band, else `NearlyReady`.
- otherwise -> `VeryEarly`, region `NotReady`.

Redline timer:

- If `CurrentRPM >= Engine.RedLineRPM`, set `redlineTouched`.
- While touched (until a shift), `shiftTimer += deltaTime`.
- Once `shiftTimer > 0.5f`, set `shouldShowLateMessage = true`, forcing `Late` next frame.

### Launch thresholds

`CalculateForLaunch` uses `CarPhysics.OptimalLaunchRPM` and config fields:

```text
B = GoodLaunchRPMWindow
p = LaunchPerfectBandFraction
L = LaunchWindowLeadupRPM
O = OkayLaunchBandByTier[tier]
M = MinSlowStartWindow

goodStart    = (OptimalLaunchRPM - B/2 - idleRPM) * reciprocal
lateStart    = (OptimalLaunchRPM + B/2 - idleRPM) * reciprocal
perfectStart = (OptimalLaunchRPM - B*p/2 - idleRPM) * reciprocal
perfectEnd   = (OptimalLaunchRPM + B*p/2 - idleRPM) * reciprocal

if ShouldShowOKStart(tier):
    earlyStart = max(M, OptimalLaunchRPM - B/2 - O - idleRPM) * reciprocal
else:
    earlyStart = (OptimalLaunchRPM - B/2 - L - idleRPM) * reciprocal
```

Launch rating:

- above `lateStart` -> `WheelspinLaunch`
- above `goodStart` -> `GoodLaunch` / `PerfectLaunch`
- above `earlyStart` -> `OkayLaunch` if okay band configured, else `SlowLaunch`
- otherwise `SlowLaunch`

### Wheelspin mode

If `CarPhysics.HasHadWheelSpinStart`:

```text
normalized = clamp01(SpeedMPH / (TheoreticalMaxSpeedForThisGear * 2.236))
earlyStart=0.5, goodStart=0.8, perfectStart=0.825,
perfectEnd=0.875, lateStart=0.9
```

### AI shifting

`AIRacingBehaviour.ShallWeChangeGear()`:

```text
target = clamp(PeakPowerRPM - AIDriverData.RPMFromPeakPowerAtGearChange,
               0, EngineRedLineRPM - 30)
shift when CurrentEngineRPM > target
```

`AIRacingBehaviour.Update` sets throttle once `CurrentGear >= 1`, and nitrous when
`CurrentSpeedMPH >= FireMyNitrousAtThisMPH && HasNitrousAvailable`.

### Wider feature possibilities here

- Change shift windows / perfect band widths.
- Disable redline late timer.
- Make AI shift at a chosen RPM.
- Force automatic/manual clutch behavior.
- Unlock top gear / remove gearbox limits.
- Adjust launch/wheelspin scoring.

---

## 6. Daily Battle clock status and popup (the original task)

There are **two different** "CHECK YOUR CLOCK" paths. Do not confuse them.

### 6.1 Map-screen status indicator

`EventPane.UpdateDailyBattles()` at **`0x8BE1F0`** does:

```csharp
TimeSpan remaining = PlayerProfile.GetTimeUntilNextDailyBattle();
_isDailyBattleEventAvailable = (remaining == TimeSpan.Zero);

if (_dailyBattleEvent && !_isDailyBattleEventAvailable)
{
    timerTitleText.text = profile.GetIsNextDailyBattleAfterMidnight()
        ? m_DailyBattleNextDayTimerTitleText     // "Race Again Tomorrow!"
        : m_DailyBattleThisDayTimerTitleText;

    if (remaining < TimeSpan.Zero)
        dailyBattleTimerText.text =
            Localise("TEXT_DAILYBATTLE_CLOCK_CHEAT_MESSAGE_TITLE");
    else
        dailyBattleTimerText.text = FormatCountdown(remaining);
}
```

Localisation values:

```text
TEXT_DAILYBATTLE_CLOCK_CHEAT_MESSAGE_TITLE = "CHECK YOUR CLOCK"
TEXT_DAILYBATTLE_CLOCK_CHEAT_MESSAGE = "Check your clock! All winnings from
  Daily Battles while your system clock was wrong have been taken away. Correct
  your clock in the Settings menu for your device."
```

The status is shown when `GetTimeUntilNextDailyBattle()` returns a **negative** `TimeSpan`.

### 6.2 Why it can be negative

`PlayerProfile.GetTimeUntilNextDailyBattle()` at **`0x613BF8`**:

```csharp
streak = ProfileData.DailyBattlesConsecutiveDaysCount; // +0x128
if (streak == 0)
    return TimeSpan.Zero;

reward = DailyBattleRewardManager.GetReward(
    streak,
    RaceEventQuery.HighestUnlockedClass,
    ProfileData.DailyBattlesWonLast);

next = ProfileData.DailyBattlesLastEventAt + reward.CooldownTime;
nextMidnight = new DateTime(next.Year, next.Month, next.Day, 0,0,0).AddDays(1);

if (ShouldHaveOneDailyBattlePerDay())
    return nextMidnight - CSRDateTime.Now;   // unclamped: can be negative

target = (next < nextMidnight) ? next : nextMidnight;
until = target - CSRDateTime.Now;
return until <= TimeSpan.Zero ? TimeSpan.Zero : until;
```

`ShouldHaveOneDailyBattlePerDay()` at **`0x613AE8`**:

```csharp
return DailyBattleRewardManager.Instance.CheatsBattleOncePerDay
    && ProfileData.UnconfirmedDailyBattleResults.Any(record =>
        CSRDateTime.UtcNow - record.When > TimeBeforeOneRacePerDay);
```

Lambda: **`0x622E64`**.

Config from `DailyBattleConfiguration`:

```json
"CheatsBattleOncePerDay": true,
"TimeBeforeOneRacePerDay": "1.00:00:00"
```

`DailyBattleCompletionRecord` layout:

```text
+0x10 RewardId
+0x18 When (DateTime)
+0x28 Tier
+0x2c PlayerWon
```

`LogDailyBattleReward()` at `0x621560` creates a record with `When = CSRDateTime.UtcNow` and adds it to `UnconfirmedDailyBattleResults`.

So the status indicator appears when:

1. Daily Battle is unavailable on the map panel,
2. `CheatsBattleOncePerDay` is true,
3. at least one unconfirmed Daily Battle record is older than 1 day,
4. current time is past `midnight after (DailyBattlesLastEventAt + reward cooldown)`.

Real-world causes:

- device clock moved forward beyond the computed next-midnight boundary while unconfirmed Daily Battle records exist;
- stale unconfirmed Daily Battle records because server time was never valid / game was offline for >1 day;
- timezone/date changes;
- restored or edited profile timestamps.

### 6.3 Popup path (different from indicator)

`PlayerProfile.DataToSetOnSave()` at **`0x60FAB8`**:

```csharp
if (UnconfirmedDailyBattleResults.Any())
{
    removed = UpdateDailyBattleRewardsFromNetworkTime(); // 0x60FD78
    if (removed)
        PopUpManager.SchedulePopUp(clock-cheat popup);
}
```

`UpdateDailyBattleRewardsFromNetworkTime()`:

- requires `ServerSynchronisedTime.ServerTimeValid == true`;
- for each unconfirmed record:
  - `age = serverNow - record.When`;
  - age >= 1 day -> `ConfirmInProfile`;
  - age <= -1 day (record is >24h in the future) -> `RemoveFromProfile`, increment `DailyBattleRewardsRemoved`, metrics, return true;
  - otherwise keep.

This popup is separate from the map-screen indicator. With the server dead, `ServerTimeValid` is generally false, so this popup should not normally fire.

### 6.4 The patch that worked

`PlayerProfile.GetTimeUntilNextDailyBattle` direct return path:

```text
0x613E00  bl  ShouldHaveOneDailyBattlePerDay
0x613E1C  tbz w0,#0, 0x613E80     ; normal clamp path
...
0x613E4C  bl  DateTime.op_Subtraction  ; nextMidnight - now
0x613E50  mov x19, x0
0x613E54  b   0x613F80              ; return raw (negative possible)
```

Patch at file offset **`0x613E54`**:

```text
original: 4B 00 00 14   ; b 0x613F80
patched:  31 00 00 14   ; b 0x613F18 (normal <=0 clamp path)
```

This only clamps the `ShouldHaveOneDailyBattlePerDay` direct return when negative. Positive cooldowns still count down, so it does not make Daily Battles permanently available.

Do **not** simply force the `0x613E1C` branch unconditionally unless you intentionally want to bypass one-per-day behavior.

---

## 7. Android APK patching workflow

### 7.1 Extract and locate

```bash
unzip -o csr-racing-v5.1.5-freeiap.apk \
  lib/arm64-v8a/libil2cpp.so \
  assets/bin/Data/Managed/Metadata/global-metadata.dat \
  assets/bin/Data/Managed/SymbolMap-ARM64
```

Verify the word at the patch offset before writing:

```bash
python3 - <<'PY'
from pathlib import Path
p = Path("libil2cpp.so")
d = bytearray(p.read_bytes())
off = 0x613E54
assert d[off:off+4] == bytes.fromhex("4b000014")
d[off:off+4] = bytes.fromhex("31000014")
p.write_bytes(d)
PY
```

### 7.2 APK ZIP rebuild strategy

The APK is 563 MB, `libil2cpp.so` is deflated to ~6.7 MB, and `assets/csr.txt` is a 485 MB **stored** entry. Recompressing the entire APK is slow and changes alignments.

The working approach was a raw-entry rebuild:

- Copy every entry's compressed bytes verbatim.
- Replace only the target entry.
- Rebuild local headers, central directory, EOCD.
- Sign with `apksigner`.

Scripts:

```text
work/rebuild_apk.py          replaces lib/arm64-v8a/libil2cpp.so
work/replace_apk_entry.py    replaces any named entry
```

The generic replace script must preserve the original compression method. This is critical:

- `resources.arsc` must be **ZIP_STORED**, not deflated.
- `AndroidManifest.xml` may be deflated.
- `classes.dex` / native libs in this APK are deflated.

An earlier attempt recompressed `resources.arsc` while renaming package and Android returned the generic “App not installed” message. Preserving `ZIP_STORED` fixed installability.

### 7.3 Signing

Generated local test keystore:

```text
work/dailybattle.keystore
alias: dailybattle
storepass/keypass: dailybattle
```

Sign:

```bash
apksigner sign \
  --ks work/dailybattle.keystore \
  --ks-key-alias dailybattle \
  --ks-pass pass:dailybattle \
  --key-pass pass:dailybattle \
  --out output.apk unsigned.apk
```

Verify:

```bash
apksigner verify --verbose --print-certs output.apk
unzip -t output.apk
```

Valid output showed:

```text
Verified using v1 scheme: true
Verified using v2 scheme: true
Verified using v3 scheme: true
```

`apksigner` strips the old `META-INF/CSRMOD.*` signature and writes new `META-INF/DAILYBAT.*`.

### 7.4 App cloner vs package rename

Renaming the package manually is possible but has several traps:

1. `resources.arsc` contains its own package name. If manifest package changes but `resources.arsc` does not, calls like:
   ```java
   Resources.getIdentifier(name, type, getPackageName())
   ```
   return `0`, followed by:
   ```java
   Resources.getString(0)
   ```
   which crashes with:
   ```text
   Resources$NotFoundException: String resource ID #0x0
   ```
   UnityPlayer hits this at startup for `game_view_content_description`.
   CSRPlayerActivity hits it for `app_name` via `getStringFromResources`.

2. If you rename `resources.arsc` to match, it must stay `ZIP_STORED`.

3. Custom permission names and provider authorities must be renamed to avoid duplicate/permission/provider conflicts:
   - `com.naturalmotion.csrclones.permission.C2D_MESSAGE`
   - `com.naturalmotion.csrclones.provider`
   - `com.naturalmotion.csrclones.playgamesinitprovider`

4. Leave component class names pointing at classes that actually exist in DEX, e.g. `com.naturalmotion.csrracing.GCMIntentService`.

5. AndroidManifest package can be binary-patched in place only for same-length strings, or decoded/edited with AXML tools.

For this task, the practical solution was:

- keep the **original package name** in the final APK;
- apply only the native `libil2cpp.so` patch;
- use an external app cloner on the device to create the side-by-side copy.

That avoided all `resources.arsc` / `getIdentifier` / provider problems. The user confirmed this worked.

### 7.5 Installing without losing progress

- Signature changes force uninstall/reinstall unless an app cloner is used.
- The original package and its internal data are untouched if you use app cloner.
- No root on this device means `/data/data/<package>` cannot be backed up directly.
- App cloner is the safer route for an abandoned game: it creates a separate package/data namespace.
- Never uninstall the original game just to test a patch.

---

## 8. Asset bundle / configuration extraction

`assets/csr.txt` is a ZIP with a stored inner OBB:

```python
import zipfile
z = zipfile.ZipFile("assets/csr.txt")
z.extract("main.20251202.com.naturalmotion.csrracing.obb", "work/")
```

Then the OBB is a normal ZIP of UnityFS bundles. Extract `High`/`Low` config bundles as needed.

### UnityFS LZMA details

UnityFS header:

```text
"UnityFS\0"
uint32 version
cstring unityVersion
cstring unityRevision
int64 size
uint32 compressedBlocksInfoSize
uint32 uncompressedBlocksInfoSize
uint32 flags
```

For this APK, blocks-info itself is LZ4-compressed, which `lz4.block.decompress(...)` handles.
Bundle data blocks use LZMA with a 5-byte LZMA properties header:

```python
dec = lzma.LZMADecompressor(
    format=lzma.FORMAT_RAW,
    filters=[{
        "id": lzma.FILTER_LZMA1,
        "dict_size": 0x80000,
        "lc": 3, "lp": 0, "pb": 2,
    }],
)
raw = dec.decompress(block_data[5:], max_length=uncompressed_size)
```

After decompression, config bundles contain readable JSON strings such as:

```text
DailyBattleData
CheatsBattleOncePerDay
AllowSubZeroPrizeDeductions
TimeBeforeOneRacePerDay
TimeBeforeTomorrowNotification
SessionRacesReminderThreshold
DailyRewardCollection
```

Localisation_EN bundle contains the actual localised text, including the clock-cheat message.

---

## 9. Time / server systems

Relevant classes:

```text
ServerSynchronisedTime
CSRDateTime
PlayerProfile.UTCLastClockChange
```

Important methods:

```text
0x722ABC  ServerSynchronisedTime.get_ServerTimeValid
0x722B04  ServerSynchronisedTime.RequestServerTime
0x723164  ServerSynchronisedTime.GetDateTime
0xAB4FEC  CSRDateTime.get_Now
0xAAE93C  CSRDateTime.get_UtcNow
0xAB50A4  CSRDateTime.get_Today
0xAB5324  CSRDateTime.SecondsBetween
```

`CSRDateTime.Now/UtcNow` = system `DateTime.Now/UtcNow` plus a server-time offset static field. When server time is invalid, device time is effectively used. The dead server makes all scheduling local/device-dependent; that is why stale `UnconfirmedDailyBattleResults` and clock changes can surface the `CHECK YOUR CLOCK` state.

`UnlimitedFuelManager.IsPlayerClockCheating` (`0x6AA3A4`) is a separate fuel check; it compares fuel `TimeRemaining.TotalMinutes` against IAP unlimited-fuel renewal minutes. It is not the Daily Battle status.

---

## 10. Other useful addresses / classes

```text
PlayerProfile.DataToSetOnSave                         0x60FAB8
PlayerProfile.UpdateDailyBattleRewardsFromNetworkTime 0x60FD78
PlayerProfile.LogDailyBattleReward                    0x621560
PlayerProfile.ShouldHaveOneDailyBattlePerDay           0x613AE8
PlayerProfile.GetTimeUntilNextDailyBattle              0x613BF8
PlayerProfile.GetIsNextDailyBattleAfterMidnight         0x613FA4
PlayerProfile.GetDaysSinceLastDailyBattle               0x6141D0
PlayerProfile.ResetDailyBattleDaysIfRequired            0x614378
PlayerProfile.RaceDailyBattle                           0x6143B4
PlayerProfile.get_DailyBattlesDoneToday                 0x621430
```

Daily Battle manager:

```text
DailyBattleRewardManager.CheatsBattleOncePerDay
DailyBattleRewardManager.TimeBeforeOneRacePerDay
DailyBattleRewardManager.GetReward
```

Config helper:

```text
CarGearChangeLightRangesData.GetTotalGearLightRPMRange  0x73CD68 / 0x73CEB4
CarGearChangeLightRangesData.ShouldShowOKStart           0x73D4EC
```

Gear/vehicle setup data:

```text
CarPhysics.GearBoxData / EngineData / TireData / ChassisData / NitrousData
GearBoxData.ClutchDelay, ClutchDelayFirstGear
EngineData.BaseTorqueCurve, EngineRevRate, RevLimiterTime
TireData.WheelRadius
```

---

## 11. Lessons learned

1. **Do not trust APK install success from signing alone.** `apksigner verify` can pass while Android package manager rejects the APK because `resources.arsc` is compressed or resource package metadata is invalid.
2. **`resources.arsc` must stay stored.** Preserve original `ZipInfo.compress_type` when replacing entries.
3. **Changing package name requires resource-table awareness.** Unity/Android call `getIdentifier(..., getPackageName())`; a mismatch yields resource ID `0`, then `getString(0)` crashes.
4. **App cloner is the least fragile way to make a side-by-side copy.** Keep the original package name in the APK.
5. **Capture the actual crash stack.** The generic “App not installed”/“app crashed” messages hide exact causes. The useful ones were:
   - `Resources$NotFoundException: String resource ID #0x0`
   - UnityPlayer method `a(Context)`
   - CSRPlayerActivity `getStringFromResources`
6. **Use field-offset metadata rather than guessing offsets.** IL2CPP reorders/aligns fields and old Unity builds differ from modern layouts.
7. **MethodDefinition is 56 bytes in this v24 build.** The common 40-byte assumption gives garbage.
8. **`methodIndex` is the key to code addresses.** Resolve through `CodeRegistration.methodPointers` at `0x17EC1C0`.
9. **`SymbolMap-ARM64` is useful only for boundaries/validation**, not names.
10. **IL2CPP old ABI has a dummy leading argument in static methods.** Parameter numbering in decompiler output can be shifted.
11. **The Daily Battle map status and popup are different paths.** The status is a negative `TimeSpan`; the popup is future-dated unconfirmed reward removal after server-time reconciliation.
12. **Positive/negative clamping matters.** The normal `GetTimeUntilNextDailyBattle` path clamps to zero; the `ShouldHaveOneDailyBattlePerDay` path returns raw `nextMidnight - now`. Patch the raw return to clamp, preserving cooldown semantics.
13. **Server-dead games become local-time games.** Search for `ServerSynchronisedTime`, `CSRDateTime`, `NetworkTime`, `UTCLastClockChange` before assuming a feature is server-authoritative.
14. **Config data lives in Unity AssetBundles, not only in metadata.** Extract `assets/csr.txt` -> OBB ZIP -> UnityFS -> JSON to see actual values.
15. **Keep backups and separate test packages.** Signature changes and package renames can cost local progress.
16. **Termux `pm` is not a full install path.** Use package installer or app cloner; no root also means no direct profile backup.
17. **Do not leave giant intermediates if not needed.** `work/` grew to several GB of APK/OBB copies.

---

## 12. Suggested next steps for a broader feature set

If a future agent wants to modify more gameplay:

1. Rebuild `method_map.txt` first; use it to find methods by class/name rather than guessing addresses.
2. Generate a `type_fields.txt` from `FieldDefinition` + field-offset table.
3. Generate a `class_methods.txt` grouping methods by declaring type.
4. Identify the relevant subsystem:
   - Daily Battle scheduling / rewards
   - Fuel / unlimited fuel / consumables
   - Event eligibility / restrictions
   - Economy (cash, gold, RP, XP)
   - Save/profile timestamps
   - Ads / IAP / store gating
   - AI difficulty and race simulation
5. Prefer data-driven patches (config bundle values) over native patches when possible.
6. For native patches, use small branch/return changes and verify with `objdump` after writing.
7. Keep the original package name and test through an app-cloned copy.
8. Store new patch bytes/offsets in a patch manifest so they can be re-applied after app updates.

The most reusable assets from this run remain:

```text
work/method_map.txt
work/method_map.json
work/key_addrs.txt
work/rebuild_apk.py
work/replace_apk_entry.py
work/libil2cpp.dailybattle-patched.so
work/csr-racing-dailybattle-patched.apk
work/dailybattle.keystore
```

Final confirmed working artifact (original package name, Daily Battle patch):

```text
/sdcard/Download/CSR-Racing-v5.1.5-OriginalName-Patched.apk
SHA-256:
c61e30f40271b8b3e18b30488d32747a1ea97373be38d623b7939485dc7da875
```

Use an app cloner for the side-by-side copy; do not overwrite or uninstall the original game unless the profile has been backed up.
