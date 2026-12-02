# TH123 Reconstruction Handoff

## Target & Toolchain

- **Public repository**: https://github.com/N0zoM1z0/th123; README/title capture,
  generated progress SVG, and target-free CI follow the TH10 repository template.
- **Target binary**: Japanese `resources/th123.exe` v1.10a (`th123_110a`),
  `4,816,896` bytes, SHA-256
  `f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`,
  MD5 `df35d1fbc7b583317adabe8cd9f53b2e`, image base `0x00400000`, entry `0x008218B2`.
- **Compiler**: pinned Microsoft Visual C++ 2005 SP1 (`14.00.50727.762`),
  default profile `/O2 /GS- /GR /EHsc /MT`, invoked via
  `./scripts/compile-unit.sh <source.cpp> <out.obj> [MSVC_FLAG...]`
  in TH123's isolated `.tools/wine-msvc8` prefix (serialized via `.tools/heavy-tool.lock`).
  - **Important flag gotcha**: passing any trailing `[MSVC_FLAG...]` to
    `scripts/compile-unit.sh` **replaces** the default flag list, so whenever
    adding `/I...` or `/Fa...` you MUST include the full baseline profile
    `/O2 /GS- /GR /EHsc /MT`.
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

Verified against `config/functions.csv`, `config/matches.csv`, and `config/match-units.toml`
(100% consistent: 0 duplicates, 0 metadata mismatches between TOML and CSV, 0 orphan
files under `src/`):

| Measure | Count |
| --- | ---: |
| Ghidra function inventory rows (`config/functions.csv`) | `5,558` |
| Verified exact functions (`config/matches.csv` & `config/match-units.toml`) | `967` |
| Verified exact callable bytes | `982,895` |
| Verified exact payload bytes (including switch tables) | `1,022,970` |
| Classified rows in `config/origins.csv` | `0 / 5,558` (all `unknown`) |

### Exact Breakdown by Subsystem

| Subsystem (`src/<dir>`) | Units | Callable B | Payload B |
| --- | ---: | ---: | ---: |
| `characters` | 398 | 808,908 | 844,249 |
| `battle` | 308 | 135,232 | 139,657 |
| `ui` | 137 | 24,571 | 24,668 |
| `engine` | 33 | 3,086 | 3,195 |
| `input` | 18 | 2,568 | 2,568 |
| `network` | 21 | 1,939 | 2,042 |
| `platform` | 17 | 1,969 | 1,969 |
| `assets` | 15 | 1,962 | 1,962 |
| `audio` | 16 | 1,719 | 1,719 |
| `config` | 4 | 941 | 941 |

---

## Character object construction and virtual destruction

Four complete shared functions passed strict comparison and new-only cold
replay, adding 155 callable/payload B and verifying all nine external relocations:

| Function | Entry | Whole B |
| --- | --- | ---: |
| CharacterObject constructor | `4ADCC0` | 78 |
| CharacterObject scalar deleting destructor | `4ADB40` | 30 |
| CharacterObjectExBase destructor | `4ADB60` | 11 |
| CharacterObjectExBase scalar deleting destructor | `4ADB70` | 36 |

`src/characters/CharacterObjectConstruction.cpp` contains two ordinary C++
definitions: the constructor and an empty virtual destructor. VC8 emits both
scalar deleting destructors naturally from the real virtual hierarchy. Their
conditional flag-mask-1 delete, returned receiver and RET4 are compiler output.
The constructor preserves zero-handle-at350 before lifetime34C=1, calls the real
AttackObject constructor, and clears the packet/render fields, two bookkeeping
words and health words with the original vptr/store order.

The isolated `th123::construction` prefix views retain checked physical offsets
and the actual RTTI ancestry. Original primary vtables have 17/19 slots; ExBase
first adds the two pure spawn interfaces. Allocation spans remain separately
modeled by the roster pools. The base Attack constructor and CharacterObject
normal destructor remain independently read external dependencies; these four
accepted callers do not establish those providers as reconstructed. Function
owners contain no jump tables or literals; referenced vtables were independently
read and bound. RTTI and vtable data have separate verification scopes.

Only these four new units were cold-replayed, sharing one new translation unit.
Existing headers, compiler profile and comparator are unchanged. Native and
cold provenance: `.analysis/characterobject-construction-next/accepted.json`.

## Inclusive action-range query

The complete signed action predicate at `469F50` is now accepted: 28 callable/
payload B, no calls, relocations, literals or tables. It reads signed word `13C`
and returns full-EAX one for `[95,99]`, zero otherwise. Its two Patchouli816
callers consume AL; the provider defines all of EAX.

Natural VC8 C++ was added to `src/battle/FighterObjectQueries.cpp`. Selected
cold replay passed the new unit and both existing queries sharing that source.
No other cold replay was run. Following four CC bytes lie outside the complete
callable. Local native and cold evidence:
`.analysis/patchouli-shared-query-next/accepted.json`.

## Fighter queries and layout scalar publication

Four complete shared functions passed strict comparison and selected cold replay,
adding 82 callable/payload bytes:

| Purpose | Entry | Whole B |
| --- | --- | ---: |
| Signed action range `[50, 150)` | `469EF0` | 28 |
| Surface result combined with byte `4C4` | `463530` | 23 |
| Background layout scalar setter | `4294C0` | 10 |
| Global scalar publication forwarder | `439470` | 21 |

The new source is `src/battle/FighterObjectQueries.cpp`. The two scalar helpers
were already implemented in unchanged translation units; their complete owners
are now registered and verified. Grounded input always calls the independently
accepted surface test before reading byte `4C4`, then combines the normalized
full-EAX result with the byte's zero test using bitwise AND. The action predicate
uses signed word comparisons and returns full-EAX zero or one. Existing caller
declarations that consume only AL were not changed.

The publisher ignores its incoming receiver and forwards to the global layout
at `898600`, whose setter writes the float at `+40`. All three relocation sites
were independently resolved and replayed. These four functions own no tables.
Only these four new units were cold-replayed; no shared header, profile or
comparator changed. Local native evidence is indexed by
`.analysis/tenshi-shared-query-next/accepted.json`.

## Object motion and shared spawn helpers

Seven further complete helpers are accepted, totaling 2,045 callable/payload B:

| Purpose | Entry | Whole B |
| --- | --- | ---: |
| Ellipse/ribbon heading and magnitude | `48C650` | 248 |
| Six-segment hue conversion | `48C750` | 553 |
| Ping-pong motion and periodic child spawn | `48C980` | 452 |
| Ping-pong initialization | `48CB50` | 323 |
| Heading toward related target | `48CCA0` | 314 |
| Shared unparented/parented spawn forwarding | `59B6C0` / `5B8ED0` | 78 / 77 |

The five motion units passed selected cold replay, then the two new forwarding
units passed their selected cold replay. No existing source, shared header,
profile or comparator changed, and no all-unit replay was run. All 50 external
relocation sites and every COFF-defined literal in the five motion helpers are
resolved and verified. These helpers own no switch tables; their complete RET
boundaries and following outside-owner alignment were independently read.

The ribbon helper computes length from the scaled **unrotated** vector. The
rotated coordinates round separately before atan2; their length is not reused.
Real double partial products preserve the observed call and square/add order.
The hue helper uses signed phase modulo 360 and double arithmetic followed by
natural unsigned-byte conversion; it needs no hand-emitted conversion code.

The initializer's virtual slot `+0C` targets `4652A0` in independently read
AttackObject/CharacterObject/SakuyaObject/RemiliaObject primary vtables. Its one
DWORD argument load feeds only `TEST AX`, `STORE AX` to `13E`, and a decrement
loop tested through AX; upper bits have no reachable consumer. A local `short`
sequence view therefore models the independently established word contract,
while retaining the real four-byte stack argument/RET4. It restores the six
remaining call-setup byte differences. This does not uniquely recover the
original nominal source declaration. The existing shared `int` view has the
same low-word sequence behavior and was not changed.

All 42 examined roster Object primary vtables share spawn slots `44/48` at
`59B6C0/5B8ED0`. The wrappers forward complete DWORD argument slots through
owner `398` -> manager `6F8`, with related `16C` and parent zero/self. The typed
manager interface calls real slot `04` and returns the new object pointer.
Downstream managers store facing/layer bytes; that does not establish the
original nominal formal widths of the DWORD-preserving forwarding wrappers.
Cold-replay records are in `.analysis/exact/<unit>.json`. Each source investigation
has its corresponding ignored `.analysis/object-*-next/` directory; the
initializer's accepted candidate is `object-motion-init-next/word-sequence/`.

---

## Adjacent animation and object helpers

Seven additional complete functions are accepted: animation color dispatch
`439040` (315 callable /332 owned B, including its four-entry switch table and
alignment), crop setup `438FC0` (88 B), position-based stage height `439360`
(65 B), and the four object helpers `48CDE0/48CE30/48CE90/48CF60`
(66/86/200/82 B). Their pinned-profile cold replay passed, together with the
12 existing units affected by the animation-frame header and StageGeometry TU.
Every relocation and COFF literal uses the unchanged strict comparator.

Independent TH123 reads establish that phase 4 at `48CE30` clears index `194` and
returns 1 while preserving phase `190` and counter `396`; only phase 8 increments
the counter. The common owner link in `48CE90/48CF60` is `364`, distinct from
the roster object link `398`. Color dispatch supports 0/1/2/3; the TH105 five-mode reference does
not apply unchanged. Crop source offsets are signed WORDs at frame `C/E`; height
lookup rounds with double 0.5 and clamps the two outer bounds.

Two other complete animation transform hypotheses remain private at
`.analysis/animation-render-transforms-next/`:438E00 (439 B) and439190 (456 B).
Each has the same five-byte FILD/PUSH-EDI ordering mismatch as its already
nonexact TH105 reference; all subsequent bytes agree. This is not acceptance.
The reference's prior local/type/LTCG experiments and the independent TH123
stack-equivalence audit are linked in
`.analysis/adjacent-leaves-next/render-scheduling-audit.md`. Do not repeat that
grid or publish these functions as exact.

---

## Verified Vtable Slots & 21-Character Root Matrix

Verified directly against `.analysis/rtti-vtables.json`, `config/functions.csv`,
and `config/matches.csv`.

### Vtable Slot Offsets (`sub_offset == 0`)

- **Fighter (`CharacterEx` / `.?AV<Char>@@`)**:
  - `+0x28` (slot 10): `ActionState` (`update_action_state`)
  - `+0x2C` (slot 11): `animationobject-render-main` (`0x00438D20`, exact, 213B)
  - `+0x3C` (slot 15): `ActionInitialization`
  - `+0x50` (slot 20): `InputPolicy`
  - `+0x58` (slot 22): `CpuActionPolicy` (`update_cpu_action_policy`)
  - `+0x5C` (slot 23): `ControlMode` (`update_control_mode`)
- **CharacterObject (`.?AV<Char>Object@@`)**:
  - `+0x28` (slot 10): `ObjectUpdate` (`update_action_state`)
  - `+0x3C` (slot 15): `ObjectActionEntry`
  - `+0x44` (slot 17): `spawn_unparented` (`virtual void *(int, float, float, unsigned char, signed char, const void *, int)`)
  - `+0x48` (slot 18): `spawn_parented` (`virtual void *(int, float, float, unsigned char, signed char, const void *, int)`)

### 21-Character Matrix (TODO shows Ghidra callable B; EXACT shows verified payload B)

| Character (RTTI) | `F+28` ActionState | `F+3C` ActionInit | `F+50` InputPolicy | `F+58` CpuPolicy | `O+28` ObjectUpdate | `O+3C` ObjEntry |
| --- | --- | --- | --- | --- | --- | --- |
| `Reimu` | `0x00490490` (95,139B) | EXACT (5,154B) | EXACT (10,184B) | EXACT (16,573B) | `0x004B1070` (39,397B) | EXACT (8,136B) |
| `Marisa` | `0x004BD430` (77,297B) | EXACT (3,590B) | EXACT (10,744B) | EXACT (16,907B) | `0x004D5200` (59,624B, WIP; not exact) | EXACT (12,776B) |
| `Sakuya` | `0x004E7650` (89,054B) | EXACT (3,096B) | EXACT (9,524B) | EXACT (16,541B) | `0x00501BE0` (45,090B) | EXACT (11,640B) |
| `Alice` | `0x005100B0` (57,538B) | EXACT (2,392B) | EXACT (9,984B) | EXACT (17,009B) | `0x00527280` (87,760B) | EXACT (16,000B) |
| `Patchouli` | `0x00541290` (76,244B) | EXACT (3,530B) | EXACT (10,616B) | EXACT (16,541B) | `0x00558DF0` (63,436B) | EXACT (15,676B) |
| `Youmu` | `0x0056CBE0` (49,959B) | EXACT (2,330B) | EXACT (8,264B) | EXACT (16,541B) | `0x0057D0B0` (33,899B) | EXACT (7,472B) |
| `Remilia` | `0x005879A0` (75,288B) | EXACT (2,836B) | EXACT (8,096B) | EXACT (16,541B) | **EXACT (23,316B)** | EXACT (6,232B) |
| `Yuyuko` | `0x005A5800` (73,286B) | EXACT (3,102B) | EXACT (8,980B) | EXACT (16,541B) | **EXACT (45,724B)** | EXACT (14,063B) |
| `Yukari` | `0x005CA930` (70,138B) | EXACT (4,737B) | EXACT (10,320B) | EXACT (16,541B) | **EXACT (41,644B)** | EXACT (10,008B) |
| `Suika` | `0x005EE620` (101,293B) | EXACT (3,439B) | EXACT (9,268B) | EXACT (16,541B) | **EXACT (57,980B)** | EXACT (11,120B) |
| `Udonge` | `0x0061D570` (81,058B) | EXACT (5,314B) | EXACT (9,292B) | EXACT (16,541B) | `0x00636360` (44,079B) | EXACT (12,552B) |
| `Komachi` | `0x006448B0` (72,012B) | EXACT (2,656B) | EXACT (8,052B) | EXACT (16,541B) | **EXACT (35,720B)** | EXACT (7,692B) |
| `Aya` | `0x00665160` (74,884B) | EXACT (2,843B) | EXACT (10,380B) | EXACT (16,661B) | `0x006800F0` (22,930B, WIP; not exact) | EXACT (5,999B) |
| `Iku` | `0x00687970` (74,973B) | EXACT (3,360B) | EXACT (9,208B) | EXACT (16,541B) | **EXACT (41,156B)** | EXACT (8,515B) |
| `Tenshi` | `0x006AB320` (62,695B) | EXACT (3,899B) | EXACT (9,620B) | EXACT (16,541B) | `0x006C3950` (57,285B) | EXACT (10,898B) |
| `Chirno` | `0x006E31A0` (74,523B) | EXACT (3,188B) | EXACT (10,046B) | EXACT (16,907B) | `0x006FDFF0` (80,537B) | `0x007120D0` (31,345B) |
| `Meirin` | `0x0071A5E0` (72,397B) | EXACT (2,590B) | EXACT (8,148B) | EXACT (16,907B) | `0x007304D0` (34,486B) | `0x00738F70` (10,566B) |
| `Sanae` | `0x0073C1B0` (59,101B) | EXACT (2,862B) | EXACT (9,900B) | EXACT (16,907B) | `0x0074F190` (71,594B) | `0x00760E10` (16,172B) |
| `Suwako` | `0x00765AB0` (114,444B) | `0x007829F0` (2,893B, WIP) | EXACT (13,500B) | EXACT (16,907B) | `0x007876D0` (70,611B) | `0x00799000` (23,568B) |
| `Utsuho` | `0x0079F440` (88,832B) | `0x007B5F10` (3,549B, WIP 58/59) | EXACT (10,045B) | EXACT (16,907B) | `0x007BA1F0` (83,809B) | `0x007CEF20` (19,423B) |
| `Namazu` | `0x007D4400` (89,358B) | EXACT (3,163B) | EXACT (7,956B) | EXACT (212B) | `0x007EE460` (37,054B) | `0x007F78C0` (12,538B) |

### Shared Battle, Effect & Weather Roots — All 11 Exact

| Root | Target VA | Callable B | Payload B | Source |
| --- | --- | ---: | ---: | --- |
| `FighterCommonActionState` | `0x00483F40` | 11,837 | 12,379 | `src/battle/FighterCommonActionState.cpp` |
| `CommonFighterActionInitialization` | `0x0048B210` | 4,519 | 5,176 | `src/battle/CommonFighterActionInitialization.cpp` |
| `CommonObjectActionEntry` | `0x0048D000` | 2,536 | 2,834 | `src/battle/CommonObjectActionEntry.cpp` |
| `CommonObjectUpdate` | `0x0048DB20` | 10,224 | 10,608 | `src/battle/CommonObjectUpdate.cpp` |
| `EffectObjectUpdate` | `0x006D4EA0` | 9,006 | 9,560 | `src/battle/EffectObjectUpdate.cpp` |
| `EffectObjectActionEntry` | `0x006D7400` | 2,806 | 3,120 | `src/battle/EffectObjectActionEntry.cpp` |
| `InfoEffectUpdate` | `0x006D8030` | 18,455 | 19,176 | `src/battle/InfoEffectUpdate.cpp` |
| `SystemEffectObject::update_state` | `0x006DCE30` | 248 | 248 | `src/battle/SystemEffectObject.cpp` |
| `WeatherEmission` | `0x006DCF60` | 16,500 | 16,648 | `src/battle/WeatherEmission.cpp` |
| `WeatherEffectUpdate` | `0x006E1070` | 5,674 | 6,139 | `src/battle/WeatherEffectUpdate.cpp` |
| `WeatherEffectActionEntry` | `0x006E2870` | 1,832 | 2,139 | `src/battle/WeatherEffectActionEntry.cpp` |

Additional notes:
- **All 21 fighter input policies (`+0x50`) are exact.** Each primary RTTI vtable
  slot resolves to its complete accepted owner, including Namazu at `0x007EC540`.
  Namazu passed 7,956 B with all three jump tables, 231 relocations and literals.
- All `CHandleManagerEx` / `TObjectManagerBase` / `CharacterObjectManager` template
  instantiations (161 exact units) and roster constructors/pools/spawns across all 21
  characters are exact.
- **CPU+58 sharing**: `Reimu`, `Marisa` (shared by all 5 new playable characters),
  `Alice`, `Default` (shared by 11 returning characters), and `Aya` are 100% exact;
  `Namazu`'s separate 212B override (`0x007EA6F0`) is now exact too.
  Every distinct roster CPU policy implementation has a complete strict replay.
- **Namazu control mode (`+0x5C`) is exact** at `0x007EA7D0`: 1,452 callable B,
  1,728 B with both switch jump/index tables, and 42 verified relocations.
  Its four directional arms independently calculate both horizontal and vertical
  policy values before the shared scale/state/action footer. Moving the vertical
  calculation to a common footer changes both call placement and tail merging.
- **Remilia and Youmu control modes (`+0x5C`) are exact** at `0x0059A520`
  (1,368 B) and `0x00579650` (1,300 B), each including both switch jump/index
  table pairs. Every callee, literal and field was verified against TH123.
  Remilia and Namazu character resets (`+0x44`, 26 B and 43 B) are also exact,
  including the shared `0x0048B000` thiscall tail and the `-6.0f` literal.
- **Reimu control mode (`+0x5C`) is exact** at `0x004ABEE0`, 1,748 B with both
  switch jump/index table pairs and 46 verified relocations. TH123 adds hitstun
  gates, active-policy guards, randomized movement and a separate cycle counter;
  these differ substantially from TH105 and were reconstructed from TH123.
- **Marisa control mode (`+0x5C`) is exact** at `0x004D07B0`, 2,124 B including
  the switch jump/index table pair and 83 verified relocations. Its TH123 policy
  includes three hitstun gates, 33 random calls, four directional movement arms
  per policy group, and distance-dependent action selection.
- **Komachi and Sakuya control modes (`+0x5C`) are exact** at `0x00656640`
  (1,700 B, two switch jump/index table pairs, 33 relocations) and `0x004FD720`
  (2,116 B, five complete switch tables, 61 relocations). Their policy motion
  fields are TH123 `+0x854/+0x858`; Sakuya's match identifier is `0x008971D4`.
  Independently audited primary vtables now identify 19 of 21 control modes as exact.
- **Aya and Yuyuko control modes (`+0x5C`) are exact** at `0x0067BB90`
  (2,004 B, 58 relocations) and `0x005B7AD0` (1,688 B, 62 relocations).
  Each includes its complete switch payload; Yuyuko's object emission loop,
  parameter array, derived counters `+0x890/+0x894/+0x898`, spawn call and wave
  dispatch are reconstructed as ordinary VC8 C++.
- **Udonge and Tenshi control modes (`+0x5C`) are exact** at `0x006316A0`
  (1,816 B, 59 relocations) and `0x006BED60` (3,268 B, 61 relocations).
  The comparison includes Udonge's angle-query/object emission path and Tenshi's
  full health-dependent phase machine, all owned switch tables, and literals.
- **Iku and Yukari control modes (`+0x5C`) are exact** at `0x0069A310`
  (2,916 B, 98 relocations) and `0x005DC030` (4,260 B, 151 relocations).
  Iku's burst loops and Yukari's health-dependent emission paths are included.
  Yukari's last counter moved to TH123 `+0x8D0`; do not apply a uniform TH105
  layout shift to that field.
- **Utsuho and Sanae control modes (`+0x5C`) are exact** at `0x007B5490`
  (1,724 B, 42 relocations) and `0x0074ADA0` (1,436 B, 44 relocations).
  Utsuho preserves the early health guard that determines the shared action
  footer; Sanae's random state selection casts the comparison to `short` before
  adding one. Both include every owned jump table and literal.
- **Suwako control mode (`+0x5C`) is exact** at `0x00782090`, 2,232 B with
  all three owned switch tables and 58 relocations. Its object emission guard
  reads both fighter health values and `+0x888`; cooldown scaling uses the
  original promoted `0.33f`/`0.66f` constants at quarter/half health thresholds.
- **Meirin control mode (`+0x5C`) is exact** at `0x0072C5D0`, 2,846 B and
  69 relocations. It includes integer-truncated distance, all biased random
  selectors, state fallthrough and dead-opponent handling; no switch payload
  exists outside this complete callable owner.
- **Alice and Patchouli control modes (`+0x5C`) are exact** at `0x005229B0`
  (3,032 B, 102 relocations) and `0x00554110` (2,908 B, 87 relocations).
  Both include all four switch tables, periodic state toggles and complete
  movement policies. Patchouli's health-dependent emission and cooldown scaling
  are also covered. Chirno and Suika are the two remaining control owners.
- **Object secondary-animation helpers are exact**: alpha/color update at
  `0x004B0EF0` (35 B), conditional release at `0x004B0F20` (43 B), and default-frame
  replacement at `0x004B0F50` (274 B). Replacement uses genuine checked VC8
  `std::map`/`std::vector` access, the independently verified `0xA8` object-frame
  stride, renderer pointer `+0x354`, constructor cleanup, and original `/GS`
  handling. All 14 relocations across the three complete functions are replayed.
  The separate indexed-frame replacement at `0x00501AB0` remains private WIP.
- **Character-wave dispatch is exact** at `0x00464980` (37 B). Its unsigned
  index guard accepts `0..255`, verified directly from TH123; the previous
  source-only method retained a `0..63` guard. The sibling forwarded-hit method
  remains exact after the affected translation unit's cold replay.
- **Critical-section wrapper lifecycle is exact**, including the previously
  accepted constructor and now the destructor at `0x0040AF10`, compiler-emitted
  scalar deleting destructor at `0x0040AEE0`, and enter/leave at
  `0x0040AF30`/`0x0040AF40` (80 new B). Native IAT entries independently identify
  the four Win32 critical-section functions; the vptr and `+4` member offset
  agree with the accepted constructor.

---

## Verified TH105 -> TH123 Struct Layout Shifts

Confirmed across exact-matched `FighterCommonActionState.cpp`, `SuikaObjectUpdate.hpp`,
`KomachiObjectUpdate.hpp`, `YukariObjectUpdate.hpp`, `IkuObjectUpdate.hpp`,
`YuyukoObjectUpdate.hpp`, `CpuActionPolicies.hpp`, and `MarisaObjectUpdate.hpp`:

### `CharacterObject` / `AttackObject` (`O+28` / `O+3C`)

| Field (TH105 name) | TH105 offset | TH123 offset | Delta |
| --- | --- | --- | --- |
| `x_ec`, `y_f0`, `velocity_x_f4`, `velocity_y_f8`, `gravity_100`, `facing_104`, `color_*_110..113`, `blend_mode_114`, `add_b/g/r_118..11a`, `scale_11c..120`, `rotation_12c`, `action_13c..time_counter_144`, `frame_data_158`, `target_170` | `+0x000..+0x170` | `+0x000..+0x170` | `+0x00` |
| `word_174` (health), `byte_17c`, `field_180` (hit state), `byte_184`, `word_186` | `+0x174..+0x186` | `+0x184..+0x196` | `+0x10` |
| `lifetime_330` (`CObjectBase`), `byte_33c` (`byte_358`), `params_340`, `word_344` | `+0x330..+0x344` | `+0x34c..+0x360` | `+0x1c` |
| `word_364`, `word_366`, `word_368`, `word_374`, `field_370..380`, `word_384` | `+0x364..+0x384` | `+0x36c..+0x38c` | `+0x08` |
| `owner_348`, `related_34c` | `+0x348..+0x34c` | `+0x398..+0x39c` | `+0x50` |

- `spawn_unparented` (`+0x44`) and `spawn_parented` (`+0x48`) are virtual methods on the
  primary `AttackObject` base, and their `layer` parameter (as well as `spawn_owned`'s
  `layer` parameter) is **`signed char`** (NOT `int`).
- `FrameData` hit/anchor offsets verified in TH123: `offset_x_88`, `offset_y_8c`,
  `offset_x_98`, `offset_y_9c`, `type_a0` (`short`).
- The `default:` branch of `O+28` (`ObjectUpdate`) calls `update_default_action()`
  (`0x0048DB20`), **not** `advance_frame()` (`0x00438C60`).

### `CharacterEx` (Fighter / Owner)

| Field (TH105 name) | TH105 offset | TH123 offset | Delta |
| --- | --- | --- | --- |
| Base fields through `target_170` | `+0x000..+0x170` | `+0x000..+0x170` | `+0x00` |
| `health` (`word_174`), `max_health` (`word_176`), `phase_state` (`field_180`), `word_186` | `+0x174..+0x186` | `+0x184..+0x196` | `+0x10` |
| `byte_47e` | `+0x47e` | `+0x49a` | `+0x1c` |
| `counter_482`, `word_484`, `word_488`, `unknown_490` | `+0x482..+0x490` | `+0x4a0`, `+0x4a4`, `+0x4a6`, `+0x4ac` | `+0x1c..+0x20` |
| `gate_48c` (Sakuya 818 owner gate) | `+0x48c` | `+0x4a8` | `+0x1c` |
| `word_4a8`, `word_4ac`, `word_4b2`, `word_4b4`, `byte_4b6`, `weather` (`field_4b8`) | `+0x4a8..+0x4b8` | `+0x51c..+0x52c` | `+0x74` |
| `field_4dc` | `+0x4dc` | `+0x564` | `+0x88` |
| `terminal_pending_4e9`, `terminal_finalize_4eb`, `byte_4ec` | `+0x4e9..+0x4ec` | `+0x574..+0x577` | `+0x8b` |
| `counter_558..55c` | `+0x558..+0x55c` | `+0x5e4..+0x5e8` | `+0x8c` |
| `skill_604..60f`, `peer_component_6ac`, `field_6b4..6c8`, `state_72c..73c` (`word_730` at `0x7d0`, `field_7dc` at `0x7dc`) | `+0x604..+0x73c` | `+0x6a4..+0x7dc` | `+0xa0` |
| `byte_751` | `+0x751` | `+0x7f5` | `+0xa4` |
| `policy_counter_764..76e`, `flag_776` | `+0x764..+0x776` | `+0x818..+0x82a` | `+0xb4` |
| `motion_x_778..policy_scale_788` | `+0x778..+0x788` | `+0x854..+0x864` | `+0xdc` |
| `word_78c`, `word_78e` | `+0x78c..+0x78e` | `+0x86c..+0x86e` | `+0xe0` |
| `word_7a0..7a8`, `field_7ac`, `field_8a0..8a4`, `byte_8a8` | `+0x7a0..+0x7ac` | `+0x88c..+0x8a8` | `+0xec` |

Check a shared view's compiled layout before reusing it. In particular,
`Collision.hpp::Fighter` still has legacy health/gate/skill-table offsets
`0x174/0x48C/0x604`; the Sakuya update reads `0x184/0x4A8/0x6A4` through its
independently verified private owner view. Native accesses and explicit VC8
`offsetof` checks establish these locations.

---

## Parked WIPs (Stored in `.analysis/wip/characters/`)

To keep `src/` and `git status` 100% clean (only verified exact units live in `src/`),
unfinished WIPs are stored in gitignored `.analysis/wip/characters/`. Copy any file/pair
back into `src/characters/` (or a scratch dir) when resuming:

| File in `.analysis/wip/characters/` | Target VA | Callable / Payload B | Status & Remaining Diff |
| --- | --- | --- | --- |
| `MarisaObjectUpdate.{hpp,cpp}` | `0x004D5200` | 59,624 / 60,756 B | **Not exact.** Current COFF extent 60,764 B; target frame `0x340` restored. All 1,370 external relocation sites resolve consistently to 173 symbols; all 890 COFF literal uses pass byte checks. The strict owner gate rejects the eight extra trailing bytes. Remaining instruction differences: `812, 827, 861, 862, 869, 910, 920`, plus resulting table/alignment drift. Current source, binding recipe, strict rejection, and experiments are documented in ignored `.analysis/wip/marisa-audit-20261202/README.md`. The former 99.76% figure was only a length ratio. |
| `AyaObjectActionState.{hpp,cpp}` | `0x006800F0` | 22,930 / 23,456 B | Equal full extent; 129 non-relocation probe byte differences in `0x630..0x6cc` (`case 810` constant-5 hoist). Strict acceptance remains pending. Audited source-shape experiments in `.analysis/aya-work/SUMMARY.md`; original WIP unchanged. |
| `UtsuhoActionInitialization.cpp` | `0x007B5F10` | 3,549 / 4,220 B | COFF 4,200 B versus target payload 4,220 B: `415/416` prefix over-shared with `404/406` (17 instruction B plus 3 alignment B). No strict exact claim. Experiments recorded in `.analysis/utsuho-work/SUMMARY.md`; original WIP unchanged. |
| `SuwakoActionInitialization.cpp` | `0x007829F0` | 2,893 / 3,601 B | `3,617 / 3,601 B` (close). |

**SakuyaObjectUpdate now has a complete private TH123 source hypothesis** at
`.analysis/sakuya-object-next/blend_correct.cpp`, with its typed MI/owner header
and resumable evidence indexed by `CURRENT.md` and `CURRENT.json` there.
The target is `0x00501BE0`: 45,090 callable / 45,800 owned bytes, all 13 switch
tables. The complete 45,784 B candidate is strictly rejected; all 1,124
relocations and 638 object literal references resolve and verify, but branch,
FP evaluation and stack-layout differences remain. Every direct helper call
count agrees with native. These diagnostics grant no exact credit. The native
has 639 literal references because 823's two deceleration bodies remain separate.
Actual c2 tracing found early alpha DAG extraction followed by suffix merging;
a single positive-arm control restored both deceleration bodies but still failed
the complete owner check. Hoisting all 41 real packet arrays was byte-neutral.
A narrowly justified803 explicit-float-facing cast was also whole-function
byte-neutral, including all1,124 relocation descriptors; see the ignored
`.analysis/sakuya-fp-memory-next/facing-float803-neutral.json`.
Use the independent action/field/constant reviews and rejected-candidate ledger
in `CURRENT.md`; keep this source private until full strict acceptance.

**TenshiObjectUpdate also has a complete private TH123 source hypothesis** at
`.analysis/tenshi-object-next/work/reviewed.cpp`, with its typed MI/owner header
and hashes in `CURRENT.json`. Its complete 58,412-byte owner has 27 unequal bytes;
no Tenshi update unit is registered. Both older and added actions were reviewed
against TH123, including 811's self scalar-publication receiver, 848's complete
integer action/frame gates, 853's revised timer/events and final Y-before-X RNG
order, 997's owner word 92E, and weather 19 in 960/961/962. The 822 late-fade CFG and
complete spawn argument arms restore native block placement. A real double
Y-square partial restores 812's x87 square order without adding a float store.
817's four deadlines remain integers; its frame/owner bindings follow actual
call-crossing lifetimes rather than a blanket owner cache. The remaining 817/820
codegen questions are indexed in `CURRENT.md`. A small diagnostic established
that generic field addresses use a pointer-add expression; a targeted full-TU
observation then captured 820's actual iterative C2 operand ranks. The field
expression ranks above the local float step, matching the current field-first
load. The observation preserves all owner bytes and relocation descriptors.
Inlining the real arithmetic, binding field addresses, and extracting the paired
orbit operation were whole-owner neutral. A double step instead changes native
DWORD spills to QWORD and is rejected. Do not repeat these source/type/helper
controls. The exact baseline is 967 functions, including the four independently
accepted dependencies above, the inclusive-range query and four construction/
destruction units; the Tenshi update root still receives no credit.

**PatchouliObjectUpdate has a complete private TH123 hypothesis** at
`.analysis/patchouli-object-next/work/positive_fades.cpp`, with the checked
`PatchouliObjectUpdate.geometry.hpp` hierarchy and hashes in `CURRENT.json`.
All 37 actions were independently reviewed. The fixed complete native owner
is 64,496 B: 63,436 callable B plus 27 tables/alignment, immediately abutting
accepted initializer `5689E0`. The candidate remains nonexact at 64,308 B;
full-owner comparison finds 58,973 raw unequal bytes. Its 188-byte extent gap
is not a mismatch count. All 1,924 relocations and 1,142 literal sites are
resolved/verified; all 31 direct-helper counts and 164 indirect calls agree.

Actual RTTI independently confirms the nine-node ancestry and spawn-slot
ownership. A full-TU hardware-breakpoint observation captures real C2 tail-merge
decisions while preserving every byte and raw relocation of the former source.
The compatible hierarchy model covers the full +4 rendering receiver; one
positive-arm fade correction aligns the affected 827/860/862/970 control-flow
shapes. Remaining work concerns 801's early shared-motion placement, commutative
x87 operand ranks and 900's parent member-slot lifetime. The previous source,
neutral/rejected controls and bounded-trace limitations are retained locally.
Neither candidate has a registered match unit or receives exact credit.

The latest Marisa audit restores `801`'s shared fade with a natural inline helper,
`862`'s shared alpha/RGB tail, and `910`'s four-entry landing difficulty table.
Parse the actual dispatch tables: `928` difficulty 1/2/3 uses intervals **6/3/2**;
an earlier physical-block-order inference incorrectly reversed 1 and 3.
In `865`, keeping `double dy` but directly expanding the float horizontal
distance square restores the target x87 evaluation and comparison flags. Binding
verification also caught two incorrect `854` literals (`0.025f` and `0.1f`, both
double-promoted). None of these local checks grants exact credit to the root.

---

## Proven VC8 SP1 Exact-Matching Patterns

Battle-tested across `Komachi`, `Yukari`, `Iku`, `Yuyuko`, `Marisa`, and the battle/effect roots:

1. **`fild; fmul 8.0; fadd [esi+off]` vs `fld [esi+off]; fild; fmul 8.0; faddp`**:
   When `int t` has lower `sym->id` than `float f`, VC8 compiles `t * 8.0 + f` to
   `fld f; fild t; fmul 8.0; faddp`. Writing `static_cast<float>(t) * 8.0 + f` inserts
   a `CVT_I2F` node (still folded into `fild` with 0 extra instructions) and flips
   `RankAndSortExpr` to emit `fild t; fmul 8.0; fadd f`.
2. **`fild; fchs; fmul 6.0`**:
   Write `(-static_cast<float>(time_counter_144)) * 6.0` (negate the `float` before
   multiplying by `double 6.0`). `-t * 6.0` gives `neg eax; fild; fmul`; `-(t * 6.0)`
   gives `fild; fmul; fchs`; `-static_cast<double>(t) * 6.0` folds to `-6.0`.
3. **Positive guard polarity (`if (ptr != 0) { ... } else { retire(); return; }`)**:
   Moves the `return;` block to the end of the last `case` in a `switch`, preventing
   fallthrough into post-switch `STEP()` so `LayoutBlocks` places the shared post-switch
   block at an earlier `case`.
4. **Separate `if (ENTRY(k)) { retire(); return; }` statements** (with last one `if (ENTRY(last)) retire();`):
   Selects the shared earlier `retire(); return;` host instead of local `je rel8`, and
   prevents VC8 from merging `seq == a || seq == b` into a single `movzx eax, [esi+0x13e]` chain.
5. **Local pointer caching across calls (`MarisaSpawnOwnerView *owner = owner_348; FrameData *fd = owner->frame_data_158;`)**:
   Prevents VC8 from reloading `this->owner_348` and `owner->frame_data_158` after
   non-intrinsic calls like `abs_float(...)` when PE keeps them live in callee-saved registers.
6. **`signed char layer` parameter on spawn functions**:
   Makes `lookup_orientation_sine_quantized_abs(...) > 0.0 ? -1 : 1` compile to VC8's
   `add al, al; mov ecx, 1; sub cl, al; push ecx` byte arithmetic automatically.
7. **`int limit` vs `short limit`**:
   `int limit` emits `movsx edx, dx; cmp edx, ecx`; `short limit` emits `cmp dx, cx`.
8. **Call-bearing guard nesting can change constant hoisting**:
   In `SuwakoInputPolicy`, preserving four non-call conditions in the outer `if`
   and putting `window <= command_window(418)` in its own inner `if` restores
   the target `mov ebp, 2` and subsequent word comparisons. Verified by strict
   13,500 B cold replay, including all 366 relocations and COFF literals.
9. **Preserve source order before late instruction scheduling**:
   Namazu initialization's `510/511` writes `field_7e0 = 0` after the three
   control-state stores. The final x87 store moves earlier, but that source order
   prevents VC8's pre-register-allocation DAG tail merge from absorbing the three
   stores into `500/501`. Keeping the extra float reset last restores the complete
   native block. In `414/416`, horizontal decay must precede the counter clears.
   The complete Namazu owner passed 3,163 B, including all four switch tables and
   122 relocations; no shared header or comparator changed.
10. **Length equality is only a diagnostic**:
   Matching per-case lengths, a matching COMDAT extent, or an instruction comparison
   that normalizes stack operands/branch destinations is not byte-exact acceptance.
   Use the complete strict comparator before adding an `exact` ledger row.

---

## Prioritized Next Waves

1. **Continue `MarisaObjectUpdate` (`0x004D5200`, 60,756B payload)** from
   `.analysis/wip/characters/MarisaObjectUpdate.{hpp,cpp}` and its December 2 audit.
   The former 99.76% claim was a size ratio; no byte-match percentage is established.
   Resolve the remaining code-generation differences, then verify every relocation and literal
   across all 60,756 B before registering it.
2. **Wave 5E — Remaining 7 returning `O+28` (`ObjectUpdate`) roots (~368 KB)**:
   Use the corresponding TH105 sources as structural references. Check their
   recorded acceptance status and current source revision, then independently
   establish the TH123 behavior and complete owned bytes. Case deltas alone do
   not establish that the remaining behavior is unchanged:
   - `PatchouliObjectUpdate` (`0x00558DF0`, 63,436B callable): +7 `[812, 817, 822, 832, 862, 863, 970]`, -0
   - `TenshiObjectUpdate` (`0x006C3950`, 57,285 callable /58,412 owner B):
     complete private C++ hypothesis with **27 actual unequal owner bytes**;
     no exact credit. Resume `.analysis/tenshi-object-next/CURRENT.md` and
     its hashed `CURRENT.json`, rather than regenerating the earlier source.
     All 34 actions, including six added actions `[812, 817, 822, 827, 858, 859]`,
     have independent native reviews. Full comparison covers 30 switch tables,
     224 pointer entries, 225 remap bytes and six alignment bytes through
     `6D1D7C`; the independent initializer starts at `6D1D80`. All 1,894
     relocations resolve, all 1,086 literal reference sites verify, and all
     25 direct-helper counts agree. The two remaining byte-difference regions
     concern 817's phase0 Y-frame load/register choices and 820's angle-step
     addition operand order. Tables and the remaining owner bytes compare equal.
     Only a zero-difference complete strict comparison can admit the unit.
   - `SakuyaObjectUpdate` (`0x00501BE0`, 45,090B): complete private hypothesis;
     resume `.analysis/sakuya-object-next/CURRENT.md`. Seven added actions
     `[820, 821, 822, 823, 860, 861, 862]` and changes within older actions are
     independently reviewed; full strict acceptance is pending.
   - `UdongeObjectUpdate` (`0x00636360`, 44,079B)
   - `ReimuObjectUpdate` (`0x004B1070`, 39,397B)
   - `YoumuObjectUpdate` (`0x0057D0B0`, 33,899B)
   - `AliceObjectUpdate` (`0x00527280`, 87,760B)
3. **Wave 6 — Returning 15 `F+28` (`ActionState`) roots (~1.1 MB)**:
   Inspect TH105 `src/characters/*ActionState.{hpp,cpp}` references, starting with
   the lowest switch-case delta and verifying every TH123 branch and layout.
4. **Wave 7 — New TH123 Characters, Parked WIPs, Engine/UI/Network, & Origins**:
   - 5 new playable characters (`Chirno`, `Meirin`, `Sanae`, `Suwako`, `Utsuho`) + `Namazu` boss.
   - Revisit parked micro-hoist WIPs (`AyaObjectActionState`, `UtsuhoActionInitialization`, `SuwakoActionInitialization`).
   - Remaining 2 fighter `+0x5C` control modes; see local
     `.analysis/control-mode-roster-audit.json` for independently verified targets.
     Returning targets can differ substantially from TH105 (Reimu/Marisa do).
     Suika's low-group counter-4 center path uses RNG4 plus **10.0**, while its
     four edge paths use **12.0**; the TH105 reference source used `12.0` everywhere
     and is itself recorded non-exact. The corrected TH123 private candidate is
     `.analysis/suika-control-audit-next/center10.cpp` (3,592 B versus 3,568 B);
     see its path proof and call ledger before continuing. Chirno's two PUSH8
     arguments are merged before its facing comparison by an early c2 head-DAG
     pass; the observed predicate and rejected control are recorded in
     `.analysis/chirno-push-next/README.md`.
   - Remaining TH105 structural leads in `.analysis/th105-leads.json` & Ghidra-identified engine/UI/network functions.
   - CRT/SDK/game origin classification in `config/origins.csv`.

---

## Fast Workflow & CLI Cheatsheet

```bash
# Verify target binary and pinned toolchain hashes
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py

# Decompile one or more TH123 functions with local headless Ghidra
python3 scripts/ghidra.py decompile .scratch/out.c 0x00558DF0

# Compile one TU with pinned VC8 SP1 (positional args; pass full flags if adding /I...)
./scripts/compile-unit.sh src/characters/Foo.cpp .scratch/Foo.obj
./scripts/compile-unit.sh .scratch/Foo.cpp .scratch/Foo.obj /O2 /GS- /GR /EHsc /MT /I.scratch /Isrc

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
  via `compare-coff-function.py`, keep `src/` free of uncommitted WIPs, and delete
  temporary `.scratch/` / `build/` files after committing.
