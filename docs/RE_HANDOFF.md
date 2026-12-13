# TH123 reconstruction handoff

Source checkpoint before handoff cleanup: `fe7de71` (`main`). The goal is still
100% byte-exact reconstruction of the pinned Japanese 1.10a `resources/th123.exe`.
No whole-product link or full target match has been demonstrated.

## Start here

1. Read [AGENTS.md](../AGENTS.md) and [RE_WORKFLOW.md](RE_WORKFLOW.md). Build with
   the pinned VC8 SP1 (`14.00.50727.762`) in the TH123 Wine prefix; keep heavy
   tasks serial. TH105/TH075 are read-only references, not TH123 bindings.
2. Check [PROGRESS.md](PROGRESS.md), `config/matches.csv`, and
   `config/match-units.toml` before choosing an address or reusing a type. These
   are authoritative for exact status, extent, source, and replay recipe.
   `config/functions.csv` is a mostly unreviewed Ghidra candidate inventory.
3. For a pending function, read the relevant private `CURRENT.md` / `CURRENT.json`
   and its rejected controls before changing code. Compare the full owner,
   including owned tables, named relocations, literals and EH as applicable.
   Context-only, folded aliases, partial segments and matching sizes earn no credit.
4. Cold replay only new or affected units; update the ledgers and regenerate
   progress with `python3 scripts/progress.py`. Commit coherent checkpoints
   using **`gpt-6.1-sol: …`**. See [ORACLES.md](ORACLES.md) for the bounded
   comparators and [RE_CHECKPOINTS.md](RE_CHECKPOINTS.md) for historical proofs.

Snapshot at `fe7de71`: **1,383 exact functions**, **1,059,205 callable bytes**,
**1,099,310 owned bytes** with switch payloads. Callable coverage is **23.32%** of
4,542,539 target `.text` bytes. The 5,558 inventory rows are not a reviewed count
of original source functions. The metrics include library code and do not
establish authored-only or runnable coverage.

## Background workstream (2026-12-12)

At `a6c6e78`: **1,421 exact functions**, **1,069,759 callable B**,
**1,110,009 payload B**; 23.55% of target .text callable-byte coverage.
Four source checkpoints since `1174778` add 24 owners and 5,649 callable B:

- `133588e`: complete stage dispatch `470E40` (1,415 callable / 1,559
  payload B), including switch tables and 26 unwind funclets, plus the
  102-byte three-argument BGCommon constructor with associated EH.
- `acfcc49`: BG04, BG12, and BG16 resource constructors (336, 514,
  869 B), including full EH. Independently verified the new stage layouts.
- `e364616`: stage movement, BG12 bird rendering, ten distinct deleting
  destructors, and two shared phase/render owners. Do not count folded
  BG36/BG37 movement or the other folded virtual slots again. 33 affected
  units passed cold replay.
- `a6c6e78`: complete BG33 scrolling and reflected-overlay renderer
  `473620/1218`, with 59 named relocations and literals verified.

### Follow-up: complete stage renderers and shared initialization

At `0a338f4`, five more source checkpoints add 16 exact owners and 10,860
callable bytes to the background workstream (1,437 total exact owners;
1,080,619 callable B; 1,120,869 owned B).

- `8bed656`: BG34 overlay render `474D10/604` and sprite transform
  `473F50/98`, plus BG38 full render `476D60/1441`.
- `e3249ba`: BG36/BG37 full render `4757A0/1795`, `4762C0/1738`.
- `12fa302`: BG34 complete main render `473FC0/3399`, all 150
  relocations verified. Preserve signed opacity, the original cap expression,
  and the current (rather than wrapped) Y position for the overlays.
- `4c86a0b`: shared background initialization `46FE40/1013` is now
  exact with all EH and literals. Alternate-format branch first in source,
  plus the native TextureManager value return, closes all five residual
  stack-home differences. Both original filename formats and the oversized
  single-tile early return are retained. Five existing direct related units
  replayed exact.
- `0a338f4`: real VC8 checked sprite vector assign, erase, forward and
  backward copy, checked wrappers, uninitialized copy and fill (nine owners,
  772 B). Assignment includes the complete unwind handler and table.
  The explicit SDK insert instantiation also emits real code. Its
  `46FA40` owner and both inline catches were verified in the subsequent
  checkpoint below. Scalar/texture-handle assignment `40C5F0` is still open.

Remaining constructor and transition candidates are NOT exact. Private
sources and controls are in `.analysis/gpt-web-background-next/` and
`.analysis/gpt-web-background-continue/`, objects in `build/gpt-web/`.
The transition setter `46EE90` (407 callable / 424 payload B) retains
12 stack-home differences. BG02 and BG36/BG37/BG38 constructor candidates
have matching extents but instruction differences. Using the true texture
value return is neutral for their remaining discrepancies. BG38's best
527-byte candidate has eight non-relocation differences in second-texture
argument scheduling; extra scoped reference, fill scope, and temporary
value controls did not close it. BG33 constructor `473AF0/1056` has a
natural candidate with the 24-tile grid, two overlays and checked vector
operations; 1,085–1,094 emitted bytes still differ. Its branch-specific
container clear/insert and stack homes need further review. Do not
count any of these as exact, and do not repeat rejected controls without
new evidence. All accepted source checkpoints used bounded cold replay,
not a full-product build.

### Follow-up: sprite insertion, battle camera and skill-card dispatch

Four exact-source/verification checkpoints since `52e5529` add 13 complete
owners, 5,057 callable B and 5,182 payload B. At `80484e4` the local ledger
contains 1,450 exact owners, 1,085,676 callable B and 1,126,051 payload B
(23.90% callable coverage of target .text).

- `f35f371`: native sprite vector insertion `46FA40/824` including both
  inline catches, associated handler and xdata, plus seven previously emitted
  complete SDK/implicit-member owners (including CSpriteEx copy construction
  and assignment). 1,553 B total. These were emitted by existing natural C++
  instantiation; the checkpoint adds full-owner proof, not new handwritten
  implementations.
- `307f6d2`: both battle camera updates `428E20/542` and `429040/931`.
  Remove the inherited upper zoom clamp absent in TH123; the native float
  angle lookup ABI replaces the inaccurate double-return declarations.
  Both existing same-TU camera units also passed replay.
- `f3953ef`: both complete skill-card upgrade dispatchers
  `489660/1044/1108`, `489AC0/911/972` (callable/payload). Signed levels,
  exclusive alternatives, checked sequence access, effect and refresh calls;
  49 relocations including both owned switch tables verified.
- `80484e4`: card-weather resource adjustment `483D60/76` with native
  short conversion and all six relocations.

Uncredited experiments retained for continuation:

- `.analysis/gpt-web-skill/SystemCard.cpp`: full system-card dispatch
  `48A700/2290` candidate emits 2,295 B, but register assignment and
  branches still differ. The separate weather adjustment is now credited;
  the dispatch candidate itself was not exact at that checkpoint. Both
  `48A700` and `469C70` were subsequently closed below. `gate.c` preserves
  the original decompiler evidence.
- `.analysis/gpt-web-body-collision/BodyCollision.cpp`: TH123 field-adjusted
  candidate for `47B840/1862` emits 1,808 B; arithmetic and field-load
  scheduling remained unresolved at that checkpoint. The native-context
  revision and complete proof are now accepted locally below.
- `.analysis/gpt-web-background-finish/`: typed-handle alternatives
  for BG33/BG36/BG37/BG38 and new BG34 constructor candidates. BG34
  unsigned/typed variants emit 2,038/1,998 B against 2,020 native B.
  No shared header/layout change accepted. The previous BG38 best
  remains eight instruction-byte differences.
- `.analysis/gpt-web-transition/`: additional natural alpha/temporary
  expression controls do not resolve the 12 stack-home differences
  of `46EE90`. Do not repeat the same controls without new evidence.

Only newly registered or directly affected units were cold-replayed.
No complete product build or central Factory acceptance was requested.

### Follow-up: close system-card runtime and body collision

At `f3e55a0`, six more implementation/verification commits since
`573508a` add **22 exact owners and 7,908 callable/payload B**. The local
ledger contains 1,472 functions, 1,093,584 callable B and 1,133,959 payload B.

- `cb69bcf`: card consumption `469C70/518` exact, 14 relocations;
  native signed-byte index and count, checked queue iterator, history
  deque at +5FC and effect publication. Existing entry-ready and front
  selection methods replayed exact.
- `98d08c3`: ten genuine SDK/implicit member providers (1,805 B),
  including range erase `469530/515`, single erase `469920/108`,
  checked iterator arrow, copy and backward-copy paths, and CSprite assignment.
  These are compiler-emitted providers of the actual card-consume source.
- `2c86dcf`: complete system-card dispatch `48A700/2290` with 81
  relocations. Key correction is direct card ID assignment before angle
  clearing, not a separate saved value. Use the actual checked deque and
  canonical signed-byte consumption interface. Both previous skill-card
  upgrades and weather adjustment also passed.
- `3ed5922`: draw `469990/259` and rotate `469B60/265`, each with
  44-byte handler and 44-byte xdata; native embedded spell data at +57C,
  resource charge/limit and four copy/growth/append/destruction owners.
  1,103 B total; all 20 affected units passed.
- `7672942`: reshuffle `469AA0/179`, return spell ID `435D40/16`,
  checked deque tidy `468C80/135`. All 89 previously registered units
  affected by the shared card/spell declarations replayed exact.
- `f3e55a0`: complete body collision `47B840/1862` and 34 named
  relocations. Native receiver +0C fighter pointer array and +564/+744/
  +74C fighter fields replace the stale TH105 aliasing view. Both edge
  owner bytes start at FF, independently verified in the emitted COFF
  and target. All five existing collision/geometry providers replay exact.

Private sources and failed controls remain under
`.analysis/gpt-web-card-chain/` and `.analysis/gpt-web-body-collision/`.
The previous 2,295-byte system-card and 1,808-byte collision candidates
are superseded by `SystemCard-reviewed.cpp` and `BodyCollision-canonical.cpp`.
The older skill-card caller views still carry int-argument aliases; the
native consumption implementation uses signed byte arguments and the new
system-card caller uses it directly. These aliases do not establish a
whole-product link. Background constructor and transition residuals were
not resolved in this checkpoint. No full-product build or global cold replay
was run; no central Factory acceptance requested.

## 2026-12-12 checkpoint: roster factory and native scenario/font lifecycle

Base `8110a86`; five implementation commits through `8671bb0` add
14 exact owners, 4,455 callable bytes and 4,545 payload bytes.

- `d4688c5`: score secondary-character availability `42EE80/40`;
  session guard and network check. All 26 selected units (25 existing plus
  the new owner) in the ScoreData header closure replayed exact.
- `e146ba7`: synchronous fighter slot factory `46DA40/1058` and full
  1,148-byte payload, 70 primary relocations and 21 construction unwind
  funclets (258 handler bytes and 204 xdata bytes). The 21 constructor
  bindings are witnessed by native allocation extents and RTTI. Keep the
  allocation-facing roster classes separate from the older constructor
  views until their actual layouts and signatures have been unified.
- `dbd4792`: native scenario constructor `462330/1670` with 95 primary
  relocations, 203 handler bytes and 140 xdata bytes; all 26 command
  registrations, native Japanese font name and member construction.
  `ScenarioNativeLifetime` has its observed map at +33C, lists at
  +348/+354/+360, script +36C, result +3A0, layer owner +4C8, strings
  +7E8/+804/+820, pending owner +858 with deque at +860. Its reconstructed
  member extent is 0x874. **The older CScenarioData (0x524) and
  BattleManagerSceneLifetime (0x528 scenario) views are stale layout
  hypotheses**; do not infer whole-object allocation or runtime correctness
  from their previously matched call bodies. Review the other scene methods
  and containing battle managers before unifying these layouts.
- `0c27ecc`: native scenario balloon layer initialize `45AF80/333`,
  list sentinel `45C990/29`, list clear `45B910/150`, release
  `45BA20/50`, clear-entries `45BA60/11`, constructor and destructor
  `45DB40/128`, `45DBC0/128`. Five actual sprite/texture members and the
  checked SDK list replace the opaque layer storage. All three associated
  EH owners, six literal definitions, and the parent scenario constructor
  replayed exact. Remaining entry fields are opaque at their observed offsets.
- `8671bb0`: font constructor `4116D0/138`, destructor `411760/210`,
  gradient/configuration `411840/439`, private list tidy `4085D0/71`.
  Native source requires real VC8 /GL + LTCG; ordinary COFF emitted
  142/203/404 bytes. New bounded `font-owner-v1` graph checks all four
  complete owners, existing sentinel `412C80/26` (no duplicate credit),
  fixed named call sites, real CRT providers, literals, CFG and owner
  boundaries. Six positive/negative tests in `test-font-owner-pe.py`
  pass. The private tidy uses the native ESI receiver; do not export it
  or invent an ordinary-call wrapper.

The actual unfinished general attack-hit owner `47AA50`, collision prep
`465E10`, background constructor residuals and larger per-character
updates remain open. Scenario lifetime dependencies and the full destructor
were subsequently completed in the checkpoint below. Local diagnostic sources and score replay log are in
`.analysis/gpt-web-combat-next/`. Only affected/new units were replayed;
no whole-product link, global cold replay, or central Factory acceptance
has been claimed.

## 2026-12-12 checkpoint: native scenario runtime and four-slot lifecycle

Base `f0688ae`; seven implementation commits through `91d281d` add
33 complete exact owners, 5,269 callable/payload bytes (1,519 owners total).

- `1ceefb0`: `4606C0/476` complete native scene destructor, associated
  unwind handler/xdata (203/140 bytes), `43F3C0/8` pending-owner destructor,
  and `4608A0/92` page load. Constructor/destructor use the shared
  `ScenarioNativeLifetime.hpp` layout; page load hides/resets result UI.
- `fc0b8c8`: 15 real SDK tree/list lifetime providers, 1,911 bytes.
  Full `45E010/857` checked single-node tree erase and associated EH
  verified; the inventory's 802-byte candidate is short. Likewise the
  full `460660/52` map and `45D490/29` list destructors are longer than
  their old inventory estimates. No padding or shortened owner credit.
- `65a5330`: `46E9E0/103` rebuild, `46EA50/69` release, `46EAA0/38`
  activation, `46E7F0/50` list append. The native slot context has four
  pointers at +28, four activity bytes at +38, vector at +3C and release
  list at +4C, not the previous three-slot hypotheses.
- `d3c6477`: `45C6B0/90` configure, `45FF70/61` clear and
  `45FFB0/399` full reset, including slot 3 release and verified string
  and list calls. Window X/Y at +328/+32C; width/state/color at
  +330/+334/+338. 28 affected owners replayed exact.
- `8fdcb91`: `460140/1052` full scenario render (46 relocations),
  `45B8C0/76` balloon-layer traversal. 30 affected owners replayed.
  The compiler-emitted member pointer thunk binds to `45C630`;
  the existing `45EE90` implementation is still a differently named
  provider and requires nominal type unification for a whole-product link.
- `b8007d8`: `45D160/411` complete alpha fade/update with checked list
  removal, `45BE90/260` result rendering and `45CE40/102` list erase.
- `91d281d`: `46D9E0/11` slot lookup, `46D9F0/11` activity query,
  `46DA00/49` pointer/activity swap. Factory now stores through the
  four-slot type. All 11 affected/new owners replay exact, including
  the 1,148-byte full factory payload and its unwind comparison.

Open work: `45B0D0/1329` individual balloon draw has a compiled natural
C++ hypothesis at `.analysis/gpt-web-scenario-next/ScenarioBalloonRender.cpp`
(1,257 bytes, nonexact); height/slot and clamp-expression controls emit
1,245 or 1,280 bytes and are also nonexact. Its proposed member fields
and float scheduling are not yet a recovered implementation. The native
`460900` scene update (inventory 6,584 callable bytes) has been investigated
against the TH105 source and the local `scenario.c` decompilation; no complete
new C++ candidate or byte-exact credit for this owner yet. The earlier
three-slot and scenario layout views elsewhere remain to be reviewed;
do not assume a runnable whole-product link. Bounded replay logs and private
experiments remain in `.analysis/gpt-web-scenario-next/`. No full cold replay
or central Factory acceptance was requested.

## First workstream: select/design resources

Evidence index: `.analysis/select-constructor-next/CURRENT.md`. Start with the
production graph `build/ui/DesignLoader.{dll,map,link.json}` or the corresponding
cold unit. The root priority is `CSelect` construction (`424280`, 5,529 callable
bytes through `425818`), then its real dependencies rather than arbitrary leaves.

| Open owner | Current evidence / next constraint |
| --- | --- |
| `CDesignBase::load` `40B310` | `src/ui/DesignBaseLoad.cpp`. Native body 2,666 B, two alignment bytes and seven jump-table entries; full range `[40B310,40BD98)`. The checked-in loader is context only. Its private rectangle-vector constructor `40C920/163` **is exact** with catch, trap, handler and xdata in `design-loader-v1`; do not count its folded allocation/fill/tidy providers again. |
| Texture file wrapper `405030/99`, allocator `4026A0/364` | `src/assets/TextureManagerFileLoad.cpp`. Wrapper still differs in ESI/EDI and entry scheduling. Check native callers `401B0E`, `405043`, `4050B2`, and inlined caller `40B4A0` before changing the allocator ABI. Texture-handle vector assignment `40C5F0/105` is exact; fill insertion `40CB60/628`, tree insert `40C470/224` and placement `40C6E0/562` are open. |
| Texture lookup `405400/196`, stable slots `4046C0/95` | Lookup is uncredited even though release `405110/115`, binder `405190/107`, size query `405200/148`, and the COFF lock guard destructor `401870/13` are exact. The guard is now shared by typed lookup and acquire; its presence does not make their CIL bodies or unwind exact. `4046C0` has seven native direct callers (see the private index), not just `4027E4` and `405481`. |
| Gauge and tile drawing | Gauge init `41B390/360`, gauge render `41B500/1010`, and tile render `409DF0/756` are exact. The three strict-FP angle/magnitude providers, number dispatcher, fractional draw, orientation startup, sprite draws and several sprite/gauge/number lifetime providers are also exact. |
| Bitmap loading | DDS `409150/696`, PNG `41AA20/703` and CV2 `41ADB0/448` are exact. BMP `41A100` (full payload 2,277 B), fallback `408CF0/1106`, upload `41AF70` (full payload 1,041 B) and BMP palette `419B70/1047` remain open. The BMP palette's five differing bytes are a real instruction-order difference, not padding; the BMP and upload have native table payloads. Use `.analysis/bitmap-reader-next/` and `.analysis/large-resource-roots-next/`. |

Other verified design/select dependencies include `40BE50` cleanup, `40CEC0`
lookup and the native design lifetime/virtual slots; the character-key and
scalar-vector growth contracts are separate. Do not add aliases for the typed
texture storage at `89FF08` or renderer/device state just to close a graph.

## Alternate workstream: script parser and containers

- `src/battle/ScriptFileLoading.cpp`: script load `405810/282`, CV0 text read
  `408A20/140`, pending cleanup `405770/147`, and map lower bound `405FF0/138`
  are exact in the 17-owner `file-loading-v1` graph. Cursor `405AC0/104` and
  checked deque dereference `405C20/73` are exact in `script-command-v1`.
- Line parser `405930/399` is **not** exact: 399 emitted bytes, with register/
  stack scheduling differences. `405B30` map find also differs. The exact
  lower bound depends on the ordinary SDK string-comparison input; the tested
  `extern template` spelling regresses it. `405BB0` deque append is a useful
  dependency: the real parser and `4026A0` are its two native callers. `_Growmap`
  `405DC0` and shared allocator `406080` are still open.
- Latest lifetime probe: `.analysis/select-constructor-next/script-lifetime-probe.log`
  and `build/probes/select/ScriptFileTracked.{dll,map}`. With the real tree
  iterator provider, `CScript` dtor `405660/95` and `_Inc` `406420/97` are
  promising body candidates; named bindings, whole destructor cleanup and
  cold replay still need review. `clear_commands` `4056C0/170` differs in four
  stack-store operand bytes. None of these three owners is registered.
  Unverified comparator wiring for the dtor, `_Inc` and the tree tidy/erase owners
  (plus a `ScriptCommandTree.cpp` explicit instantiation) is parked, not committed,
  in `.analysis/select-constructor-next/script-lifecycle-wip-20261203/` (see its
  README for how to restore it). It uses the `extern template` spelling noted above.

## Large authored candidates, all still open

Private state is ignored and must be transferred separately. Numeric residuals
below are historical diagnostics of the named candidate, not acceptance.

| Native owner | Resume point |
| --- | --- |
| Tenshi update `6C3950` | `src/characters/TenshiObjectUpdate.{cpp,hpp}` is the complete nonexact candidate. 12 differences in action 817 only, all 1,894 relocations and 1,086 literal sites checked across the 58,412-byte owner. |
| Patchouli update `558DF0` | `.analysis/patchouli-object-next/`; preserve `work/positive_fades.cpp`, its geometry header and the frozen reviewed baseline. Pass the geometry header explicitly to the private comparator; older generators omit later work. |
| Sakuya update `501BE0` | `.analysis/sakuya-object-next/`; retain `work/blend_correct.cpp` and its header. Packet-hoisting and float-facing controls were rejected. |
| Marisa update `4D5200` | `src/characters/MarisaObjectUpdate.{cpp,hpp}`; two differing bytes in the complete 60,756-byte owner after all 1,620 relocations. See the tail audit below. Not registered. |
| Score load `433330` | `.analysis/score-load-next/CURRENT.md`; full 1,672 bytes, six remaining SIB encodings. Keep the canonical reader/header pair; the inventory's early `delete[]` call is not the owner boundary. |
| Collision prep `465E10` | `src/battle/CollisionPreparation.cpp` now matches all 2,138 bytes and 40 relocations. Collision debug renderer `46A780/3049` is independently exact. |
| Per-character `F+28` ActionState switches (`dispatch_action_state_vslot28`, 21 owners, about 36% of `.text`) | Yukari `5CA930` is now exact; see the complete owner audit below. Other TH105 ports in `.analysis/actionstate-port/HANDOFF.md` (Komachi `6448B0`, Udonge `61D570`, Remilia `5879A0`, Suika `5EE620`, Yuyuko `5A5800`, Iku `687970`) remain nonexact. Their old semantic scores are not byte evidence. |

### Marisa object update: one unresolved tail jump

The checked-in candidate passes the complete extent check (59,624 callable /
60,756 owned bytes). Fresh VC8 compilation and the normal COFF comparator
compare 60,754 identical bytes, including all 1,132 trailing table bytes.
The 1,620 relocations include 250 same-section and 1,370 external sites;
890 literal uses were verified. The candidate is **not exact**.

- Case 861 phase 0: binding the old rotation as a `double` before adding the
  angular rate restores the native x87 operand order.
- Cases 862 and 910: `grow_scale` reuses one rounded `float` for the new
  scale and the next growth rate. The whole-receiver inline form matches both
  uses; the reference-parameter form perturbs the 910 operand order. The
  successful alpha paths in 869 phase 10 and 970 also finish directly.
- At `0x004E355E`, the case 970 final JMP goes to `0x004E0D8A` (the fade in
  869 phases 1/3/5) instead of `0x004E1297` (the identical fade in 869 phase
  10). The two displacement bytes at owner offsets `+0xE35F` and `+0xE360`
  differ. The explicit goto to phase 10 hoisted the fade into 970 and changed
  other blocks.
- Read-only `c2` watchpoints (`trace-baseline.jsonl`, `trace-positive.jsonl`)
  show the case 970 condition removed at `0x10BF0BDA` by a four-tuple
  `TryTailMerge`. The current candidate chooses the 869 phases 1/3/5 terminal;
  the shifted case-800-burst-retire probe chooses phase 10. An earlier five-tuple
  merge of 970's `FINISH()` into case 802 is present in the current trace but not
  the burst-retire trace. At the observed four-tuple merge the baseline's
  predecessor list contains only the phases 1/3/5 terminal. In the bounds-retire
  variant it contains phase 10 first and phases 1/3/5 second. Phase 10 must stay
  on the right continuation through the merge, not just appear in the right
  position in the final disassembly. Merely using `break` in 970 or inverting
  the case 802 finish guard does not change the final jump.
- `trace-late-terminal.jsonl` confirms that phase 10 also loses its five-tuple
  `FINISH()` to case 802. During the next shared-store attempt its terminal is
  still on the broader predecessor list. The 970 alpha store then merges into
  case 851 phase 3, without the same removal at phase 10. The later four-tuple
  merge operates on a narrower list without phase 10. Rewriting the 851 guard
  with a sampled byte, explicit `break`, or early advance does not improve the
  strict result.
- `host-bounds-break-break` shares the retire path at case 800's bounds check.
  It emits the native JMP from 970 to 869 phase 10 at the correct offset, but
  the phase-10 low-alpha branch then goes to `0x004D66D6` instead of
  `0x004D55A0`. It also changes x87 operand ordering (60 different bytes
  overall). A `double` carrier for the growth rate in `grow_scale` restores
  13 of those bytes without changing either transfer. Isolating the reach
  additions in 826/920 with a `double` operand also restores 13, but combining
  the changes brings back all 60 differences. The x87 changes are not
  independent local fixes. Making phase 10 retire locally while keeping the
  bounds exit in 970 changes the owner extent instead of fixing both edges.
  See `bounds-arithmetic.log` and `bounds-reach.log` in the Marisa probe
  directory. The tracked two-byte-residual candidate remains the baseline.
- Reproduction: `.analysis/marisa-bindings-20261202/tracked-probe-unit.toml`
  and `tracked-strict.json`. The immutable probes and related diagnostics are
  under `.analysis/marisa-bindings-20261202/orbit-and-exits/`. Keep the whole
  owner and compare the real jump destination; a normalized instruction diff
  alone misses this residual.

Additional parked investigations: `.analysis/{score-progress-next,attackobject-destructor-next,collision-gates-refine-next,aya-work,utsuho-work,suwako-entry-next,string-row-range-next}/`.
`CharacterObject` normal destruction `4ADAA0/145` is already accepted; the
unresolved destructor is `AttackObject` at `46B600`. See the historical handoff
in Git for older per-owner evidence and [RE_REFERENCE.md](RE_REFERENCE.md) for
roster and layout hypotheses.

## Verify and transfer

Pin: Japanese 1.10a, 4,816,896 bytes,
SHA-256 `f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`.

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/validate-tracking.py
python3 scripts/progress.py --check
python3 scripts/ci.py

# Example bounded replay after changing this owner or its actual dependencies:
python3 scripts/replay-exact-units.py --unit design-rectangle-vector-construct
```

Current comparison receipts live in `.analysis/exact/` and beside linked build
artifacts; they record hashes of the inputs at replay time. A later ledger or
script change may stale an earlier receipt without changing its output. Never
edit a hash to make a receipt pass. Rebuild and compare the selected graph when
needed. For a fresh workspace transfer the private sources, evidence, and local
target/tools separately; do not add them to Git. See
[RE_ARTIFACTS.md](RE_ARTIFACTS.md) for what was removed and how to resume.

## Scenario execution follow-up (gpt-web, 2026-12-12)

Five implementation commits from 4cb0a67 through b33491b add 15 exact
owners / 4,294 callable and payload bytes. The new local ledger is 1,534
owners, 1,107,602 callable bytes, 1,148,067 payload bytes.

- dae9ffb: balloon animation 45B740/371, result update 45C0A0/403.
- 5f722f8: native label selection 45CD20/276, trim 45D720/242,
  text rebuild 45E5D0/659; complete associated unwind where present.
  The real default render entry constructor initializes alpha=0,
  delta=5 and resource handle=0.
- d446560: balloon create 45BB50/550 and entry destructor 45AF20/90,
  with complete associated handlers and xdata. Actual entry ctor
  initializes texture handle only. The same-character branch interpolates
  width over six ticks; new character opens over ten ticks.
- f0b8e31: four-slot initialization 46EAD0/88 and real pending-list
  push_back 46E7B0/50. Native pending list starts at context+0;
  wake handle at +20. Scene installation reads/writes a complete
  MatchSetup::Side at +858 including its pointer at +874, correcting
  the earlier observed scenario extent from 0x874 to 0x878. Older
  three-slot/layout views elsewhere are still not unified.
- b33491b: native text pair creation 45D820/114, copy 45D6A0/115,
  text-entry copy 45D4D0/337, tree decrement 45C7D0/159,
  map insert 45E900/317 and internal insert 45E3C0/523.
  Actual VC8 SDK instantiations and complete associated unwind.
  No duplicate credit for previously registered rotations or destructors.

Private candidate directory: .analysis/gpt-web-scenario-execute/.
ScenarioNativeUpdate.cpp is a complete natural C++ first-pass port of
the scene command dispatcher, built against public native scene and
four-slot headers using /O2 /GS /GR /EHsc /MT. Native 460900 has
6,584 callable bytes and 108-byte switch table (6,692 total); candidate
emits 6,756 bytes. Structural comparison fails. It remains context only,
not an exact unit or evidence of runtime-equivalent behavior. Check
register allocation, string overloads, real call boundaries, state
transitions and native EH before promotion. ScenarioInstall.cpp and
ScenarioInstall-constpair.cpp are private 711/707-byte hypotheses against
45EF50/697. Their newly verified map dependencies are now public.
Individual balloon render 45B0D0/1329 is still open; natural full
candidates remain in Balloon-*.cpp, including the latest 1,278/1,284
byte variants. Floating-point sequencing and stack homes need further
work; do not count an extent ratio as an exact percentage. None of
these three unresolved owners has credit.

Bounded local replay only: see update-replay.log, text-replay.log,
create-replay.log and slot-init-replay.log for selected affected units.
No full-repository replay, whole-product link or central Factory
acceptance claimed.

### Scene command dispatcher: repaired call boundaries and unwind

Continue `460900` from `src/battle/ScenarioNativeUpdate.cpp`. The full compare
matches **6,687 of 6,692 bytes** (6,579 of 6,584 callable bytes). All 307 body
relocation fields agree at their native sites, including the dispatcher and
all 27 jump entries. The handler/cleanup `[850EC0,850F4E)` (entry `850F20`) and
FuncInfo/unwind at `87BFE0/108` match with all 23 associated relocations and
all 13 defined literals. The owner is **not exact**. `ScenarioNativeUpdate.probe.toml`,
`ScenarioNativeUpdate.full-probe.json`, and `ScenarioNativeUpdate.site-audit.json`
are in `.analysis/scenario-command-owner-next/`.

- Commands 3/4 call the existing three-byte color setter at `45C570`; they do
  not inline font configuration. Stand command 3 also sets `balloon_slot_83c`
  from signed `flag_0d4` after assigning the name. Reproducing the checked
  iterator access preserves case 3's native extent.
- Command 20 calls the C-string `append` overload at `408560` for both `</color>`
  and `>`, the C-string `assign` overload at `40D4A0` for empty and `<color `,
  and `412CA0` to test `End`. Both new string owners are exact, 39 bytes and
  one relocation each; the length-taking providers were cold-replayed with
  them. `cstring-cold.log` records the four-unit scope.
- Instantiating the actual checked map dereference and list iterator arrow
  inline together restores command 4's repeated checks, the render-entry
  paths, and the native EBX scene receiver. Doing only one leaves unrelated
  register or EH changes. The backdrop delta clamp at 1 takes the inclusive
  arm. The wait erase checks both endpoints, while the continuation erase
  uses two SDK `end()` iterators. For the wait erase, use the const string
  view only for the upper bound and retain the original lower check. This
  restores the LEA at `+A5B` without exchanging the continuation operands
  at `+B10/+B12`.
- Both pop callers keep `deque::begin()` and `pop_front()` and validate the
  snapshot offset against the live head lvalue in `ScenarioDequeCursor`.
  This restores the first pop at `+2C6/+2C9` and preserves the already exact
  result pop at `+605/+608`. The only remaining unequal bytes are the result
  **peek** upper bound at `+584/+587`, neither a relocation field. The tracked
  owner compares 6,690/6,692 B including all 307 relocations, all 27 switch
  entries, and complete 142 B code / 108 B data EH with 23 associated
  relocations and 13 literals. See `queue-word-and-wait.log`,
  `reuse-checked-head.log` and `tracked-live-head.strict.json` under
  `.analysis/scenario-command-owner-next/`. The event destructor passed cold
  replay from the changed TU. The dispatcher itself has no exact credit.
- The event-handle destructor `4281F0/10` emitted by the scene's unwind graph
  is independently exact, including the `CloseHandle` IAT relocation. The story
  pipeline that uses the same folded owner also replayed; it is counted once.
- The dispatcher's character installation dependency `45EF50/697` is now exact
  with 20 body relocations, 95 bytes of handler/cleanup, 76 bytes of unwind,
  15 associated relocations, and four defined literals. Keep the entry
  constructor in the same TU so VC8 can infer its nonthrowing behavior without
  changing the declaration. Let map insertion implicitly convert the mutable
  temporary pair to `value_type`: an explicit conversion swaps the two homes
  and elides the address reload for `insert`. The compiler-generated converting
  constructor and mutable-pair destructor were also checked in full against
  the folded owners at `45D6A0` and `45CCB0`, with no duplicate ledger credit.
  See `.analysis/scenario-install-next/{cold.log,pair-aliases.json}`. This
  dependency is exact independently of the dispatcher.

### Strict-FP magnitude and orientation providers

`409520/46`, `409580/100`, and `4095F0/94` now match independently in
`src/engine/FloatAngleLookup.cpp`. These are shared by the Tile render graph
and the large object dispatchers (including Marisa). The native bodies call
CRT `fabs` at `821ABD` through the SDK float overloads. `fabsf` is needed for
scalar magnitude: the float `abs` overload adds another round trip. The two
angle functions use `abs`, strict float rounds, a live aligned integer index,
and a local divisor, retaining `__ftol2_sse`, `idiv` and `89C020` table access.
The scalar uses a live aligned input. Native 64-byte frame alignment is checked
in all three; the source does not reserve an unused buffer. The associated
integer lookups are unchanged. All 12 relocated operands and three distinct
literal values verify; only the three added owners and their float tangent
caller were cold-replayed in that checkpoint (`.analysis/angle-alignment-next/cold.log`).

The follow-up removes the duplicate lookup bodies from the startup TU and
links the two verified COFF lookups into the genuine `CNumber` render graph.
They prevent the caller from inheriting the angle helpers' 64-byte alignment.
`CTile::render` at `409DF0/756` is now exact with the 12-byte frame, native
inline stage-zero texture binding, and all 12 relocated fields. Ordinary COFF
has the same extent but 54 unequal stack-related bytes; it is not accepted.

The exact exported binder `405190/107` needs the actual stage-zero and
stage-one battle-effect calls after removing the non-native outlined Tile
call. Without this caller it shrinks to a nonexact 102 bytes. The graph uses
the real `BattleObjectRenderTail.cpp` and its typed texture size and primitive
submission providers, not an artificial binder driver. The battle tail's
separate ordinary 670-byte unit and primitive submission's 60-byte unit
remain exact. The eight number graph units, two affected design-loader
units, nine affected COFF units, and both linked mutation suites passed.
Evidence: `.analysis/tile-render-next/{affected-coff.log,linked-cold.log}`.

### Native balloon draw (`45B0D0`)

Continue from `src/battle/ScenarioBalloonRender.cpp`. The candidate emits 1,333
bytes against the complete 1,329-byte body `[45B0D0,45B601)` with
`/O2 /GS- /GR /EHsc /MT`; it is **not exact**. All 26 relocated operands
resolve to the corresponding native symbols or literal contents, but some
sites have shifted. The 355/366 aligned instruction mnemonic/length pairs
are a diagnostic, not a byte count. The only selected exact replay was the
caller `scenario-layer-render` (76/76 B, four relocations).

- Separating the inline pivot/scale writes from the virtual draw preserves
  each piece's native height reload, argument packet and virtual call order.
  Keep the initial pivot height as a named float, the X pivot as a double,
  and the signed half-width correction converted to float; the last change
  restores the native `fisub` rather than `fild; fsubp`.
- Remaining differences include the EBX entry/EDI center-sprite allocation,
  x87 pops at the left/right clamp join, direct versus spilled height
  conversion in both anchor modes, and the Y/scale stack homes. Naming the
  two limit branches and putting the Y sum in each anchor arm retain the
  native height on the x87 stack at the common successor. See
  `.analysis/balloon-render-next/{tracked-site-audit.json,affected-replay.log}`
  and the private `native-arithmetic.py` and `vertical-storage.py` controls.

## Timeline runtime follow-up (gpt-web, 2026-12-12)

Base 3809835, four implementation/verification commits through 91c30ec:
15 new exact owners, 4,258 callable bytes and 4,304 payload bytes.
The local ledger is now 1,549 exact owners, 1,111,860 callable bytes and
1,152,371 payload bytes.

- c10374f: genuine VC8 timeline container providers (10 owners / 1,874 B):
  typed handle deque back 436550/95 and growth 4177D0/344,
  sprite deque back 456CE0/87, push 458120/94 and growth 457DD0/341,
  event tree insert 457F30/107, internal insertion 457690/509,
  node allocation 456610/87, render record list push 45A620/50
  and growth 4575F0/160. The two EH owners and literals were verified.
  The folded handle append 417510 already has credit, not counted again.
  No public RenderTimeline layout change was made in this checkpoint.
- a4502aa: complete 45A110/760 registry with all 19 commands and 57
  relocations. Native command IDs are bpm=0, pic=1, rect=2, bgm=3,
  play=4, x/y/u/v=5..8, r/g/b/alpha=9..12, sx/sy/angle=13..15,
  interval=16, notify=17, end=18.
- 950191d: complete scene timeline update 457890/794 callable/840
  payload, 49 relocations (12 internal, 37 external). Correct native
  BGM load/play timing, checked iterator calls, interpolation switch
  and frame quotient. Const iterator dereference in the interpolation
  calls and ordinary SDK iterator increment (not an extern-template
  increment) are needed. Expose actual end-time at +0C; unchanged
  easing and float interpolation passed local replay.
- 91c30ec: full 41EE40/695 event-tree erase (inventory 640 is too short),
  associated 35-byte EH handler and 44-byte xdata, 41EBC0/99 increment,
  4565E0/36 dereference. All three providers and the timeline update
  replayed exact.

Private candidates retained in .analysis/gpt-web-scenario-close/.
TimelineLoader-typed.cpp is complete first-pass natural source for the
2,098-byte 45A660 callable, 2,232-byte owned payload (corrected in the subsequent checkpoint); emits 2,208 B.
Unsigned baseline 2,244 B, by-value CSpriteEx handle 2,252 B,
find-order and event-write controls 2,240 B, scoped named temporaries
2,264 B. None is exact; stack homes, blank sprite argument passing and
temporary lifetime sequencing differ. The full loader is not credited.
The 45EDC0/201 system-effect prune candidate matches all but five
non-relocation bytes (SDK list erase register order); derived-pointer
and iterator temporary variants are neutral. The previous 45EF50
scenario install and 45B0D0 balloon-render candidates remain unaccepted,
as does the 460900/6692 complete scenario command owner. This checkpoint
did not solve their residuals or the large per-character action owners.
The byte interpolator 456180 and full nominal scene/texture type
unification remain open. BGM 43FE10/43FF10 was subsequently closed below. No full product link,
full cold replay or central Factory acceptance has been claimed.


## Timeline copy and audio checkpoint (gpt-web, 2026-12-12)

Base 667196a, four implementation/verification commits through 2f8200f:
22 complete owners / 6,497 callable and payload bytes. Local ledger
1,571 functions, 1,118,357 callable B and 1,158,868 payload B.

- f6cfe16: BGM load 43FE10/246 and playback 43FF10/292 (50 primary
  relocations). Native TH123 path hash lookup in the checked unsigned set
  at 8998C0 conditionally sets gain to 0.9f, not 0.5f. Original music
  transition 440040/208 and timeline update replay exact. The set name
  g_quiet_bgm_paths describes the observed use, not recovered original
  spelling; population/lifetime of that global remains to be reviewed.
- 69547ef: the actual RenderTimelineEntry has a deque<DesignTextureHandle>
  and six independent color bytes, not unsigned tokens and a six-byte
  array. Implicit record copy 45A410/263, handle deque copy 459F10/254,
  sprite deque copy 45A010/254 and node allocation 45A580/149 include
  full associated unwind or inline catch metadata. Corrected the old
  destructor's nominal handle and Tidy bindings without changing its
  verified bytes. All 19 selected dependent owners replayed exact.
- e762a33: the two full checked SDK range insertion owners 458380/1818
  and 458AA0/1819 plus wrappers 4592F0/88 and 459350/88. These are
  genuinely compiler-generated functions from the now-canonical record
  layout, not hand-authored business functions. Both complete code
  COMDATs include their two catches, 27-byte associated handler and
  140-byte xdata. 114 primary relocations for the two large owners.
- 2f8200f: twelve actual supporting deque providers (1,226 B) for
  push_front, checked indexing, pop_front/pop_back, Tidy and forward/
  backward copy. Both large insertion owners also replayed exact.
  Do not count the folded 417510 append or 413C70 Tidy twice.

Open work and corrected extent:
- 45A660 native callable ends after RET at 45AE92; payload owns the
  outer ten-entry table at 45AE94, its 19-byte case index at 45AEBC,
  compiler alignment, four-entry sampler and five-entry pivot tables
  at 45AED0/45AEE0 and 45AEF4/45AF04. The last table ends at 45AF18;
  eight subsequent bytes are CC before 45AF20. Thus full owned payload
  is **2232 B**, not 2228. Private TimelineLoader-public.cpp emits
  2196 B using the corrected public record type; nativehandle and
  blank-value variants emit 2240 and 2220 B. None is exact. Private
  by-value sprite handle declaration is experimental, not a change
  to the accepted public CSpriteEx ABI.
- 456180 byte interpolation cached-start variant emits exactly 211 B
  but has nine non-relocation differences; other condition placements
  regress or change extent. 45EDC0 reference-to-token variant still has
  the same five SDK erase register differences as prior.
- 45EF50 scenario install tested the TH105 proven nonthrowing
  entry-constructor declaration in private headers. Native EH initial
  state improves, but pair temporary destruction/slot register order
  and other scheduling still differ; 729/744/748 B candidates are not
  accepted, and public exception specification was not changed.
- 460900 and 45B0D0, other larger battle/character owners remain
  unresolved, no credit this turn.

Private evidence under .analysis/gpt-web-timeline-finish/, including
copy-replay.log and the candidate sources. Only selected/new affected
units replayed; no full cold replay, product link, or central Factory
acceptance claimed.

## Shared movement and round-reset checkpoint (gpt-web, 2026-12-12)

Base ba46556; implementation, verification and repair commits through
c910916 add 11 complete owners / 4,067 callable and payload bytes.
Local ledger: 1,582 functions, 1,122,424 callable B, 1,162,935 payload B.

- 2ccfd57: native scenario event row parser 462EA0/543 and checked list
  assignment 462E40/94. Verified real CsvReader at +38, selected column
  +8E4, source/destination lists +8EC/+8F8, destination short deque +8.
  Parser unwind handler 8510B8 and xdata 87C198 also compare exactly.
- 6135096: six complete shared movement gates, total 2,129 B: 489E90/528,
  48A0A0/383, 48A220/349, 48A380/234, 48A470/234, 48A560/401.
  Unsigned input compare >0 (first five) versus >=1 (flight), native
  100.0 double height threshold, unordered-aware predicate
  !(velocity_y <= 0.0f) && !(y > 100.0), and actual direction angles
  are essential for the compiler matches. All six replayed exact.
- 47ff466: complete common derived fighter reset 48B000/528, typed state
  stores and call to the still-unaccepted base reset 46B9A0.
- 30085ea: native landing transition 487CA0/493; actual surface gate +4C4,
  response fields +1A4/+1A8, scale resets +11C/+120 and actions 71/704/9.
  The explicit unsigned-char narrowing on both operands of the bitwise
  condition avoids the extraneous XOR. Replayed stage surface providers
  and existing 12,379-byte common action-state owner.
- e3c0bc2: repaired an accidental replacement of three pre-existing
  landing helper definitions. All three registered owners from that
  translation unit replayed exact after restoration; no new owner credit.
- c910916: genuine SDK list range insertion 462D20/280, including its
  inline rollback catch; 14 primary relocations, handler 851090/27,
  xdata 87C140/88. Parser and list assignment re-replayed exact.

Priority near-match: .analysis/gpt-web-combat-restore/FighterRoundReset-id-int.cpp
compiles with /O2 /GS- /GR /EHsc /MT to exactly 1,525 bytes for 46B9A0.
1431/1433 comparable bytes agree; offsets 0x55A and 0x55D alone differ.
The third checked-deque dereference has swapped loads of head/count:
native 46BEF8 mov edx,[edi+0xc]; add edx,[edi+0x10], versus the reverse.
This is NOT exact and the candidate has not been registered. Correctly
uses checked begin()+0 rather than front()/operator[], int record ID
locals, eight-iteration paired counter reset loops at +4DC/+4FC,
weather assignment before field_19c zero, actual card resource limit
from selection_ids_34.size() low byte, and mode 2 opening hand setup.
Existing variants reuse/ref/iteradd/constiter/rightadd/mutable-id/shared-tail/
local-id-compare/iter-index/card-view all retain the same two differences.
Reversing branches or using short IDs regresses. Do not repeat the same
variant grid without new type/context evidence. Private gates.c contains
pinned-target decompilation evidence for both reset functions and gates.
Background constructor and large character action candidates remain open;
this checkpoint prioritized shared battle business logic instead.
Only modified/new or directly affected exact units were replayed; no full
cold replay, whole-product link or central Factory acceptance claimed.

## Combo HUD and profile selection checkpoint (gpt-web, 2026-12-12)

Base ca3c657; implementation commits through 06bdb89 add 12 complete
owners, 3,304 callable B and 3,339 payload B. Local ledger: 1,594 exact
functions, 1,125,728 callable B, 1,166,274 payload B (24.78% of .text).

- 182c0f1: combo HUD record update 4792E0/572, render 478E30/156, native
  deque push_back 479270/101 and Growmap 479110/341. Real fighter hit
  count +4B4, flags +4AD, player +350. Update computes cosine before
  decrementing timer, double 300.0/-300.0 scaling.
- 3989dd5: combo value render 478C90/413, resource release 478C40/7,
  genuine float number adapters 478C70/10 and 478C80/6. Hit count signed
  clamp at 99, quantity +4B6, rate +4B0 times 100.0, limit +4B8;
  checked deque traversal advances display position by 12.0.
- 284d150: player profile name color/texture 434C80/516, real font
  owner and configuration, signed max(0,(int(length)-16)/2+1)
  adjustment, grouped white RGB stores before the supplied RGB stores,
  actual encoded font-name literal. EH 84E19B/57, xdata 879B0C/44.
- 291fab1: primary menu eight-way dispatch 44CBC0/669 callable,
  704 payload, including complete native jump table and 82-byte EH
  section (entry 84FC97, xdata 87B040/76). Corrected actual
  CProfileCharacterSelect layout from old 0x288 to 0xF14, with 21
  DesignTextureHandle objects at +13C and 21 CSprite objects at +190,
  design +DB4, items +DE8, cursors +E3C/+E50, guide +E64,
  count +F0C and last row +F10. Destructor 44D690/238 (EH section
  115 B, entry 84FDB8, xdata 87B104/84). Five previous keyconfig and
  preview owners also replay exact. EH base records initially wrong
  for these two new units were corrected before commit, then all
  seven units passed strict replay.
- 06bdb89: complete character selection render 44D2C0/275, all 21
  roster icon positions, special return-row cursor, design/player/guide
  rendering. Native cursor helper 443A50 has three cdecl float arguments
  (not the old Menu member declaration). Helper itself remains uncredited.

Private experiments are in .analysis/gpt-web-battle-next/. Outstanding:
- Base fighter round reset 46B9A0 still 1525 B / 1431 of 1433 comparable
  bytes; new front-int, spell-ref, spell-short, compare-unsigned
  controls preserve the two exchanged checked-deque memory operands.
  mode-first regresses to 1519 B. No new credit. Previous best unchanged.
- BG34 constructor 474F70/2020: real initial scroll value is 1200.0f
  (85AE90), not zero. Corrected private candidate remains 1998 B;
  not accepted. Do not confuse length with a matching body.
- Combo resource load 478EF0/413: typed candidates 427/437 B, delete
  form 403 B. Native retains object in EDI rather than extra EBP/interior
  pointer; loader unresolved.
- Character selection constructor 44D780/820: complete natural private
  candidate ProfileCharacterSelectConstructor.cpp 801 B. branches,
  count, index, iconfirst variants 808/808/809/808 B; none exact.
  Native first 0x167 bytes structurally match baseline; remaining
  count/cursor setup and texture-loading loop scheduling differ.
  Real roster from secondary_indices_6c, ids 100..120, design
  data/profile/deck1/deck1.dat, each icon path
  data/profile/deck1/%02da_%s.bmp. Do not register before complete
  body and associated exception metadata match.
- Character selection update 44D4A0/488 and native deck editor
  construction 450880/2214 remain open. Native update allocates
  0x840 bytes; old CProfileDeckEdit layout 0x6B0 is stale, and no
  fake allocation-size view should be used to claim this owner.

Only selected changed/new and directly affected owners replayed.
No full cold replay, whole-program link, or central Factory acceptance.

## Native four-deck editor checkpoint (gpt-web, 2026-12-12)

Base 830346f; five implementation/verification commits through 0dee232
add 40 locally exact functions, 8,644 callable B and 8,667 payload B.
Local ledger: 1,634 functions, 1,134,372 callable B, 1,174,941 payload B
(24.97% of target .text).

- beeaca4: native deck editor destructor 450720/345, scalar deleting
  destructor 451130/30, count-map destructor 440D70/52 and player deck
  access 4356A0/65. Corrected editor size from stale TH105-style
  0x6B0 to actual 0x840. Mood texture +398 and tile +39C; spell resource
  group +440; local/common trees +460/+464; active count-map pointer
  +468; four real 12-byte maps +46C; deque +49C; color/total +4B0/+4B1;
  cursors +4B4/+4C8/+4DC; flags +4F0 and five A8-byte guides +4F8.
  Destructor EH section 209 B, entry 84FF96, xdata 87B204/132.
  PlayerSlotDeckAccess is the signed-short native access view; the
  existing unsigned-short serialization view was not globally changed.
- 25ba499: count 44E230/114, import 44F630/360, find 44E050/109,
  insert 44F3E0/189, increment 42EF50/99, decrement 44DB50/137.
  Ordinary insert(value) and real SDK definitions preserve compiler
  context. Do not replace them with hint-insert or extern-template
  declarations: those trials changed the generated code.
- c864f24: actual count-map constructor 44F8C0/43, head 44E010/55,
  insert-node 42FF90/509 (EH section 35 B, entry 8532B8,
  xdata 87E9AC/44), allocate 44DF80/57, rotations 44DC60/78
  and 42F1C0/82.
- 520a360: show record 44DDC0/439, available count 44E0C0/358
  (native limit 999), refresh selected record 44E330/143, complete
  five-way sorted filter 44F930/1797 callable and 1820 payload.
  Filter removes zero counts, populates checked spell iterators for
  common/local/type1/type2/owned-only categories, handles empty-owned
  fallback, sorts using actual record value_50, then binds cursor and
  refreshes preview. Crucial source evidence: read sorting key into
  const int before make_pair and expose the genuine cursor binding
  definition in the same TU. The function is in MenuCursorBindings.cpp;
  both original cursor binding methods remain there and pass replay.
  Public editor uses real map<int,SpellRecordView> pointers and
  deque<ProfileDeckSpellMap::iterator>; updated previously verified
  destructor's nominal relocation names, not their target addresses.
  Full switch 69 relocations (7 internal,62 external), EH section
  35 B, entry 84FEB8, xdata 87B1D8/44. All 23 changed/affected/new
  units replayed (filter-replay.log).
- 0dee232: twenty actual SDK providers emitted by the filter, 3583 B.
  Includes full 695-byte node erases 430190 and 44F120, 509-byte
  sorted insert 44EF20, 343-byte deque growmap 477FB0, range erase
  44F560/201, ordinary insert 44F4A0/185, deque push_back 44F7A0/121.
  Both erases use EH entry 84CB48 and xdata 8787EC/44; sorted insert
  uses entry 8532B8 and xdata 87E9AC/44. Full function sizes override
  undersized Ghidra inventory candidates where necessary; verified
  trailing CC boundaries. No duplicate credits for existing folded
  providers. All 20 passed filter-provider-replay.log.

Pending experiments in .analysis/gpt-web-deck-native/:
- Full deck editor constructor 450880/2214: natural compiled candidate
  ProfileDeckConstructor.cpp 2182 B; variants design-pointer/ref 2162,
  dimensions/find-if 2225, native-find 2161, native-find-if 2195,
  native-find-pointer 2145. None exact. Layout, four deck import,
  mood texture, digit rendering and five guide/cursor setup recovered
  in candidate; stack locals, design lookup and scheduling unresolved.
  Private constructor uses the earlier spell-tree pointer declarations:
  adapt local_tree_460 to &resources_440.tree_14 and common_tree_464 to
  actual typed map view before testing against current public header.
  Try genuine cursor binding definition visibility, as proven for filter.
- Character select update 44D4A0/488: now complete natural compiled
  candidate ProfileCharacterSelectUpdate.cpp, correct actual allocation
  of 0x840 and last-row navigation. 408/416 non-relocation bytes match;
  all 18 relocation sites align. Differences at 0x1A6..0x1AE in
  register choice/order for the final selected character assignment.
  Local/reference spellings unchanged; split-score candidate 486 B.
  No exact registration. Character select constructor 44D780/820
  remains unresolved from prior checkpoint.
- Fighter base reset 46B9A0/1525 not revisited in this checkpoint;
  earlier two-byte mismatch remains. Prioritized the newly recovered
  deck system instead.

Only selected new/affected functions were cold-replayed. No full replay,
whole-product link, or central Factory acceptance claimed.

## Four-deck update and render checkpoint (gpt-web, 2026-12-12)

Base 4d83cd3; four implementation commits through 49f7a09 add six
complete owners / 5,335 callable and payload bytes. Local ledger:
1,640 exact functions, 1,139,707 callable B, 1,180,276 payload B,
25.09% of target .text.

- 35a63b1: native per-deck export 44F820/155 (actual second argument
  is count-map pointer) and active deck select 450050/48. Export
  clears destination and emits each key at most four times, preserving
  ordered checked traversal. All 45 header-dependent units replayed
  exact; log .analysis/gpt-web-deck-close/export-replay.log.
- 6154e86: full native CProfileDeckEdit::update 450080/1691, 69
  external relocations. Complete five-guide behavior, confirmation
  dialogs, validation and export of all four 20-card decks, profile
  serialization, card count editing, F1 clear, input repeat and
  movement between deck-selector and card-list focus. Essential
  source form: named ordinary int repeat_interval=6 (preserves native
  idiv) and separately declared checked count iterator assigned from
  find, not direct initialization. Both iterassign and keylocal
  variants exact; public version uses named short key. Dialog view
  declarations preserve observed member-call ECX ABI; the existing
  dialog implementations use no receiver payload. No new claim for
  folded iterator providers.
- d2f0974: complete CProfileDeckEdit::render 44E3C0/2910, 122
  external relocations, EH entry 84FE8B, section 44 B and xdata
  87B1AC/44. Actual selected-deck mood tile at (246,106);
  special selector cursor (32,114); otherwise card-list cursor.
  Active count-map card grid and alpha fade, name textures of width
  300, name-scale min(1.0,189.0/(float(length)*7.0)) in list,
  231.0 limit for selected title, actual unsigned length conversion,
  mode 2 draw/mode 1 restore, three-digit available count, owned count
  and reset sprite scale for unknown card. Critical: distinct
  if/else cursor calls merged naturally, explicit float conversion of
  row in 16.0 multiplication, and explicit float conversion of both
  name lengths before double arithmetic. The latter resolved the final
  eight instruction bytes (four x87 opcode bytes and two exchanged
  deque operand pairs). Full native sprite cleanup and defined literals
  replayed. Render/update/filter all exact.
- 49f7a09: full character select update 44D4A0/488 and genuine checked
  roster vector index 420380/43. The previous eight-byte mismatch
  resolves by writing secondary_indices_6c[3 * row_e50.selection +
  column_e3c.selection] directly rather than caching index in a local.
  Complete actual 0x840 CProfileDeckEdit construction call and
  allocation unwind (entry 851F1B, section 38 B, xdata 87D0A0/44).
  Replayed character select update/render/destructor and vector index.

Outstanding natural C++ candidates are in .analysis/gpt-web-deck-close/.
- Deck editor constructor 450880/2214 remains unaccepted. Updated
  current-header and true cursor binding visibility variants
  DeckCtor-bind.cpp and DeckCtor-bind-native.cpp emit 2182 and 2161 B.
  Earlier native-find-if candidate emits 2195 B. Native design receiver
  stays in EBP from construction across the resource loading and lookup
  sequence, whereas candidates allocate the mood tile pointer or
  wsprintf call target there. Remaining design lookup and stack-home
  differences need real source/type context; do not count extent alone.
- Character select constructor 44D780/820: new CharCtor-bind-row.cpp
  and bind-count/arrays/signed variants emit 820 B, but 338/712
  comparable bytes agree; early zero-register allocation changes.
  Older 801 B candidate has longer matching prefix. Neither is exact.
- The 46B9A0/1525 base fighter reset two-byte residual was not revisited;
  this checkpoint focused on closing two large deck business owners
  and character navigation. Other old large character/scenario
  candidates remain open.
No complete product link, whole-repository replay, or central Factory
acceptance claimed. All new and selected affected exact owners passed
local replay.

## Connect dispatch and original Boost header checkpoint (gpt-web, 2026-12-12)

Base 81fc85c; six commits through 6c4ab51 add 24 complete local exact
owners, 5,242 callable B and 5,332 payload B. Local ledger: 1,664 exact
functions, 1,144,949 callable B, 1,185,608 payload B, 25.21% of .text.

- 709c02e: shared cursor renderer 443A50/237, signed-byte number
  adapters 44DDA0/7 and 44DDB0/15. Native cursor width / 512.0,
  double left = x - 7.0, first arrow at (left,y+8), second at
  (left-14,y-1), opposite rotations from the phase at 89A450.
  Both deck and character-selection renderers replayed exact.
- f88825f: full profile list renderer 443B40/202. Correct call to
  the new animated cursor with width 256 rather than a stale direct
  sprite draw. Existing infrastructure and affected deck render
  (five selected owners total) replayed exact.
- 1e40036: complete connect main state 448E00/827 callable, 856
  payload, 47 relocs (8 internal/39 external), seven unwind actions,
  EH entry 84F69D, 123-byte handler section, xdata 87AC18/92.
  The real Boost regex/match_results/search definitions compile
  exactly with /O2 /GS /GR /EHsc /MT /DNDEBUG. The same original
  Boost 1.40 source closure verified for TH105 is compatible here;
  this is not proof of the exclusive historical release.
  Source lock SHA256
  847c4101e4d3e4b91a1130f2ffc8d49e1c904457bd5910e5045f05d4d29b881a.
  Explicit boost_regex_headers=true COFF recipes verify the unchanged
  184-file package, override only their include path, and record all
  source hashes in replay provenance. Local offline import:
  python3 scripts/boost_regex_headers.py --source-cache /references/th105/.tools/upstream/boost-1.40.0-vc8
  The actual upstream files and original license live in ignored
  .tools/upstream/boost-1.40.0-vc8; a fresh checkout needs the verified
  package before replaying these units. No network retrieval in builds.
  Five package closure/mutation tests in test-boost-regex-headers.py.
- 572be7b: 17 complete real Boost/STL providers totaling 2374 B.
  regex constructor/destructor 446CE0/120 and 8388B0/53; checked
  string and iterator regex_search 448D60/160 and 448670/235;
  match_results ctor/dtor/str 447D50/46,447510/141,4471D0/210;
  sub_match::str 447080/326, vector index 8366D0/60;
  perl_matcher ctor/dtor 448100/243,448070/129; recursion_info
  ctor/dtor 447FD0/44,4475F0/8; string cstr ctor 401DC0/59,
  operator+ 4088B0/186, Grow 402360/188, append 446FD0/166.
  All complete providers and present associated EH sections passed
  strict replay. The underlying regex engine find and construct_init
  and do_assign providers remain unaccepted.
- 54659e9: fix strict literal base verification for nonzero COFF
  addends. Whole literal compared at its declared base; interior
  addend must be within extent, and full resolved relocation and code
  bytes still compare. Native CRLF literal at 871010 has legitimate
  second DIR32 relocation to 871012. Former implementation incorrectly
  compared all three literal bytes starting at 871012. No masks or
  changes to owner boundaries. Five new tests (including changed
  prefix/interior/COFF literal and out-of-bounds rejections), ten
  existing EH tests, three representative earlier EH owner replays
  and the new connect units passed.
- 6c4ab51: full connect middle state 448A60/699 callable,760
  payload,61 relocs (17 internal,44 external); native status +3BC,
  session reason +3B4 (old TH105 +3B4/+3AC were stale).
  Actual address.txt loader 447700/881,42 relocs, EH entry 84F350,
  handler 72 B, xdata 87A9D8/68. Uses real inline CFileReader
  operations, checked deque and known cursor binder. Preserves the
  target's early return on no first token, which leaves the raw
  allocated buffer unreleased. This is a witnessed native behavior,
  not a recommended resource-management pattern. Literal at 859374
  verified in full rather than the initially inspected suffix at
  85937C. Shared CMenuConnectDispatch.hpp keeps main/middle/address
  and outer dispatch declarations consistent; other legacy method
  receiver aliases and full constructor/render class unification
  remain open. All 23 shared-header selected owners passed after the
  address-loader literal verification correction.

Pending natural C++ experiments in .analysis/gpt-web-deck-ctor/:
- Deck editor 450880/2214 constructor: separate actual mood dimension
  variables and pointer-walking object lookup loops preserve 2182 B
  extent but remain nonexact; assigned iterator variant 2195 B.
  Null mood output trial is a rejected control, NOT recovered semantics.
- Character select 44D780/820 constructor: real count/row/input locals
  and branch forms still emit 808/813 B; previous 820 B candidate has
  unrelated register allocation differences. Neither is exact.
- Base fighter reset 46B9A0/1525: implicit conversions through real
  SpellRecordCopyShort value_1e/value_3c emit 1527/1528/1530 B.
  No improvement over earlier 1525 B with two unequal bytes.
No full cold replay, whole-product link, or central Factory acceptance.

## gpt-web: connect, result and profile menu closure (2026-12-12)

Base: 11a41c1. Four implementation commits add 22 complete local exact
owners, 7,611 callable bytes / 7,736 payload bytes:
1664 -> 1686 owners, 1,144,949 -> 1,152,560 callable bytes,
25.21% -> 25.37% of the target text. All matching uses natural C++
and the pinned VC8 toolchain; no byte masks or new verifier exceptions.

* f5a598e: 445E20 connect render (752 callable, 768 payload) and
  446D60 host state (322). Shared 0x118C CMenuConnect layout now used
  by constructor, address list, render and dispatch. State signed char,
  address-list cursor +3E4; session completion +3AC. Native cursor y+5.
  Preserve struct CNetworkBase forward declaration (mangling).
  26 affected units replayed.
* 72fef00: 44C120 result active update (619), 44C410 dtor (256),
  44C730 deleting dtor (30), 44BBA0 render (270), 44BCB0 refresh
  (342). Result menu is 0x1674, with twenty 0x108 ResultList members,
  initialized flags +1568, design +157C, selector +15B0, result
  cursor +15B8 and guide +15CC. CProfileMenu allocated at 0xD9C,
  with actual ProfileMenuBaseDataLifetime (0x7EC) +4, not the old
  0x33C method-only layout. Native result cursor x is selection x+64.0,
  not +128.0; literal verification caught and corrected the difference.
  Match preparation uses (7,1). All 26 affected units passed across
  the initial replay and the corrected literal replay.
* f69a9b8: CProfileMenu ctor 453390/496, dtor 4531E0/422,
  deleting dtor 453580/30, render 451C20/223, update 4530E0/227
  (256 payload), primary 451B00/256 (284 payload), state one
  452890/446 (464), two 451D00/236, three 451DF0/248, four
  452A60/371 (388), five 452BF0/371 (388). Complete EH association
  code/data and native Japanese CP932 literals checked. All eleven
  passed. State six and the four commit helpers are still outstanding.
* 6c52b55: full ResultList::populate 44C750/1133, plus native
  deque<int> index 44BE10/100, growmap 44BE80/344 and push_back
  44BFE0/117. ResultList now derives from actual CFileList with
  character id +B4, string deque +B8, int deques +CC/+E0 and short
  deque +F4. Direct friend member access in result update preserves
  codegen. Population uses records_1a4, initial loaded character 20,
  difficulty letters E/N/H/L, native masked empty row text and
  native %03d/%03d time format. Preserved observed clear sequence
  (rows, indices, labels, metadata; not values). Actual 0x20 resource
  group and checked deque providers. 34 primary relocations,
  EH 84FC2F section 125, xdata 87AFF4/76, all validated.
  11 affected units replayed, including seven existing result owners.

Remaining work and private candidates:
- CMenuResult ctor 44C510/543 is not exact. Existing public body was
  updated for actual layout/character availability (15 always,
  conditional 16/17) and remains uncredited. New private candidate
  .analysis/gpt-web-connect-close/result-vector/MenuResult.cpp and its
  ResultMenu.hpp use std::vector<SelectCharacterKey>, actual
  data/menu/result/result.dat and explicit VC8 push_back/erase provider
  declarations. ResultVector.obj ctor is 542 B but differs in stack
  homes and register allocation; dtor is structurally identical 256 B.
  Do not register constructor or conflate close length with a match.
- Actual ResultList destructor 44C0E0 and deleting destructor 44C390
  are not exact yet. Typed implicit destructor COFF emits 139 B EH
  body, versus native shorter body. The real typed ctor remains exact.
  Native scalar deleting dtor inlines four _Tidy calls and CFileList
  destructor. Need real compiler context, not manual padding/assembly.
- ProfileMenuStateSix.cpp / ProfileMenuStateSix4.cpp under
  .analysis/gpt-web-connect-close: rename-state attempts add actual
  controller set_mode(0) on empty name, unchanged name, confirmation
  and cancel paths. Candidate 828 B versus 860 B including switch
  table, with VC8 merging the equality-return path; second comparison
  local variant 700 B, not accepted. Keep private. Commit helpers
  451F20, 452190, 452520, 452670 not registered. Other state bodies
  reference those unresolved native entry points.
- Inspected old fighter reset, collision/balloon and audio handoff
  candidates; did not produce a new verified battle/audio root this
  session. Main large root closed this turn was result population.
- Some existing legacy views and unresolved external names still
  require whole-product linkage unification. Local receipts only;
  no full cold replay, whole-product link or central Factory acceptance.

Target SHA256 verified, tracking and progress checks passed. Worktree clean
after implementation commits. Local logs in .analysis/gpt-web-connect-close.

## Profile commits, music catalog and native practice menu checkpoint

Base 628d30f; six implementation/verification commits through 5dab453
add 12 complete local exact owners and 5,722 callable/payload bytes.
Local ledger: 1,698 exact functions, 1,158,282 callable B,
1,199,066 payload B (25.50% of target .text).

- cb90e32: complete profile file operation bodies: create
  451F20/621, copy 452190/908, delete 452520/324 and rename
  452670/529. Real std::string plus the pinned VC8 operator+ and
  assign/append providers; real ProfileMenuBaseDataLifetime allocation
  size 0x7EC. Full CP932 literals, 112 primary relocations, all
  associated EH verified. EH entries/section sizes/xdata sizes:
  850227/101/76, 8502A9/119/100, 8502F0/56/52, 850330/56/52.
  Preserve native rename file-call ordering; no behavioral cleanup
  was claimed. The existing nominal save receiver still requires
  whole-product type unification.
- 811fdd2: real VC8 prefix string concatenation 42BEA0/179, full
  unwind handler 854918 and xdata 8805D0/44. Genuine explicit
  std::operator+(const char *, const std::string &) instantiation in
  String28Operations.cpp, all nine same-source units replay exact.
- 5a08d6e: practice menu update 44A4C0/592 (Ghidra incorrectly
  separates 24-byte entry and 568-byte continuation), subcursor
  configuration 44A3A0/283. Corrected settings array to +28 rather
  than old TH105 +0C. Category 1 has 20 choices and category 4 has 17.
  For category 4, value 16 disables the dependent design option and
  dims its label. The default subcursor path calls real horizontal
  binder; cases 1 and 4 inline it. Early returns and direct member
  receiver recover 283 bytes exactly. All six then-affected
  MenuPractice/MenuOverlayWave units replayed.
- a6ca349: full MusicList::populate 449F00/883, 31 relocations.
  Actual CsvReader and std::string lifetimes, selects
  data/csv/system/music_limit.csv when replay-header variant is true,
  otherwise data/csv/system/music.csv. Explicit if/else calls are
  necessary; ternary path regresses to 882 B. Locked track label
  literal verified, EH entry 84F878/150, xdata 87AD90/92. Native
  placement delete during deque rollback bound to 40B170.
- c3b1bbc: full practice constructor 44A990/979, 29 relocations,
  EH entry 84F8F7/98, xdata 87ADEC/76. Real group counts
  {0,1,7,4,2,5,2,4,0,0}, resource lookups and checked vector append.
  Use genuine TextureManager::load_texture returning
  DesignTextureHandle by value, rather than an explicit output-pointer
  adapter: this resolves all 28 remaining nonrelocation differences.
  A local inline helper performs the actual checked map lookup,
  avoiding duplicate public CDesignBase::find_object definitions.
- 5dab453: practice render 44A280/273, vector constructor 440610/14,
  checked vector insert 44A900/137. Correct cursor y+5.0 double,
  weather category4 dependent object's base_x_04 = setting * 16.0,
  design rendering and weather tile at x+18.0 using category1 index.
  All seven affected owners replayed exact. CTile renderer 409DF0
  remains unresolved; this is a call binding, not acceptance of its body.
  Practice constructor/update/render/configure and previously exact
  destructor now recovered; scalar deleting destructor still uncredited.

Outstanding candidate work in .analysis/gpt-web-profile-finish/:
- Profile rename state machine 452D80/839 callable/860 payload:
  StateSix variants using controller type, local comparison/result
  types and nonzero branch did not improve old 828-byte candidate.
  Native uses _stricmp result register for substate byte and mode
  argument, and a distinct epilogue. Do not count these experiments.
- BGM stream link_with 4032A0/806: BgmStreamLinkRuntime.cpp uses
  real DirectSoundBuffer8 methods, OggDataSource and typed 0x1378
  stream, checked ring cursor offsets; natural VC8 candidate emits
  808 B. Primary register allocation and native LTCG receiver on
  buffer clear 4187B0 differ. OggPcmRuntime.cpp emits 251 B against
  418D10/252; plain/precise/except versions emit 243 B. Peer uses
  real LTCG, so future work should use genuine linked providers and
  their original compiler context rather than synthetic register ABI.
  All are compiled experiments only, no match ledger credit.
- Earlier deck constructors, character selection constructor, base
  fighter reset (two bytes), large score and character functions
  remain open; this turn prioritized profile and practice business
  paths and music population.

Verification remained selected cold replay of new and affected units.
No full cold replay, whole-product link, or central Factory acceptance.

## Native battle/configuration/deck/music menu checkpoint

Base: 63c0bb3 (1698 exact functions, 1158282 callable B,
1199066 payload B). Four implementation commits:

- 61caa77: 444B50/81 battle pause renderer, 4452F0/30 scalar deleting
  destructor, 40DF90/43 checked unsigned vector subscript. Native
  MenuBattle.hpp now owns the 0x78 CMenuBattle layout with CDesignBase
  and std::vector<unsigned>. Seven affected units replayed.
- 26950c1: configuration constructor 445A20/956, primary update
  4455F0/840 (868 payload), secondary cursor setup 4453E0/485 (516
  payload), render 445310/200, deleting destructor 445DE0/30.
  CMenuConfig is 0x2B0, with eight primary rows, five replay-save
  choices, both audio bars, display and secondary flags, two real
  cursor states. Real value-returning TextureManager::load_texture,
  branch-local cursor binding and argument-evaluating min/max
  order matter. Constructor EH 84F1EC/87, xdata 87A8A8/68.
  Eleven affected units replayed exact.
- a44c76d: **450880/2214 four-deck editor constructor is now fully
  exact**, superseding earlier constructor residual notes. Expose the
  natural inline checked-map lookup helper (CDesignBase reference,
  UiDesignObject **output, int id) instead of repeated direct macro
  expansion or extern template map-find suppression. Real native
  texture value return, natural cursor setup, font/digit formatting,
  four deck maps, five guides and shared card resources. 91 primary
  relocations, EH entry 8500A5, owned handler 275 B from 84FFC0,
  xdata 87B288/140. Six new/affected units replayed exact.
  Private successful source variants in .analysis/gpt-web-deck-finish/.
- 5d8c630: CMenuMusic is 0x1F4, with track_count_144,
  column_rows_148 and guide_14c. Constructor 449D80/342 computes
  signed (count+1)/2 and sets two-column/16-visible-row cursors.
  Primary update 449A00/459 handles odd final rows, unlocked
  music, profile submenu and title BGM; update 449BD0/38.
  Real destructors 449C50/33 (MusicList), 449CC0/185 and
  449EE0/30. EH records for constructor/destructor/primary update
  replayed. Eight affected units replayed exact. The full natural
  renderer is present in MenuMusicRuntime.cpp, but 4498B0/336
  retains two differing operand-offset bytes at +F6 and +100:
  compiler loads window_start before column_rows rather than the
  target's reverse order for second-column index. No exact ledger
  credit for render. Trials in .analysis/gpt-web-music-menu/.

Remaining investigated candidates:
- .analysis/gpt-web-battle-menu/BattleMenuUpdate.cpp: 444BB0/822
  callable/904 payload, natural 904-byte object, 7 unequal
  comparable bytes. Configuration byte73 is read anew for each
  condition (0/1 refresh continuation, 4 asks confirmation).
  Native schedules load selection and receiver before conditional
  jump; current compiler schedules after it. Bool, local mode,
  reference and goto variants did not improve. Do not mask.
- .analysis/gpt-web-battle-menu/BattleCtor-iters.cpp: 444F40/800,
  explicit end then begin iterator locals close frame size but
  six stack-home bytes remain (this/end/erase-return).
- .analysis/gpt-web-deck-finish/CharCtor-native*.cpp: 44D780/820
  character selection constructor still nonexact. New native
  binder/count variants emit 808 or 813; older 820-byte candidate
  remains imperfect. No credit.
- Scene/timeline loader and previous very large battle/character
  candidates were inspected, not solved in this checkpoint.
  Prioritize real type/compilation context rather than equivalent
  expression permutations without evidence.

Checkpoint total: 1713 exact functions, 1164248 callable B,
1205091 payload B; +15 functions, +5966 callable B, +6025 payload B.
All selected cold replays passed. No full replay, whole-product link,
or central Factory acceptance.

## Native arcade progression and card rewards checkpoint

Base: 5d09143 (1713 exact functions, 1164248 callable B,
1205091 payload B). Five implementation commits:

- b0cea70: native arcade post-round resolution 4829D0/198 and
  next-opponent setup 482DD0/121. New pointer/lifetime view
  BattleManagerArcade.hpp establishes the native 0x920 extent and
  state 904, checked opponent list 908, phase counter 914, fade flag
  918, win counter 91C. Native fighter result/delay/finalize fields
  are 574/573/576, not the older 4E9/4E8/4EB view. Base and legacy
  scenario owners still need whole-product type unification.
- 0304d45: six genuine VC8 checked deque range erase/copy owners
  483020/472, 482FA0/115, 482C50/187, 482AA0/201, 456E00/183,
  456840/190. Actual std::deque<int>::erase(iterator, iterator)
  template instantiation in ArcadeCharacterDeque.cpp. Already
  credited folded 457270 not counted twice.
- 70a82d2: native arcade transition preparation 482D10/189,
  info-phase fade/wait state machine 483770/220, checked character
  stage and BGM lookup 43F520/72 and 43F570/72. Real
  std::map<int,unsigned char> globals 8998B4 and 8998CC. Transition
  releases slot 1, swaps slots 1/2, resets terminal state,
  initializes the fighter pair and consumes the next opponent.
- bc5960f: card reward probability 42EEB0/100 callable (120 with
  switch table), common-character card unlock 432470/260 and deck
  card unlock 432580/671. Uses actual checked map/deque/set and
  ProfileDeckResourceGroupNative20 lifetime. Reward keys go into
  ScoreData::record_keys_198, not available_items_50. Native
  probability thresholds by rarity 1..5: 33,20,16,13,10 percent.
  Both unlock functions include verified EH 35 B + xdata 44 B:
  84E058/8799F8 and 84E088/879A24.
- 0dad35c: complete weighted random card reward 432130/826,
  35 relocations, EH handler 84E030/43, xdata 8799C4/52. Native
  rarity thresholds descending 50/20/6/2, unsigned byte comparison,
  one map iterator shared across common and character traversals.
  Select the deque entry after random index generation. Both
  explicit index local and direct subscript reproduce the original;
  public source uses direct subscript. Replayed all four reward
  functions in the updated TU, including the additional genuine
  deque length-error literal.

Private full natural-C++ candidates in .analysis/gpt-web-arcade/:
- Setup-direct.cpp and Setup-do-countdown.cpp: complete arcade
  initialization 483200/1366, 1176/1178 comparable bytes equal.
  Remaining bytes at +1E7 and +3C7 encode the stack return storage
  of the native checked range erase: LEA displacement 38 instead
  of 44. Both roster branches and their seven random removals,
  final opponents, first-round setup, and score reset implemented.
  Do not count as exact. Countdown, shared helper, iterator
  temporaries and native subscript variants do not resolve it.
- Stage-loop-while.cpp: compatible stage helper 482B70/212,
  211-byte candidate, still nonexact. Native deck scan checks
  character 6, stage IDs 14/16/34; do not substitute a new rule.
- ArcadeTransitions.cpp / Transition-fighter.cpp: phase dispatch
  482E50/331 with natural candidate 352 B, still nonexact.
  Native phase 5 publishes reward and advances win count; phase 7
  awards deck/random cards, installs actual end menu; other phases
  call base. The completed score reward implementations now provide
  all three actual reward callees. Nominal receiver integration
  remains to be completed rather than treating target bindings
  as linked implementation.
- Music and CTile residual experiments retained under
  .analysis/gpt-web-tile-pause/. No new accepted renderer or pause
  menu constructor/update. Large scenario loader/balloon and
  prior character candidates not resolved in this checkpoint.

Checkpoint total: 1729 exact functions, 1168325 callable B,
1209188 payload B; +16 functions, +4077 callable B, +4097 payload B.
All selected cold replays passed. No full replay, whole-product
link or central Factory acceptance.

## Native result/continue menus and arcade integration checkpoint

Base e6242a7: 1729 exact functions, 1168325 callable B, 1209188
payload B. Five implementation checkpoints:

- 2be0713: real CMenuEnd constructor 449740/195 and deleting
  destructor 449890/30, with constructor EH and actual result.dat
  resource. Mode 7 clears the score record and result counter;
  both branches hide the profile message.
- 55adf2c: compatible stage selection 482B70/212 now exact;
  distinct checked begin/end expressions reproduce the native
  deck traversal. Next-opponent setup also replayed.
- d605e3e: native CMenuEnd declaration shared by the constructor,
  update, and actual caller; 0x44 allocation extent. Updated replay
  save policy at offset 73. The full 4495C0 update is a 340 B
  candidate against 342 B native payload, not exact.
- d026af8: integrated full natural arcade setup 483200/1366 and
  phase dispatch 482E50/331 in BattleManagerArcadeRound.cpp and
  BattleManagerArcadeTransitions.cpp. Setup object has 1366 B and
  agrees on 1176/1178 comparable bytes: +1E7 and +3C7 checked erase
  return-slot displacements remain 38 vs 44. Multiple real iterator,
  range, and loop-expression variants failed to remove these two
  residuals. Phase dispatch emits 352 B; actual score reward calls
  and real end-menu construction are integrated, but it is nonexact.
  Neither owner was added to the exact ledger.
- Final continue-menu checkpoint: CMenuContinue constructor
  449450/193 and deleting destructor 4495A0/30 exact. Native policy
  0/1 refreshes the network state, 2/3 skips refresh, other values
  choose state 0 when the owner is inactive. Verified continue.dat
  literal at 8594B4 in the shared TU's EH literal inventory, including
  the already matched result-menu constructor. All six lifetime
  units replayed together.

Total: 1734 exact functions, 1168985 callable B, 1209848 payload B;
+5 functions and +660 B in each byte metric. Only affected units
were cold replayed; no full replay, whole-product link, runtime
validation or central Factory acceptance. Large setup, phase dispatch,
and result update are committed source candidates, not exact claims.

## Native base battle manager, rewards and weather checkpoint

Base: 4c7923d. Local baseline: 1734 exact functions, 1168985
callable B, 1209848 payload B. All implementations use native
C++ and the pinned VC8 toolchain; no assembly bodies, explicit
padding, masked comparisons, or synthetic exact credit.

- ae10463: base manager frame pipelines 482860/133, 4828F0/111,
  482960/102. Native completion byte is 577, phase-5 threshold
  is 360 frames, and terminal phase numbers are 6/7.
- ed38b2f: base round resolution 481980/277, phase object
  callback 481AC0/44, shared constant-one slot 483760/6.
  Native round state is at +904, fighter terminal fields +573..577.
- 6cf207f: complete secondary fighter deck reward selection
  432820/443, including EH and literal verification. The native
  per-card probability is selector_random_roll(existing_count+3)==0;
  recovered primary/secondary score reward methods now have
  separately exact implementations.
- 9b65f09: weather timer 4823C0/329 (368 B with jump table),
  secondary weather effect 4388E0/67, weather mode selection
  439770/119. Native sentinel 21 replaces old TH105 sentinel 16;
  weather 19 randomly selects from 0..18. Corrected timer slot to
  void; rechecked all affected manager units.
- 670d81d: complete dispatcher 482530/569 (604 B payload),
  34 relocations and EH 852056/49, xdata 87D194/52. Native
  menu constructors, replay speed 0/1/2/4/8/16, readiness gate,
  and seven actual phase callbacks in the eight-entry switch.
  BattleInputReady.hpp shares the previously exact input view.
- 3923512: complete base setup 481810/334, phase object forward
  481960/17. Native input save/load, stage/BGM, two fighter slots,
  score reset, signed-byte random reward count +2 with a positive
  countdown, and scenario input initialization. The countdown form
  closes the previous two-byte extent difference. Corrected the
  phase object slot-00 parameter; affected manager units replayed.
- Final transition checkpoint: exact fighter round resource reset
  46B420/43, with typed word offsets 49E,4A0,4A2,4A4,740.
  Complete natural C++ base transition candidate at 481EB0 is now
  in BattleManagerTransition.cpp. Native owner 648 B, 692 B payload;
  current 664 B candidate shares repeated unlock-deck tails in
  the nested game-mode switch. Explicit exit/default/goto variants
  in .analysis/gpt-web-base-next failed to close this discrepancy.
  The transition candidate has zero ledger credit, and its
  next-round scenario callee 481AF0 remains unimplemented.
  Earlier arcade setup and arcade phase-dispatch residuals also
  remain open. Existing nominal receiver views and global
  definitions still require whole-product linkage reconciliation.

Local end: 1748 exact functions, 1171579 callable B, 1212516
payload B, +14 functions/+2594 callable B/+2668 payload B.
Selected affected-unit cold replays and tracking checks passed.
No full cold replay, whole-product link/runtime validation, or
central Factory acceptance was attempted.

## Win scenario, native phase transition and practice controls checkpoint

Base 3ff7dfe (1748 exact functions, 1171579 callable B, 1212516
payload B). Five implementation commits from the preceding session
were saved before the Factory connection failed:

- a70a219: complete weighted win scenario 481AF0/959. Native scene
  owner, win/lose strings, four label groups and weights 1,6,3,10;
  full EH and literals verified.
- 846db3d: complete base phase transition 481EB0/648 (692 payload).
  The actual mode-3 path rewards BOTH decks, explaining the missing
  branch in the old candidate; both switch tables and EH exact.
- 92d547f: weather reduction 483CE0/126 and 20-state weather cycle
  483DB0/314 (396 payload).
- 8f26288: practice input controls 42A5E0/662, all 44 relocations;
  native recording/playback, weather and hand operation paths.
- 94565f7: battle presentation 479640/105, idle predicate
  469EE0/14, recovery predicate 469F10/28. Shared query declaration.
End: 1756 functions, 1174435 callable B, 1215498 payload B.

## Native fighter input and practice integration checkpoint

Base 94565f7; local baseline 1756 exact functions, 1174435 callable
B and 1215498 payload B. Six implementation commits:

- 3746ea9: native fighter input sampler 46C8E0/480 and snapshot
  reset 46CAC0/57. Real input link direct flag at +4; checked
  fighter link +750, directional/button counters +754/+75C,
  snapshot +774, release edges +794, timer +7AC, history +7B0,
  control mode +7CC. Reuses the real CInputManagerEx owner.
- 42d4605: native practice CPU input 46CB00/282 (300 payload).
  Mode 3 returns without modifying direction; otherwise target
  position and boundary checks use the verified native +34/+38
  settings and an 8.0 double tolerance. Ordered x87 comparison
  x_ec+8.0 < target closes the previous 22 comparable-byte residual.
- 7ea1c31: complete scripted fighter input dispatch 46D5D0/696.
  Native button and direction packing, capture/reset timing,
  90-entry-history update, bound/CPU/alternate policy dispatch,
  difficulty gates 90/50/25. The genuine packed-word scope ends
  before the virtual policy call, yielding the original tail jump.
- 0387882: real VC8 short-deque _Assign_n 46D890/183 and _Insert_n
  46D050/1404, including both native inline catches at +1B4/+438.
  Associated handler 851670/27 and xdata 87C908/140 verified;
  no duplicated credit for existing deque helpers.
- 5337d49: native eight-bit history initialization 46D950/136
  (assign 90 entries) and SDK unchecked fill 46CC30/92.
  Legacy pack_input declarations still use a different nominal
  signature; the actual recovered history reset is void.
- afdb004: integrated full natural candidates PracticeStateUpdate.cpp
  and BattleManagerPreReset.cpp, sharing PracticeSceneView and
  NativeScriptedInputView. Practice state 42A310/664 (684 payload)
  emits 684 B; remaining register allocation and instruction order
  mismatches are not exact. Pre-reset 482170/585 emits 586 B with
  input-local form; the first actual mismatches after the aligned
  playback/menus/updates are tail branch distances +1B8 etc and
  record-word packing at +1E7 onward. Both compile but receive zero
  ledger credit. The existing practice/manager/character input units
  affected by the shared headers passed selected cold replay.

The unresolved 468D10/198 card advance candidate from the prior
session emits 190 B; 483200/1366 arcade setup still has its two
checked-deque temporary return-slot differences, and 482E50/331
arcade phase dispatch still differs. The latest reorder/default/if
forms did not solve the arcade prologue. Scratch sources and exact
comparison logs are retained in .analysis/gpt-web-practice-next
and .analysis/gpt-web-round-next. Do not count these candidates as
matched until all native code/relocations/literals/EH pass.
Nominal legacy views and provider linkage still require whole-product
reconciliation.

End: 1764 functions, 1177765 callable B, 1218846 payload B;
+8 exact functions, +3330 callable B, +3348 payload B.
All new/affected local cold replays passed; no full cold replay,
whole-product link/runtime test, or central Factory acceptance.

## Native fighter context lifetime, shared startup and common phases

Live starting HEAD was a96b1bb, with 1781 exact functions, 1181071
callable B and 1222152 payload B. Four prior commits since 64cf942
(9816147, bd11515, d202429, a96b1bb) already recovered battle pair
initialization, weather resource/runtime and container providers.
They are baseline, not credited again in this checkpoint. The live
tree also had four pending native slot lifetime/worker source changes;
all were taken forward, not discarded.

- 212d308: complete native four-slot context lifetime: constructor
  46E830/227, destructor 46E420/413 (inventory's 283 B stops before
  member destruction; full owner extends through the return),
  released worker 46E650/126 and COM thread entries 46E6D0/32 and
  46E6F0/32. Verified EH for ctor/dtor; migrated already-exact
  pending worker 46E5C0/142 to real four-slot owner without duplicate
  ledger credit. Actual context extent 0x58, worker pair 10/18,
  wake/done 20/24, owned slots 28, active 38, vector 3C, release list
  4C. All declared header consumers cold-replayed.
- ed9a83b: shared battle runtime initializer 43C230/643. Allocates
  real native slot context, battle object manager, event state,
  effect manager and practice state; loads common resources and
  builds stage BGM lookup map. Complete relocations/EH verified.
- c259a25: action callbacks 46DEC0/323, physics/status dispatch
  46E010/187, fighter render ordering 46E0D0/382, owned/fighter
  render 46E250/133, layer render 46E2E0/87, trail render 46E340/71,
  effect finalization 46E390/71, release all slots 46E920/184.
  Character ID 21 explicitly resets render-order flag to zero;
  this branch was the remaining full-render-owner mismatch.
  All eight exact; complete affected header replay.
- fe1f977: actual per-fighter position 463550/351, transient status
  46A240/237, timers 46A330/470, common action update 463CE0/150.
  Shared pointer-only NativeFighterPhaseObject.hpp names verified
  offsets including motion/clamps, freeze/health, timers, effect
  subobject and resource state. Byte-sized bitwise ground test
  closes final motion residual. The seven dispatch functions
  continued to match after sharing the header.
- 6a04d39: airborne recovery window 463890/350 and resource
  regeneration 463AA0/561, with CPU recovery selection, input
  gating, weather-dependent recovery and capacity thresholds,
  and native frame-modulo bonus tiers. Thirteen affected exact
  units replayed. All callables in the newly recovered common
  action/motion/status/timer path now have natural C++ bodies.
- 3d7c9aa: linked CBattleManager action/physics entry wrappers
  4796B0/11, 4796C0/11, story loading reset 4386F0/35.
  Existing story slot initialization now invokes real native
  four-slot context. Six affected story/phase units passed replay.

End before documentation: 1804 exact functions, 1186158 callable B,
1227239 payload B; +23 functions/+5087 B in both byte metrics.
The older practice state 42A310, pre-reset 482170, card advance
468D10, arcade 483200/482E50 candidates remain nonexact; this
checkpoint concentrated on the native fighter context and the
common update chain instead. Legacy nominal receiver/global views
are not all reconciled for whole-product linking. No full cold
replay, whole-product link/runtime test or central Factory
acceptance was attempted. No ASM or artificial padding used.

## Native battle runtime teardown, background update and render closure

Base 9cfda35: 1804 exact functions, 1186158 callable B,
1227239 payload B; starting worktree clean.

- a4ed4c6: shared runtime destruction 43C6C0/160 and common fighter
  PAT resource release 468A00/245. Real native owners, reverse
  teardown and final common texture/group/map release; regular
  vector subscript lets VC8 eliminate the redundant loop check.
- 1a1294d: partial and complete pair input reset 479710/130 and
  4797A0/222. Native snapshot/button/release-edge fields and
  pointer reload order, using the shared NativeScriptedInputView.
- 0d1219b: complete background runtime update 4709E0/1108.
  Previously 1106 B with numerous shifted offsets. Calculate the
  integer brightness once, then clear delta and dispatch weather
  outside the clamp branches. Complete x87 interpolation, checked
  list traversal and ownership transfer now exact; 34 relocations.
  Existing six units in the same TU cold-replayed.
- f928717: shared render order 47A8D0/209 and pre-render wrapper
  47A9B0/39. Correct native background phase placement and final
  layer 3; actual RenderModeManager and NativeFighterSlotContext
  methods, not legacy three-slot calls. Also bind background update
  to the existing exact update_weather_emission provider 6DCF60.
  Ten affected units passed replay.
- 4caf3f8: asynchronous stage publication 471500/140, stage
  availability record 430C60/58. Native score update excludes
  replay/network sessions; signed stage argument converts to
  unsigned set key. Real list enqueue, notification and synchronous
  dispatch. Existing stage/BGM wrapper cold-replayed.
- 9140892: diagnostic number overlay 43E320/109, background render
  and manager worker entries 471590/32 and 470870/32. Diagnostic
  globals and network virtual slot 38 have verified uses but
  their original field names/precise diagnostic meanings remain
  unresolved. Worker bodies preexisted, newly verified whole
  callable extents and relocations.

The 4715B0 background manager constructor candidate still emits
279 B with 202/215 comparable B matching; differences concentrate
at +9D..+B4 on literal argument setup and zero texture handles.
Six variants (explicit member initialization, body assignment,
implicit member initialization, effect alias/pointer and handle
value assignment) in .analysis/gpt-web-runtime-next did not close
it. No ledger credit. Existing 42A310, 482170, 468D10, 483200 and
482E50 candidates also remain nonexact. New focus this checkpoint
was runtime shutdown, complete background update, and actual
render/scene-stage provider chain. All newly registered and
affected local replay units passed; no full cold replay, whole
product link/runtime test, or central Factory acceptance.

End: 1816 exact functions, 1188642 callable B, 1229723 payload B;
+12 functions/+2484 B in both metrics. No ASM or artificial padding.

## Native story lifetimes, page flow, and fighter movement checkpoint

Base afd9c35: 1816 exact functions, 1188642 callable B,
1229723 payload B. Starting worktree clean.

- e83f0df: native standalone story phase block constructor 43C4C0/183
  and destructor 43C170/185, full EH replay. Native allocation is
  0x904, with real strings, CSV reader, scenario owner at +68 and
  source/destination lists at +8EC/+8F8.
- a0ca06c: native arcade scene constructor 4399C0/103 and normal,
  arcade, story scene allocation at 439680/166, 439D10/166 and
  43C580/211. Native normal allocation 0x908, arcade 0x920; real
  ScenarioNativeLifetime embedded at +8C. Old constructor and
  destructor units migrated and replayed, plus scene selection
  and teardown. Remaining InfoManager/global aliases not unified.
- eba8400: native story step 4629C0/11, render 4629D0/11, page
  advance 4629E0/118, transition code consume 462A60/58, ending
  462AA0/162, initialization 462BE0/312. Character story CSV and
  scenario paths, input binding, event record, list consumption.
  Existing advance/string-dispatch migrated to actual scenario
  owner; all 40 related exact scenario units replayed.
- c767c51: full grounded movement action dispatch 4636D0/442.
  Native surface flags, sequence gate, facing and vertical/
  horizontal action transitions. Ten relocations verified.
- 428c5f5: verify existing natural C++ fighter trail accessors and
  VC8 list providers 4630C0/10, 4630D0/10, 4630E0/29,
  463250/60, 463290/101, 463350/80, 4633A0/160 with EH.
  These seven existing emitted functions newly proven exact.
- 4371c7e: nonexact source candidates. Descriptor overlap
  47A110/1179 now has native two point checks and sixteen edge
  crossings; emits 1032 B. Segment helper 479F90/161 emits 157 B,
  with declaration order experiments yielding 157/167/171 B.
  System effect pool acquire 45EB10/499 emits 498 B, restores
  allocation/reuse/lock/generation behavior using real containers.
  All three compile, no exact ledger credit. Existing three
  HitGeometry exact units replayed. Experimental variants and
  target disassembly retained under .analysis/gpt-web-dec-next/.

CSV advance row 40F8A0 remains 169/167 B; pre-reset 482170 remains
586/585 B after more input-packing variants. Scenario install
45EF50, background constructor 4715B0, practice-state and arcade
candidates remain unresolved. No full cold replay, whole-product
link or runtime test, or central Factory acceptance.

End: 1836 exact functions, 1191220 callable B, 1232301 payload B;
+20 functions/+2578 B in both metrics. No ASM or artificial padding.

## Native story battle pipeline and roster checkpoint

Base 2a494a6: 1836 exact functions, 1191220 callable B,
1232301 payload B. Starting worktree clean.

- 9071104: complete story card hand render 47FA60/353; actual
  checked deque scaling and iterator render, seven relocations.
- bdaacae: story pre-reset input 47FF40/306, full EH; replay
  synchronization, scripted input, pause menu, practice update,
  and phase-sensitive partial/full input reset.
- 450a200: story phase pipelines 4808F0/14, 4809A0/80,
  4809F0/194 (220 payload), 480AD0/88, 480B30/380,
  480CB0/325. Native terminal flags, phase thresholds, delay,
  replay exit/configuration paths, and interlude wait. Two EH
  functions and all affected story units replayed.
- 70a4e13: complete round resolution 4800F0/591. Actual pending
  statistic condition and shared phase-three path; 14 relocations.
  Integrated native card advance candidate 468F10/346, which
  emits 346 B but matches only 235/294 comparable bytes. Not
  registered exact. All 28 affected card/story units replayed.
- 2c496d9: full story phase transition 480370/889 (948 payload),
  both switch tables and complete EH; 56 relocations (16 internal,
  40 external). Correct nested async scene/reward control flow
  and common menu installation path. Shared CMenuContinue header
  extracted from existing lifetime owner; all 17 affected units
  replayed.
- 477e9c9: complete story roster handoff 47FDE0/337 and HUD
  rebinding 4815C0/78, 28 and 4 relocations. Native four-slot
  release/swap/activation, replay slot, metadata, scenario advance,
  and corrected HUD fighter offsets +358/+57C. Existing HUD emit
  unit replayed. Other story HUD binding body still needs review.
- 5dcdb0d: nonexact native collision candidates. Corrected 479E10
  descriptor cross products (236/240 B); three complete group
  traversal candidates 47A040 (189/197), 47A5B0 (362/398),
  47A740 (362/398). Native signed counts +1CB/+1CC, boxes
  +1D0/+220, descriptor arrays +320/+334, primary +348.
  Compiled all candidates, replayed the three existing exact
  HitGeometry units. No ledger credit for these functions.

Remaining leads: story initial setup 47FBD0/496, round reset
480730/294, dispatcher 480E00/513, card refresh 481400/11 and
provider 481180, remaining story HUD binding and virtual helpers.
Card consumption 468D10/198 and 468F10/346 need codegen work;
geometry traversal loop/register differences and previous
47A110/479F90 mismatches persist. Experiments and comparisons
are retained under .analysis/gpt-web-geometry-next/. Distinguish
exact callable bodies from unverified transitive callees. No
whole-product link/runtime test, central Factory acceptance, or
full cold replay was performed.

End: 1848 exact functions, 1194855 callable B, 1236021 payload B;
+12 functions/+3635 callable B/+3720 payload B. No ASM or
artificial padding.

## Native story setup, dispatch, HUD and continue checkpoint

Base b11b97c: 1848 exact functions, 1194855 callable B,
1236021 payload B. Starting worktree clean.

- 9e0d291: story battle setup 47FBD0/496; 44 relocations.
  Replay slot configuration, story CSV initial row and native
  four-slot fighter startup, ordinary stage/BGM fallback, continue
  counters and metadata. Corrected virtual slot 04 setup parameter,
  slot 0C integer return and slot 2C fighter parameter. All 13
  affected story units replayed.
- 40cf555: story cleanup 47FDC0/20, terminal effect and card reward
  480080/107, shared rendering and scenario overlay 480340/46.
  All complete functions and relocations verified.
- 0bc62fa: complete normal HUD gauge binding 47EDE0/648, story
  HUD value binding 481180/351 and dynamic story HUD update
  481030/323. Corrected stale TH105 health/spirit/charge offsets
  to +184/+186/+498/+49E/+4A4/+5E4. Both real gauge templates,
  story attachment and HUD update entry replayed.
- 21b20f6: story pair HUD binding 481610/215 and card refresh
  wrapper 481400/11. Correct native +358/+57C fighter offsets
  and use actual InfoManagerResourceView provider in story round
  resolution. Seven affected exact units replayed.
- b83abe0: complete story dispatcher 480E00/513 (548 payload).
  Native replay skip-loop structure is while-not-ready with early
  exit on button 1 counter==2; normal speed selection occurs only
  after leaving story phases 0/4/6. Correct shared return-2 block,
  full switch table, EH and 31 relocations (9 internal/22 external).
  Original do-loop/return variants 552/548 B were nonexact.
- 7131ced: continue round reset 480730/294; 21 relocations. Actual
  mutable-list iterator assignment inside inline
  NativeBattlePhaseBlock::reset_round_runtime, scenario reset,
  fighter/effect/HUD reset, Continue label stepping. Phase 1 is
  entered even when the label is absent (last 1-byte branch
  residual). All 29 affected block/menu units replayed.
- a0d0335: integrated nonexact native card consumption
  468D10/198 in FighterCardAdvance.cpp. Actual deque pop and
  remaining level/health limit update; natural pop_front form
  emits 166 B and does not yet reproduce native checked access.
  Retained 190/192 B experiments in earlier private directories,
  no ledger credit. Shared FighterCardRuntimeView now names
  health +184 and maximum health +186; story card advance
  468F10/346 uses the real field, but still 235/294 comparable B
  matching after six variants. All 34 affected card/guard-crush
  units replayed.

Remaining leads: both card advances, story record render provider,
other InfoManager runtime/normal binding and stale nominal
receiver/global views. Earlier collision geometry 47A110/479F90,
479E10 and group traversal remain nonexact, as do 4715B0, 42A310,
482170, 45EF50, 483200 and 482E50. The present checkpoint focused
on the complete story battle controller and HUD chain. Experiments
and comparison logs are retained in .analysis/gpt-web-story-next/.
No whole-product link/runtime test, central Factory acceptance,
or full cold replay was performed.

End: 1859 exact functions, 1197879 callable B, 1239080 payload B;
+11 functions/+3024 callable B/+3059 payload B. No ASM or
artificial padding.

## Native normal HUD, expanded info effects and story card checkpoint

Base 24c7dca: 1859 exact functions, 1197879 callable B,
1239080 payload B. Starting worktree clean.

- e23b6c4: normal HUD pair binding 47E260/214 and group effect
  emission 47ED40/85. Correct fighter resource offsets +358/+57C
  and native design-object position/byte-facing arguments. Both
  normal/story emission wrappers replayed.
- 575035a: effect manager tracked object release 47E1D0/122.
  Use real EffectObjectBase/CObjectBase inheritance and checked
  list; actual handle at +15C. Four generated specializations
  have the same native callable shape; ledger counts only one.
- fad3b6b: normal HUD update 47D6F0/168 and complete normal HUD
  render 47D7A0/1221 (67 relocations). Weather-mode sentinel 21,
  double division by 10, positive/negative HUD shifts, native
  network names +4/+24 and sprites +284/+318, local name length
  +C8, width limited to 112, centered at 175/461. Explicit float
  conversion of unsigned name length preserves native x87
  conversion. All five affected units replayed.
- b9a445e: expanded HUD effect action initialization
  6DCB70/266 (626 payload), complete jump and index tables.
  Correct additional effect families 270..315 and final alpha
  reset at 320/323. 21 relocations (13 internal, 8 external).
- 7beefc2: complete story card advance 468F10/346, 13
  relocations. Genuine SpellRecordCopyShort health temporary,
  explicit next card identifier before duration lookup and
  native state store order; actual checked std::deque subscript
  provider retained. Story round and selection callers replayed.
- d246dbe: native InfoEffectManager resource loading 47EC50/30,
  release-all wrapper 47E7A0/8, and base/normal/story scalar
  deleting destructors 47EAB0/30, 47EC70/30, 4817F0/30.
  Actual template instantiation and emitted lifetime functions;
  16 affected units replayed.
- 2f82509: nonexact natural source candidates for combo resource
  loading 478EF0/413 (427 emitted) and checked card removal
  468D10/198 (190 emitted). Combo binds all four real number
  adapters and six design labels; no synthetic layout/padding.
  Card removal now explicitly validates front before pop, then
  updates resource count and maximum health. Retained multiple
  alternate binding and pop forms in .analysis/gpt-web-hud-next/.
  Both compile and six related exact units replayed, no ledger
  credit for either candidate.

Remaining: bottom-level card removal 468D10 still differs at
zero register reuse and subsequent record lookup; combo loader
478EF0 needs adapter lifetime register scheduling. Prior
47A110/479F90/479E10 and group collisions, 460900, 45EF50,
42A310, 482170, 483200 and 4715B0 remain open. Nominal provider
aliases and full product linkage have not been globally reconciled.

End: 1871 exact functions, 1200429 callable B, 1241990 payload B;
+12 functions/+2550 callable B/+2910 payload B. Selected local
cold replay only; no whole-product link/runtime test or central
Factory acceptance. No ASM or artificial padding.

## Meirin object action-entry workstream

- `dbbdd51`: `AttackObject::adopt_parent` at `50CED0/71` is exact. The
  Meirin case 901 call passes its owner; the callee records it at +174
  and appends `this` to the checked child list at +178. Both relocations
  verify against the actual folded SDK owners `6FB680`/`47D030`. Cold
  replay passed for the new unit and the ten affected construction and
  destruction units. The exact ledger now has 1,872 owners.
- `src/characters/MeirinObjectActionEntry.cpp` is the full **nonexact**
  candidate for virtual object action entry `738F70`. The native owner
  comprises 10,566 callable bytes through `73B8B5`, two alignment bytes,
  42 destinations at `73B8B8`, and the 200-byte index at `73B960`
  (10,936 payload bytes). The pinned VC8 ordinary COFF candidate emits
  10,868 B; both dispatches have the same 41 nondefault action IDs and
  identical compressed index bytes. Both contain 50 indirect calls;
  direct-call histograms also agree (including 45 float-to-int calls and
  86 random draws). This does not prove the jump destinations, bindings,
  literal bytes, or function body exact. No ledger credit for this root.
- Continue by recovering native stack home reuse (native `sub esp,14h`,
  candidate `1Ch`) and x87 lifetimes, then align case-local branch/range
  and shared-tail scheduling. Case 800 reloads stored scale before using
  it; case 820 keeps its double loop denominator live across the back
  edge; cases 852/853 overwrite only the third word of the same packet
  before the second spawn. Native 854/855/857 and 856/858 converge to
  shared suffixes. Do not adjust the owner length to include/exclude
  bytes merely to match the current COFF. See
  `.analysis/gpt-62-object-entry/MeirinProduction.{shape,compare.json}`
  and `meirin_diff.py` for the per-case diagnostic (not an oracle). The
  `/fp:strict` and `/fp:fast` probes regressed on the earlier same-root
  candidate. No replay of unrelated units was run.
- The separate Utsuho `7B5F10` 4,220-byte owner still has the known
  415/416 prefix overmerge. `.analysis/gpt-62-object-entry/` preserves
  counter-store order and explicit case-to-case tail controls. The
  former are neutral; the latter alter register lifetime and other case
  scheduling. The original 4,200-byte candidate remains the best there.

Follow-up: the real native sequence callee `4652A0/202` and the related
reset, next/previous block, and frame-application owners are now exact
(717 B total). Their existing typed bodies were checked at their full
boundaries, with all eight direct relocations resolved. Only these five
new units were cold-replayed. The Meirin vtable at `85ECAC` points to
`4652A0` at slot +0C; the callee uses AX but not the upper argument word.
Narrowing the Meirin-only declaration to `short` restores the native
instruction order in the previously swapped sequence calls (e.g. 805
and 822). In the three spark loops, passing the layer predicate directly
also eliminates the separate byte spill. The candidate now emits a
`18h` rather than `1Ch` frame; the target's frame is `14h`. The packet
addresses themselves agree relative to entry SP. The remaining extra
home at entry SP minus `18h` carries x87 single-precision temporaries,
including conversions in case 815, rather than an extra packet word.
See `MeirinWordSequence.{shape,stack}` in the ignored work directory.
That 10,848-byte emitted owner remained nonexact and uncredited.

Case 826 follow-up: the third scale threshold is the native ordered
`>= 10.0f` compare, not a comparison of two predicates. Round the
random heading difference before updating the other rotation, and
compute the signed facing offset before that store. The complete case
now has the native 674 B and 171 instructions with matching mnemonic
and length in order. All 19 case literal references match their PE
bytes; all 11 direct call targets match. The remaining case deltas are
24 stack displacements (+4), the frame pop size, and one branch to a
shared function epilogue. This case diagnostic does not constitute exact
credit. The full owner emits 10,816 B against the required 10,936 B and
retains the 18h frame. See `MeirinThreshold-heading.shape`.

## Complete base fighter round reset

`46B9A0/1525` is now exact in `src/battle/FighterRoundReset.cpp`.
Reuse the actual checked deque const_iterator and signed-to-int record
ID across the opening-card reloads; separate temporaries had reversed
the last dereference's head/count loads at `46BEF8`. This retains all
three validation paths, the typed spell record lookups, and the native
reset call order. The typed receiver prefix is shared with the already
exact derived reset `48B000/528`. The base binds the existing input
history and action scratch implementations, not duplicate providers.
Both scoped cold replays passed; all 23 base relocations (including the
two double literals) are verified. This supersedes the older two-byte
residual notes above.

## Complete arcade opponent setup

`483200/1366` is exact in `src/battle/BattleManagerArcadeRound.cpp`.
Two independent three-entry final-opponent arrays, selected by the same
random index, recover the native hidden checked deque erase return slot
in both selection loops. A single six-entry array, a two-dimensional
array, and a struct containing both arrays do not recover that slot.
The full body has 47 verified relocations. Handler entry `852088`, its
38-byte unwind section starting at `852080`, 44-byte exception metadata
at `87D1C8`, six associated relocations, and both defined strings also
verify. The new unit and the two existing same-source stage and next-round
owners passed cold replay. This supersedes the earlier setup residual;
the arcade phase dispatcher `482E50` is still open.

## Aya object-update full-owner audit (still open)

`6800F0` has 22,930 callable and 23,456 owned bytes. The private
`AyaObjectActionState.cpp` candidate was rebuilt and compared with every
relocation resolved. All nine jump tables, the byte-index array, and the
inter-table alignment match (526 B total). The audit resolved 627
relocations and verified bytes at all 367 defined-literal sites; the
strict result is **141 differing bytes**, all at offsets `+630..+6C0`.
The old 129 count excluded relocated fields. There is no exact credit.

Case 810 is the remaining gap: the candidate materializes the common
constant `5` in EDI and uses it in five comparisons / call arguments,
where the target uses immediates. Four direct calls in this region
were independently paired by decoded instruction and callee, including
three whose instruction addresses moved. Numeric case order, real inline
counter helpers, and compiling with the related exact action-entry owner
did not remove the immediate/register substitution. See
`.analysis/aya-constant-next/CURRENT.md`, `audit.py`, `probe-unit.toml`
and `strict-result.json` before choosing the next source experiment.
Do not promote the private unit or accept the function in pieces.

A bounded, read-only trace of the pinned VC8 `c2.dll` confirms that
`OPENTERLOAD(5)` already exists at the first case 810 guard on entry to
`Color`; the same pseudo-register feeds both intervening constant-5
pushes. The load is assigned EDI by `Color` rather than introduced during
instruction scheduling. See `trace-color-bounded.jsonl` in the private
Aya directory. The detached debug compiler object is not a witness;
the ordinary pinned COFF rebuild and full comparison remain controlling.
Moving a real owner/sequence local or factoring the lifetime decrement
was neutral or regressed; no exact source change for Aya is accepted.

## Meirin signed sequence-window and scale follow-up

`src/characters/MeirinObjectActionEntry.cpp` still builds a complete
nonexact candidate (`10,848 / 10,936 B`). Direct signed member ranges
with inclusive endpoints restore the native paired AX comparisons
in 801, 811, 827 and 910. Case 800 stores the horizontal scale and uses
it for the other scale and subsequent half-scale; case 809 uses a
single parameter pointer for two independent reads. Both now have the
native instruction counts and byte extents. Cases 801, 811, 827, and
910 also align in extent, mnemonic and instruction length, with verified
literal bytes at their aligned operand sites. The 200-byte switch index
still agrees. Frame `18h` vs native `14h`, address-dependent branches,
and x87/call scheduling elsewhere remain unresolved. Explicit ribbon
or hue tail-sharing probes regress the full function; do not credit
matching extent alone. See `MeirinIntervals.{shape,stack}`.

## Complete CGage renderer

`41B500/1010` is exact in `src/ui/GageRender.cpp`. Reuse the working
edge coordinate in horizontal mode for its top, bottom and U edge.
This preserves its own instructions and recovers the later vertical
mode's `fld st(3); fmul [esi+7C]` ordering. The TH105 source suggested
this source form; TH123 slot `87109C+1C`, both RET 8 exits, three call
bindings, manager/device references and all three half-literal operands
were checked independently. The entire renderer and all nine relocations
match. Cold replay was limited to this owner and the one linked consumer
`design-rectangle-vector-construct`; both passed. No credit for the
pending Design loader itself or other gauge/tile functions.

## Complete Yukari fighter action dispatcher

The complete Yukari fighter vtable slot `85D7BC+28` at `5CA930` is
now exact: **70,138 callable / 71,416 owned bytes**. The TH105-derived
port in `.analysis/actionstate-port/work` was still 16 bytes too
large. A live `const signed char &` binding to the facing field in
`clamp826` restores all four `fild; fmul [esi+F4]` sequences in
565/566. No change to the prologue behavior is necessary. Binding
the X coordinate or the horizontal speed instead leaves the drift.
The promoted source retains actual integer query returns with the
observed low-byte tests; the native two-int resource method and
signed-byte card arguments were verified against their callees.

The full audit in `.analysis/yukari-f28-next/strict.json` verified
nine tables (162 pointers, 623 index bytes and seven alignment bytes)
through `5DC028`. All **2,139 relocations** are resolved: 175 internal,
1,119 direct external transfers, 827 verified literal sites, and
18 global references. No associated EH or other code payload is
emitted by this root. The complete owner SHA-256 is
`6df52d13f03c627857ea7c08efc4d5dd0e79b1612ca7b75b600354d05e1a6d5d`.
Rebuild only `--unit yukari-fighter-action-state`; this does not
credit any other fighter dispatcher or unmatched dependency.

## Komachi fighter dispatcher: native frame, control flow still open

The next large root is `6448B0`, 72,012 callable / 73,104 owned bytes.
Native actions 505/506 reuse each 811 spawn's three-word parameter
array for its 817 ring. Passing that existing array to the ring helper
removes two extra 12-byte allocations: frame `508h` becomes native
`4F0h`, the COMDAT grows from 73,088 to the native 73,104 bytes, and
all structurally aligned ESP operands checked in the per-case report
now agree. The full structural probe still differs; this is not credit.
The 530/531 exit hosts and 550/551 phase-completion merge must be fixed
before rechecking the 601/604 loop alignment and replaying all 2,095
relocations. See `.analysis/komachi-f28-next/CURRENT.md` for the current
candidate and raw packet-home evidence. Yukari-style live field bindings
in Aya 810 were neutral for phase/owner and regressed for sequence; the
original 23,456-byte Aya candidate and its 141 differences still stand.
A bounded read-only VC8 observation shows the unwanted 551 next-block
return is deleted by ordinary suffix merging (five matching tuples),
*before* the charged-sequence tail is pooled. Both phase stores and
virtual calls exist before that pass. Rearranging the positive and
negative charge branches and removing the inherited unused helper
arguments do not change the owner. The debugger-observed object equals
the ordinary 73,104-byte candidate with all 2,095 COFF relocation records.
Tenshi `6C3950` now matches 58,400 of 58,412 bytes in the full owner.
Assign the angle through a live reference to `field_380` at the end of
820's paired orbit spawns. This restores all 15 angle-add and adjacent
schedule bytes; binding the reference earlier is neutral. A reference to
the owner frame's pointer field generally leaves the remaining 12 bytes
unchanged. They are all in 817 phase zero: the Y/frame load order and
the first post-contact debris spawn's packet/facing registers. The checked-in
candidate uses the now-verified `absolute_scalar_float` provider and has the
same relocated body as the private angle-reference probe. All 30 tables
and 1,894 relocations (1,086 literal uses) agree. A fresh compile retains
exactly 12 differences. The loop-local array initializer and the scoped Y
expression separately add the same 15 differences starting at `+0x5AB4`,
without helping either 817 site. Keeping the frame reload in the original
X-frame variable changes the extent to 58,392 B; borrowing the frame or packet
view does not fix register allocation. See
`.analysis/tenshi-object-next/{tracked.strict.json,phase0-live-frame-and-packet-init.log}`.
No exact credit yet.

## Complete Arcade phase transition

`482E50/331` is exact in `src/battle/BattleManagerArcadeTransitions.cpp`.
In phase 5, call round finalization once after the two possible win-count
updates; VC8 places the receiver load and call separately in each arm,
matching the native duplicate calls. In phase 7, keep the guarded award
loop and reset the frame at the results-menu exit. These forms restore
the original two-register prologue and constructor cleanup. All 18 body
relocations match, along with the folded `852010/38` cleanup and handler
(entry `85201B`), 44 bytes of unwind data at `87D168`, six associated
relocations and both COFF-defined strings. Replay was limited to the
new dispatcher and its two previously exact siblings in the same TU.

## Complete private gauge initializer

`41B390/360` is exact in the real `CDesignBase::load` linked graph. Use
separate texture-width and texture-height outputs instead of making
`handle.value` a source-level output parameter. VC8 still reuses the
native handle stack word for the width and now chooses the correct
later U/V conversion homes. The private ESI/EAX plus three-stack-word
calling convention arises from LTCG, not from a forced signature.
The whole linked owner, native caller at `40BA3B`, texture size call,
texture manager storage and seven literal references all verify. The
rectangle constructor and sprite deleting destructor also passed the
same scoped replay. All 13 linked verifier mutation/identity tests
passed. The enclosing design loader remains nonexact.

### Outlined texture-count assignment in the design loader

`40C5F0/105` now matches in `design-loader-v1` with all five relative
relocations. Keep `_Assign_n` in CIL, bind the real checked erase and fill
as ordinary COFF instantiations, and retain the native loader call at
`40B415`. An all-CIL vector provider changes the receiver/argument order;
a standalone COFF assign emits 101 B with the wrong frame. The actual loader
context restores the aligned frame while preserving the ordinary erase and
fill ABI. The linked erase is also verified at `40C580/99`, already credited
under fighter PAT. The fill `40CB60` remains context only.

The loader now calls the outlined SDK assignment rather than inlining its
erase/insert loop; it still emits 2,624 B versus the complete 2,696-byte
owner and has no exact credit. Only the new assignment, gauge initializer
and rectangle constructor were cold-replayed. See
`.analysis/design-loader-front-next/design-assignment-cold.log`.

The next fill-insertion dependencies are now exact: checked `_Ufill`
`40CE60/51`, `_Umove` `40CF40/41`, move-backward `40CF70/53`, and the
allocator loops `40D0C0/37` and `40D0F0/37`. Both wrappers call the verified
allocator loops. Typed aliases at `402AB0` and `4106E0` are not counted again.
The ordinary `_Insert_n` probe with those call boundaries still emits 619
instead of 628 B: native inlines `_Ufill` in the reallocation arm but calls
it out of line for the spill arm. Preserve that distinction and recover EH
before crediting the fill owner. The five dependencies passed scoped replay
(`.analysis/design-loader-front-next/texture-storage-cold.log`).

Changing the real gauge and number constructors to CIL in the loader graph
inlines both without disturbing the three exact peers. Inlining the number
field initialization also restores the `CTile::set_texture_options` edge at
native `40BC92`, but the diagnostic emits 2,716 B and still differs in list
push-back joins and rectangle lifetime. None of these loader probes is exact.

## Collision geometry: real preparation caller context

`465E10/2138` is exact in the same TU as the three geometry methods.
Use the existing `LocalAabb` and `ShapeWords` definitions from
`src/battle/Collision.hpp`; `FrameGeometry` keeps each checked vector at its
TH123 offset. A reference to the **live frame pointer member** during the
A refresh restores both the indexed address association and the registers
through the first checked A transform. A pointer copy, a const frame view,
and separate input/output locals were neutral. The full owner ends at
`46666A`; all 40 relocations (including the external `_Xran` tail) and the
two SDK strings verify. Selected cold replay also passed all three geometry
methods and the existing `47D0D0` collision-phase caller. See
`.analysis/attack-transition-next/{prep-native-cold.log,prep-native-cold.diff}`.

Separately, Suika `5EE620` (101,293 callable bytes) still has a nonexact
port. Sharing the turn block and joining after the chained velocity clear
removes the duplicated 214/217 landing and turn logic. Each region now
has its native normalized instruction count, but the last meter branch
polarity, 215 layout and remote padding still differ. The altered
102,800-byte candidate is too short for the 103,008-byte owner, so neither
case lengths nor the removal of the redundant code earns credit.
