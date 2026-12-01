# TH123 Reconstruction Handoff

## Target & Toolchain

- **Target binary**: Japanese `resources/th123.exe` v1.10a (`th123_110a`),
  `4,816,896` bytes, SHA-256
  `f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`,
  MD5 `df35d1fbc7b583317adabe8cd9f53b2e`, image base `0x00400000`, entry `0x008218B2`.
- **Compiler**: pinned Microsoft Visual C++ 2005 SP1 (`14.00.50727.762`),
  default profile `/O2 /GS- /GR /EHsc /MT`, invoked via
  `./scripts/compile-unit.sh <source.cpp> <out.obj> [MSVC_FLAG...]`
  in TH123's isolated `.tools/wine-msvc8` prefix.
- **Oracle**: `scripts/compare-coff-function.py` verifies zero byte differences
  across the complete function (callable code + same-section switch jump/index
  tables + every external relocation + byte-for-byte `__real@` / `__xmm@` / `??_C@`
  COFF literal verification).
- **Analyzer**: local headless Ghidra 12.1.3 (`scripts/ghidra.py`, DB in
  `ghidra-project/`, exports in `.analysis/ghidra/`).
- **Reference repos (read-only — never modify)**:
  - `~/coding/codex_ida/th105-reconstruction/th105` (same VC8 SP1 build 50727
    compiler and Tasofro engine lineage; primary structural reference for all 15
    returning characters and shared battle/engine subsystems)
  - `~/coding/codex_ida/th075-reconstruction/th075`

---

## Verified Current Baseline

Generated from `config/functions.csv`, `config/matches.csv`, and `config/match-units.toml`
(100% consistent: 0 duplicates, 0 metadata mismatches, every tracked file under `src/`
is reachable from `config/match-units.toml`):

| Measure | Count |
| --- | ---: |
| Ghidra function inventory rows (`config/functions.csv`) | `5,558` |
| Verified exact functions (`config/matches.csv` & `config/match-units.toml`) | `895` |
| Verified exact callable bytes | `688,333` |
| Verified exact payload bytes (including switch tables) | `716,109` |
| Classified rows in `config/origins.csv` | `0 / 5,558` (all `unknown`) |

### Exact Breakdown by Subsystem

| Subsystem (`src/<dir>`) | Units | Callable B | Payload B |
| --- | ---: | ---: | ---: |
| `characters` | 350 | 583,582 | 609,868 |
| `battle` | 291 | 67,286 | 68,467 |
| `ui` | 134 | 23,361 | 23,458 |
| `engine` | 29 | 3,006 | 3,115 |
| `input` | 18 | 2,568 | 2,568 |
| `network` | 21 | 1,939 | 2,042 |
| `platform` | 17 | 1,969 | 1,969 |
| `assets` | 15 | 1,962 | 1,962 |
| `audio` | 16 | 1,719 | 1,719 |
| `config` | 4 | 941 | 941 |

---

## Verified Vtable Slots & 21-Character Root Matrix

Verified directly against `.analysis/rtti-vtables.json`, `config/functions.csv`,
and `config/matches.csv`.

### Vtable Slot Offsets (`sub_offset == 0`)

- **Fighter (`CharacterEx` / `.?AV<Char>@@`)**:
  - `+0x28` (slot 10): `ActionState` (`update_action_state`)
  - `+0x2C` (slot 11): `animationobject-render-main` (`0x00438D20`, exact)
  - `+0x3C` (slot 15): `ActionInitialization`
  - `+0x50` (slot 20): `InputPolicy`
  - `+0x58` (slot 22): `CpuActionPolicy` (`update_cpu_action_policy`)
- **CharacterObject (`.?AV<Char>Object@@`)**:
  - `+0x28` (slot 10): `ObjectUpdate` (`update_action_state`)
  - `+0x3C` (slot 15): `ObjectActionEntry`
  - `+0x44` (slot 17): `spawn_unparented`
  - `+0x48` (slot 18): `spawn_parented`

### 21-Character Matrix (Sizes shown for TODO are Ghidra callable B; EXACT shows payload B)

| Character (RTTI) | `F+28` ActionState | `F+3C` ActionInit | `F+50` InputPolicy | `F+58` CpuPolicy | `O+28` ObjectUpdate | `O+3C` ObjEntry |
| --- | --- | --- | --- | --- | --- | --- |
| `Reimu` | `0x00490490` (95,139B) | EXACT (5,154B) | EXACT (10,184B) | EXACT (16,573B) | `0x004B1070` (39,397B) | EXACT (8,136B) |
| `Marisa` | `0x004BD430` (77,297B) | EXACT (3,590B) | EXACT (10,744B) | EXACT (16,907B) | `0x004D5200` (59,624B) | EXACT (12,776B) |
| `Sakuya` | `0x004E7650` (89,054B) | EXACT (3,096B) | EXACT (9,524B) | EXACT (16,541B) | `0x00501BE0` (45,090B) | EXACT (11,640B) |
| `Alice` | `0x005100B0` (57,538B) | EXACT (2,392B) | EXACT (9,984B) | EXACT (17,009B) | `0x00527280` (87,760B) | EXACT (16,000B) |
| `Patchouli` | `0x00541290` (76,244B) | EXACT (3,530B) | EXACT (10,616B) | EXACT (16,541B) | `0x00558DF0` (63,436B) | EXACT (15,676B) |
| `Youmu` | `0x0056CBE0` (49,959B) | EXACT (2,330B) | EXACT (8,264B) | EXACT (16,541B) | `0x0057D0B0` (33,899B) | EXACT (7,472B) |
| `Remilia` | `0x005879A0` (75,288B) | EXACT (2,836B) | EXACT (8,096B) | EXACT (16,541B) | **EXACT (23,316B)** | EXACT (6,232B) |
| `Yuyuko` | `0x005A5800` (73,286B) | EXACT (3,102B) | EXACT (8,980B) | EXACT (16,541B) | `0x005BBB00` (44,787B) | EXACT (14,063B) |
| `Yukari` | `0x005CA930` (70,138B) | EXACT (4,737B) | EXACT (10,320B) | EXACT (16,541B) | `0x005E1670` (40,710B) | EXACT (10,008B) |
| `Suika` | `0x005EE620` (101,293B) | EXACT (3,439B) | EXACT (9,268B) | EXACT (16,541B) | **EXACT (57,980B)** | EXACT (11,120B) |
| `Udonge` | `0x0061D570` (81,058B) | EXACT (5,314B) | EXACT (9,292B) | EXACT (16,541B) | `0x00636360` (44,079B) | EXACT (12,552B) |
| `Komachi` | `0x006448B0` (72,012B) | EXACT (2,656B) | EXACT (8,052B) | EXACT (16,541B) | `0x0065A290` (34,961B, WIP) | EXACT (7,692B) |
| `Aya` | `0x00665160` (74,884B) | EXACT (2,843B) | EXACT (10,380B) | EXACT (16,661B) | `0x006800F0` (22,930B, WIP) | EXACT (5,999B) |
| `Iku` | `0x00687970` (74,973B) | EXACT (3,360B) | EXACT (9,208B) | EXACT (16,541B) | `0x0069E9D0` (40,147B) | EXACT (8,515B) |
| `Tenshi` | `0x006AB320` (62,695B) | EXACT (3,899B) | EXACT (9,620B) | EXACT (16,541B) | `0x006C3950` (57,285B) | EXACT (10,898B) |
| `Chirno` | `0x006E31A0` (74,523B) | EXACT (3,188B) | EXACT (10,046B) | EXACT (16,907B) | `0x006FDFF0` (80,537B) | `0x007120D0` (31,345B) |
| `Meirin` | `0x0071A5E0` (72,397B) | EXACT (2,590B) | EXACT (8,148B) | EXACT (16,907B) | `0x007304D0` (34,486B) | `0x00738F70` (10,566B) |
| `Sanae` | `0x0073C1B0` (59,101B) | EXACT (2,862B) | EXACT (9,900B) | EXACT (16,907B) | `0x0074F190` (71,594B) | `0x00760E10` (16,172B) |
| `Suwako` | `0x00765AB0` (114,444B) | `0x007829F0` (2,893B, WIP) | `0x00784210` (13,290B, WIP) | EXACT (16,907B) | `0x007876D0` (70,611B) | `0x00799000` (23,568B) |
| `Utsuho` | `0x0079F440` (88,832B) | `0x007B5F10` (3,549B, WIP) | EXACT (10,045B) | EXACT (16,907B) | `0x007BA1F0` (83,809B) | `0x007CEF20` (19,423B) |
| `Namazu` | `0x007D4400` (89,358B) | `0x007EAEC0` (2,258B) | `0x007EC540` (7,845B) | `0x007EA6F0` (212B) | `0x007EE460` (37,054B) | `0x007F78C0` (12,538B) |

Notes:
- **Shared battle roots already exact**: `FighterCommonActionState` (`0x00483F40`, 12,379B payload),
  `EffectObjectActionEntry` (`0x006D7280`), `WeatherEffectActionEntry` (`0x006E2890`),
  `SystemEffectObject::update_state` (`0x006DCE30`), all 125 RTTI `CHandleManagerEx` /
  `TObjectManagerBase` / `CharacterObjectManager` template instantiations, and roster
  constructors/pools/spawns across all 21 characters.
- **CPU+58 sharing**: `Reimu`, `Marisa` (shared by all 5 new playable characters),
  `Alice`, `Default` (shared by 11 returning characters), and `Aya` are all 100% exact;
  only `Namazu` (`0x007EA6F0`, 212B) has a separate small override.

---

## Verified TH105 -> TH123 Struct Layout Shifts

Confirmed in exact-matched `FighterCommonActionState.cpp`, `SuikaObjectUpdate.hpp`,
and `CpuActionPolicies.hpp`:

### `CharacterObject` / `AttackObject` (`O+28` / `O+3C`)

| Field (TH105 name) | TH105 offset | TH123 offset | Delta |
| --- | --- | --- | --- |
| `x_ec`, `y_f0`, `velocity_x_f4`, `velocity_y_f8`, `facing_104`, `color_*_110..113`, `scale_11c..120`, `rotation_12c`, `action_13c..time_counter_144`, `target_170` | `+0x000..+0x170` | `+0x000..+0x170` | `+0x00` |
| `word_174` (health), `byte_17c`, `field_180` (hit state), `byte_184` | `+0x174..+0x184` | `+0x184..+0x194` | `+0x10` |
| `lifetime_330` (`CObjectBase`), `byte_33c`, `params_340`, `word_344` | `+0x330..+0x344` | `+0x34c..+0x360` | `+0x1c` |
| `word_364`, `word_366`, `field_370..380` | `+0x364..+0x380` | `+0x36c..+0x388` | `+0x08` |
| `owner_348`, `related_34c` | `+0x348..+0x34c` | `+0x398..+0x39c` | `+0x50` |

- `spawn_unparented` and `spawn_parented` are virtual calls at vtable slots `+0x44` and `+0x48`.
- The `default:` branch of `O+28` (`ObjectUpdate`) calls `update_default_action()` (`0x0048DB20`),
  **not** `advance_frame()` (`0x00438C60`).

### `CharacterEx` (Fighter / Owner)

| Field (TH105 name) | TH105 offset | TH123 offset | Delta |
| --- | --- | --- | --- |
| Base fields through `target_170` | `+0x000..+0x170` | `+0x000..+0x170` | `+0x00` |
| `health` (`word_174`), `max_health` (`word_176`), `phase_state` (`field_180`) | `+0x174..+0x180` | `+0x184..+0x190` | `+0x10` |
| `byte_47e` | `+0x47e` | `+0x49a` | `+0x1c` |
| `counter_482`, `word_484`, `word_488`, `unknown_490` | `+0x482..+0x490` | `+0x4a0`, `+0x4a4`, `+0x4a6`, `+0x4ac` | `+0x1c..+0x20` |
| `word_4a8`, `word_4ac`, `word_4b2`, `word_4b4`, `byte_4b6`, `weather` (`field_4b8`) | `+0x4a8..+0x4b8` | `+0x51c..+0x52c` | `+0x74` |
| `field_4dc` | `+0x4dc` | `+0x564` | `+0x88` |
| `terminal_pending_4e9`, `terminal_finalize_4eb`, `byte_4ec` | `+0x4e9..+0x4ec` | `+0x574..+0x577` | `+0x8b` |
| `counter_558..55c` | `+0x558..+0x55c` | `+0x5e4..+0x5e8` | `+0x8c` |
| `skill_604..60f`, `peer_component_6ac`, `field_6b4..6c8`, `state_72c..73c` | `+0x604..+0x73c` | `+0x6a4..+0x7dc` | `+0xa0` |
| `byte_751` | `+0x751` | `+0x7f5` | `+0xa4` |
| `policy_counter_764..76e`, `flag_776` | `+0x764..+0x776` | `+0x818..+0x82a` | `+0xb4` |
| `motion_x_778..policy_scale_788` | `+0x778..+0x788` | `+0x854..+0x864` | `+0xdc` |
| `word_78c`, `word_78e` | `+0x78c..+0x78e` | `+0x86c..+0x86e` | `+0xe0` |
| `word_7a0..7a6`, `field_7a8` | `+0x7a0..+0x7a8` | `+0x88c..+0x894` | `+0xec` |

---

## Parked Near-Exact WIPs (Stored in `.analysis/wip/`)

To keep `src/` and `git status` 100% clean (only verified exact units in `src/`),
unfinished WIP files were moved to gitignored `.analysis/wip/{battle,characters}/`.
Copy any pair back into `src/` when resuming work on it:

| File in `.analysis/wip/` | Target VA | Callable / Payload B | Status & Remaining Diff |
| --- | --- | --- | --- |
| `characters/KomachiObjectUpdate.{hpp,cpp}` | `0x0065A290` | 34,961 / 35,720 B | **99.9% done** (`35,688 / 35,720 B`, `-32 B`). 23/30 cases `+0 B`; only remaining diffs are `case 810` (`-32 B`, `push ebx` vs `push 0` for `advance_six(0)`), a few `fld`/`fadd` operand-order swaps (`830`, `851`, `856`, `857`), and `EXPANDING_TAIL` cross-jump (`856` vs `861`). |
| `characters/AyaObjectActionState.{hpp,cpp}` | `0x006800F0` | 22,930 / 23,456 B | **99.45% exact** (`23,327 / 23,456 B`). Zero diffs outside `0x630..0x6cc` (`case 810`); only remaining diff is `mov edi, 5` hoist at `0x630`. |
| `characters/SuwakoInputPolicy.cpp` | `0x00784210` | 13,290 / 13,500 B | **99.97% exact** (`13,496 / 13,500 B`); one `mov ebp, 2` hoist diff. |
| `characters/UtsuhoActionInitialization.cpp` | `0x007B5F10` | 3,549 / 4,220 B | **58/59 blocks exact** (`4,200 / 4,220 B`). |
| `characters/SuwakoActionInitialization.cpp` | `0x007829F0` | 2,893 / 3,601 B | `3,617 / 3,601 B` (close). |
| `battle/CommonFighterActionInitialization.cpp` | `0x0048B210` | 4,519 / 5,176 B | `5,521 / 5,176 B` (needs switch/branch cleanup). |
| `battle/EffectObjectUpdate.cpp` | `0x006D4EA0` | 9,006 / 9,560 B | TH105 port started; needs TH123 delta pass. |
| `battle/InfoEffectState.hpp` + `battle/InfoEffectUpdate.cpp` | `0x006D8030` | 18,455 / 19,176 B | TH105 port started; needs TH123 delta pass. |
| `battle/WeatherEmission.cpp` | `0x006DCF60` | 16,500 / 16,648 B | TH105 port started; needs TH123 delta pass. |
| `battle/WeatherEffectUpdate.cpp` | `0x006E1070` | 5,674 / 6,139 B | TH105 port started; needs TH123 delta pass. |

---

## Prioritized Next Waves

1. **Finish instant-win parked WIPs (~77 KB)**:
   - `KomachiObjectUpdate` (`0x0065A290`, 35.7 KB — minutes away from exact!),
   - `AyaObjectActionState` (`0x006800F0`, 23.5 KB),
   - `SuwakoInputPolicy` (`0x00784210`, 13.5 KB — finishes 20/20 playable `InputPolicy`),
   - `UtsuhoActionInitialization` (`0x007B5F10`, 4.2 KB) & `SuwakoActionInitialization` (`0x007829F0`, 3.6 KB — finishes 20/20 playable `ActionInitialization`).
2. **Wave 5E — Remaining 11 returning `O+28` (`ObjectUpdate`) roots (~554 KB)**:
   Every one has a 100%-exact TH105 source with tiny case deltas (0 deleted cases on most):
   - Lowest delta first:
     - `YukariObjectUpdate` (`0x005E1670`, 40,710B callable): +4 cases `[817, 822, 827, 858]`, -0
     - `IkuObjectUpdate` (`0x0069E9D0`, 40,147B): +5 cases `[820, 821, 822, 858, 861]`, -0
     - `YuyukoObjectUpdate` (`0x005BBB00`, 44,787B): +5 cases `[817, 822, 827, 859, 869]`, -0
     - `MarisaObjectUpdate` (`0x004D5200`, 59,624B): +4 `[862, 864, 910, 970]`, -4 `[860, 863, 901, 921]`
     - `TenshiObjectUpdate` (`0x006C3950`, 57,285B): +6 `[812, 817, 822, 827, 858, 859]`, -0
     - `SakuyaObjectUpdate` (`0x00501BE0`, 45,090B): +7 `[820, 821, 822, 823, 860, 861, 862]`, -0
     - `PatchouliObjectUpdate` (`0x00558DF0`, 63,436B): +7 `[812, 817, 822, 832, 862, 863, 970]`, -0
   - Remaining 4 returning `O+28`: `Youmu` (`0x0057D0B0`, 33,899B), `Reimu` (`0x004B1070`, 39,397B), `Udonge` (`0x00636360`, 44,079B), `Alice` (`0x00527280`, 87,760B).
3. **Wave 6 — Returning 15 `F+28` (`ActionState`) roots (~1.1 MB)**:
   Scan switch-case deltas against TH105 first and port lowest-delta roots first.
4. **Wave 7 — Shared Battle Roots, New TH123 Characters, Engine/UI/Network, & Origins**:
   - Shared battle roots: `CommonObjectActionEntry` (`0x0048D000`, 2,536B), `CommonObjectUpdate` (`0x0048DB20`, 10,224B), `CommonFighterActionInitialization` (`0x0048B210`, 4,519B), plus the 4 effect/weather roots in `.analysis/wip/battle/`.
   - 5 new playable characters (`Chirno`, `Meirin`, `Sanae`, `Suwako`, `Utsuho`) + `Namazu` boss.
   - Remaining TH105 structural leads in `.analysis/th105-leads.json` & Ghidra-identified engine/UI/network functions.
   - CRT/SDK/game origin classification in `config/origins.csv`.

---

## Fast Workflow & CLI Cheatsheet

```bash
# Verify target binary and pinned toolchain hashes
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py

# Compile one TU with pinned VC8 SP1 (positional args!)
./scripts/compile-unit.sh src/characters/Foo.cpp .scratch/Foo.obj

# List COFF symbols or compare one function against th123.exe (positional args!)
python3 scripts/compare-coff-function.py --list-functions .scratch/Foo.obj
python3 scripts/compare-coff-function.py .scratch/Foo.obj "<mangled_sym>" 0x00XXXXXX <payload_size> --json

# Cold-replay ONLY newly added/changed units (never --all on routine waves)
python3 scripts/replay-exact-units.py --unit unit-name-1 --unit unit-name-2

# Regenerate docs/PROGRESS.md after updating config/matches.csv
python3 scripts/progress.py
```

- When registering a new unit in `config/match-units.toml`, always populate `symbols`
  from `j["symbol_suggestions"]` in `--json` output (not the truncated `relocations` list).
- Always check `config/matches.csv` before starting a target VA to avoid duplicate work.
- Remember to verify every COFF constant literal (`__real@...`, `__xmm@...`, `??_C@...`)
  via `compare-coff-function.py` and keep `src/` free of uncommitted WIPs.
