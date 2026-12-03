# TH123 reconstruction handoff

Work resumed from the 2026-12-03 handoff with the exact SDK string-row allocation
and `bad_alloc` checkpoint. See [RE_CHECKPOINTS.md](RE_CHECKPOINTS.md) for proof.
Public repository: https://github.com/N0zoM1z0/th123.

## Read first

Follow [AGENTS.md](../AGENTS.md), then the selected private candidate's
`CURRENT.md` / `CURRENT.json`. Commit prefix: **`gpt-6.1-sol:`**.
Inspect the target, write natural VC8 C++, compile early, compare the complete
owner, replay only new/affected units, update ledgers, and commit.

- [PROGRESS.md](PROGRESS.md) and `config/matches.csv` / `match-units.toml`:
  current accepted counts, full extents, build recipes and bindings.
- [RE_CHECKPOINTS.md](RE_CHECKPOINTS.md): historical accepted changes and proof paths.
  Previous handoff text is also retained in Git; it is not a current status report.
- [RE_REFERENCE.md](RE_REFERENCE.md): roster matrix, layouts and native evidence.
- [ORACLES.md](ORACLES.md) / [RE_WORKFLOW.md](RE_WORKFLOW.md): acceptance rules.
- [RE_ARTIFACTS.md](RE_ARTIFACTS.md): retained private work and cleanup/restore notes.

## Accepted baseline

| Measure | Value |
| --- | ---: |
| Ghidra candidate inventory | 5,558 |
| Exact functions | 1,287 |
| Exact callable bytes | 1,049,527 |
| Exact owned bytes, including tables | 1,089,632 |
| Exact callable / whole `.text` | 23.10% |
| Classified origins | 0 / 5,558 |

The resumed work through `f699e90` added 119 functions, 28,282 callable /
28,312 owned bytes. Counts include library code and unreviewed inventory
boundaries; authored-only coverage and a linked runnable product are unproven.
Private matches, associated metadata and matching size alone add no coverage.

Two small engine/asset helpers also replayed exactly: the integer square
`4097C0/8` and the NUL-terminated path hash `409C80/39` (one relocation to the
existing CRC32 provider). The existing six `AngleMath.cpp` units were replayed
with the new square helper; the path wrapper was replayed alone. The startup
error dialog `409550/45` is also exact: it calls `MessageBoxA` and throws an
`int` zero. The terminal trap and the whole primitive exception record chain
were verified.

Four more SDK container owners are exact: the resource-handle list head factory
`412C80/26` and checked erase `402970/94`, and deque subscripts `412C20/94`
(file-list strings) and `456C80/94` (fighter sequence slots). The same subscript
algorithm occurs at two distinct native addresses. These are SDK bodies, not
additional wrappers for the existing consumer declarations. The value-node
factory `415530/51`, character allocator `4028F0/84` (including terminal trap)
and checked character move `4028C0/33` are also exact. List teardown `402420/72`
includes freeing the sentinel and clearing the head; the old 60-byte analysis
boundary split the last deallocation/cell-clear sequence. Checked byte comparison
`405C70/110` and the SDK character traits comparison `405560/142` also match.
Real substring assign `4020D0/218` and append `4087B0/251` are exact; the
normal SDK C-string constructor differs at the native `RET 4` vs. COFF
`RET 8` (unused allocator parameter removed). The genuine `c_str` (`401E30/14`)
and both checked scalar deque teardowns (`433A50/104`, `413C70/104`) are exact.
The integer list size check `4029D0/165` is exact in the real linked SDK
context; normal COFF lacks its aligned EH frame. The distinct character
pointer specialization at `47D030/160` is exact in ordinary `/GS` COFF, with
79 associated EH bytes and both emitted literals also verified. Handle
recycle `402810/167` now matches in the real texture-release CIL context.
The actual release caller supplies the native EAX receiver and stack token;
ordinary SDK list instantiations preserve both checked calls. All six
relocations and the complete folded node allocator verify. The stable-slot
range error `404850/118` (including its terminal trap and 79 EH bytes) and
checked deque `back()` `4054D0/91` are exact. The latter uses the native
private ESI receiver from the real texture allocator, not a deque erase.
Allocator `4026A0/364`, release `405110/115`, and file-texture wrapper
`405030/99` remain uncredited.

Prior accepted work: genuine SDK row push `40FB10/91` and placement construct
`410670/97`, plus full 88-byte construction EH context verified without credit.
The earlier unaccepted 89-byte row note missed two `RET 4` operand bytes.
Its full end is `40FB6B`, then five CC bytes. No accepted owner was shortened.
Only two new plus seven affected file units were cold-replayed: 1,377 bytes /
44 relocation sites; 25 file mutation tests passed. Current proof:
`.analysis/csv-deque-next/accepted.json` and `CURRENT.md`.

The input/session accessors (`43DF40`, `43E010`–`43E0C0`, and `40A8E0`)
are now accepted. The profile-array address is formed with the verified `7EC`
profile type; the combined counters use the `+38` input subobject. These leaves
bind real native globals without claiming reconstruction of their initialization.
`shutdown_d3d_backend` (`415340/82`) is also accepted; it releases and clears
swap chain, device, then Direct3D interface using the real global at `8A0E10`.
The texture-size query (`405200/148`) is exact with the real `D3DBackend`
global linked from `src/engine/D3DBackendLifetime.cpp`. The device reset
(`415100/281`) is also exact in that context with all 27 relocations. Native
global-specific lifetime (`414DD0` / `414E60`), token lookup, and texture binding
remain source context only, not exact units. The window-mode toggle at
`415220/286` is exact in ordinary COFF: it calls the reset owner, rolls back
on failure, and preserves the native User32 metric reads and window placement.
Listener removal `415440/140` and private erase `4154D0/96` are not yet exact.
The CIL probe uses an EBX receiver where native erase uses the stack, even
with the event cleanup caller (`419510/193`) in the same linked graph. Neither
caller nor erase has been promoted.

Checked short-deque begin/end/front and unsigned-vector range erase are exact
SDK owners. Short-deque assignment `42DBB0/297` and nine checked helpers
are exact in one SDK instantiation, including the deeper insert `42D010/1818`
as one further owner. Its two inline catches, associative handler and xdata
are verified without separate credit. Eight mutation, subscript, growth and
allocation/throw providers now replay exactly, closing the insertion's direct
SDK container callees. The separate `_Xlen` unwind funclet and metadata also
match. The checked copy constructor at `42DCE0/254` is exact through its
inline cleanup/rethrow and terminal INT3; its associative EH also matches.
Replay saving `42B2D0/575` matches with its unwind sections. Save and load
share the native replay state layout; the save caller uses the module path
splitter as a real member and the real `CFileWriter`. Replay loading
`42EAC0/872` now matches through the final failure cleanup
and shared epilogue, with all unwind sections and literals verified. The
per-slot reader `42D7F0/359`, vector clear/erase/copy/destroy, and slot copy
constructor/destructor are also exact. The strict-GS vector provider matches
`_Assign_n` (`42E8F0/218`), `_Insert_n` (`42E5D0/786`), and nine related
allocation/construction helpers, including their EH. Native ordinary fill
`42E2F0` and unchecked backward move `42E440` are still open.
`GuideOverlay::update` is verified at
`443220/55` with its native 8-bit fade steps and virtual color call.

Effect PAT loading `43B460/2608` is exact with 72 code relocations and the
complete unwind sections. This validates the native 28-byte mode payload
and the distinct pre-v5 and v5+ scale reads. Four direct helpers also match.
Six additional callees from the same translation unit are now exact,
including frame insertion `4235D0/880` and group-tree erase `439E00/695`.
The group-tree node insertion `4573F0/509` and 22 deeper allocation, copy,
iterator and rotation helpers are also exact. The effect loader now shares
fighter PAT's four-byte texture handle value type. Its vector assignment
`40C5F0/105` remains open. Fighter resource
initialization `46C0B0/381` matches with the actual TH123 offsets and
five-argument PAT call. Fighter frame construction `466E20/300` verifies
all unwind and establishes the true `0xA8` frame layout. Fighter PAT loading
`4679E0/4078` is exact with its typed texture vector, 103 body relocations,
and complete unwind. Common PAT dispatch `4689E0/31` and six texture and
collision-storage providers are also exact. Placement copy `467800/123`
is verified with unwind; texture erase `40C580/99` and frame erase
`4671B0/129` now match. The frame tail is six DWORDs and three WORDs,
recovering the exact implicit 419-byte assignment plus the 412-byte copy
constructor and its unwind. The fighter frame-vector copy constructor
`4672B0/250` includes its complete inline catch. With the real record
lifetime definitions in the same TU, frame insertion `4674D0/804` and
fill assignment `467880/215` are exact with complete EH. Collision-box
fill assignment `4669D0/122` and insertion `465510/600` also match after
verifying the four-DWORD element type. Group deque teardown
`467960/125` and its `4689D0/5` destructor also match. Wave loading
`46B490/163` and typed texture-vector insertion `40CB60/628` remain open.
The real palette dispatch `408BE0/163` and private raw reader `419F90/243`
are exact in the file CIL context, including raw-reader EH. The PAT caller
now uses the typed mode and palette objects. The BMP reader `419B70/1047`
remains uncredited. DDS loading `409150/696` is exact in the real bitmap
caller CIL graph, including the final cold cleanup jump and 88 supporting
EH bytes. The fallback `408CF0/1106` and upload `41AF70/954` remain
uncredited; the latter requires both native switch destination/index tables.
The real bitmap scalar-deleting destructor `41A0B0/47` now matches the
first vtable slot and all three body relocations. PNG `41AA20/703` and
CV2 `41ADB0/448` also match in the same real DDS/bitmap CIL graph, including
both independent cleanup handlers. BMP loading `41A100/2230` remains
uncredited. Direct row indexing and RGB555 packing bring the real texture
CIL graph to 672 instructions and the full 2,277-byte extent through
`41A9E5` (exclusive). Both switch tables and their alignment match, but the
body still differs in 36 bytes after address replay. An isolated reader
link reproduces the `0x430` frame and leaves 27 differing bytes: palette32
address induction/spill order around `41A42E..41A4CC` and the indexed 16-bit
source SIB at `41A5F7`. Neither probe establishes an exact BMP match.

Select construction `424280/5529` is still open. Its game-mode and match-setup
getters `43DEA0/6` and `43DEB0/6` are exact. The select score predicate
`42FEA0/71` now uses the checked unsigned set at `ScoreData +50` and matches
its two named calls. The select and scenario design
lookup `40CEC0/121`, its checked SDK tree `40D010/105`, and seven neighboring
`CDesignBase` virtuals are exact together (1,289 bytes, 45 code relocations).
The ordinary tree instantiation preserves the ABI, but only the linked CIL
tree member matches. The seven virtuals are verified against the actual slots
at `857A30`. Its implicit design ctor/dtor `422B20/153` and `422BC0/154`
now match from the real scenario-result owner with complete EH. The deleting
wrapper and eleven direct container/IColor providers match too, including tree
erase `421C50/695`. The design insertion path also has exact value-node
allocation `40CA90/56` and checked decrement `40CDE0/119`, including two
terminal CRT tails. The scenario-result ctor calls the canonical lookup
and verifies both unwind states. Cleanup `40BE50/310` now matches in the
real texture lifetime graph with `405110/115` release at `89FF08`. The
loader `40B310` and texture-file wrapper `405030` remain open. The loader's
constant-count pointer-list growth `408710/154` now verifies via the actual
font-color caller, with full unwind and exception metadata. The three shared
color forwarders `40B1D0`, `40B300`, `40B1E0` (11 B each) serve all three
sprite/gauge/number design vtables; aliases are not counted twice.
The two number render virtuals, bound-value dispatch, and 581-byte fractional
renderer now match in a true graphics graph with typed texture storage. The
orientation-table initializer also matches, including its CRT registration
and exact pi literal. The texture binder `405190/107` matches with the real
Direct3D vtable slot. The existing lifetime TU also emits both exact number
scalar deleting destructors (`40B130/60`, `40BE10/61`), three CNumber color
forwards and the four distinct design-base defaults. Folded default color
slots receive one match. Tile rendering and float-angle lookup remain
uncredited providers in this graph.
The character-name key vector at select `+98` is a distinct element-wise VC8 specialization:
`422990/130` push, `422230/137` insert and `421FE0/592` fill insertion are
exact as a four-byte character-key enum. Both inline catches and all 167
supporting EH bytes verify. The separate scalar vector push `40DFC0/110`
and single insert `40E1B0/143` are exact in the real SDK CIL graph. The
`40E330/475` multi-insert now also matches when the real four-byte allocator
remains a shared entry. Aligned length error `413E90/124` verifies its
terminal trap, full EH and exception metadata. Four ordinary scalar
fill/move leaves also match.

Collision debug rendering `46A780/3049` is exact, with 20 native line calls,
one filled rectangle call, and 106 verified relocations. It uses the TH123
prepared box/descriptor offsets and the actual x87 coordinate globals.
This does not credit its separate geometry-preparation producer `465E10`.

The existing profile primary-text take is verified at `40ED80/11`. Candidate
window setup `40E9A0/111` differs only in the two frame size operands with
all seven relocations resolved; see the private provider notes.

Common action dispatch `439490/14` and word copy `4639F0/15` now replay
exactly. The latter's historical symbol name is retained for existing users;
its TH123 layout copies the word at `+186` to `+184`. The 21 other exact
units including the changed fighter header were replayed as well.

## Accepted SDK allocation and bad_alloc

`src/assets/StringRowAllocation.cpp` instantiates the actual SDK templates.
Five whole functions are now accepted after selected cold replay: `410600/97`,
`4106E0/91`, `401630/11`, `401640/36`, `402950/25` (260 B, 17 relocations).
The allocation bounds now include the compiler's terminal `INT3` after
`CxxThrowException`; 15/5 alignment CC bytes remain outside the owners.
The associated data/literal audit is in
`.analysis/string-row-allocation-next/accepted-closure.json`; no additional
metadata or CRT dependency coverage was claimed.

## File and checked-string contracts

Keep these distinct when investigating SDK context. Actual build recipes and
refusal checks are in the scripts and ledgers; do not extend acceptance by
relaxing a comparator or adding synthetic ABI wrappers.

| Contract | Accepted roots and important limits |
| --- | --- |
| `file-loading-v1` | Thirteen real CIL roots: plain/encoded/CSV buffers, reader open, CSV reset/load, buffer destruction, both `logic_error` constructors, string-row `_Xlen`, list size check, and palette dispatch/raw reading. Actual `/GL /GS` graph; complete EH regions, no partial-handler witness mode. |
| `string-iterators-v1` | Three real CIL SDK roots: end `40FE10/90`, range erase `40FD00/257`, iterator insert `40FC00/244`. Four normal providers total 561 bytes /11 relocations; actual linked provider code also verified. |
| `texture-query-v1` | `405200/148` dimension query, `415100/281` device reset, `402810/167` token recycle and `4054D0/91` deque back. Real D3D storage, actual private EAX/ESI callers, named Kernel32 and SDK callees, all 41 code relocations and literals. |
| `texture-file-v1` | DDS `409150/696`, PNG `41AA20/703` and CV2 `41ADB0/448`. Real bitmap/file-reader and PNG/zlib CIL graph, named D3DX import thunk, bitmap vtable and callback checks, complete CFG/cleanup EH. The bitmap caller and upload are context only. |
| `texture-manager-lifetime-v1` | Ten owners (960 B), including ctor/dtor `4052A0`/`405370`, CRT initializer/exit `855180`/`8559A0`, release `405110`, and design cleanup `40BE50`. Checks typed storage, RTTI/vtables, and constructor EH. Lookup and texture-file loading remain uncredited. |
| `design-render-v1` | Seven design virtuals, `40CEC0/121` lookup, `40D010/105` checked find, `40CA90/56` value-node allocation and `40CDE0/119` iterator decrement. Real VC8 boundaries, RTTI and complete branch/call bindings. |
| `select-vector-v1` | Scalar push `40DFC0/110`, insert `40E1B0/143`, multi-insert `40E330/475`, checked access `40C410/95`, aligned length/range throws `413E90/124`, `40C660/124`. Real SDK CIL/COFF boundaries, named relocations, all literals and throw EH/metadata. |
| Memory codecs | Two real CIL codec owners remain accepted. Their bounded backend does not admit general ScoreData or file-parser graphs. |

The file graph's normal CSV provider now uses `/GS`: actual constructor97 /
row91 plus full88-byte EH also match in the DLL. Placement delete `40B170/1`
was checked without duplicate coverage. Older normal `/GS-` constructor84 is
not the accepted context. All defined COFF literals and CIL literals, receipts,
actual calls, vtables and fixed data are checked; no comparison DLL is executed.

CSV parsing `40F420` is still **583 source /635 native owned bytes**; native
callable extent is575. Normal end39/90 and insert216/244 remain nonexact in
that file context. Row push91 is now exact in both contexts. Row advance
`40F8A0` is still169/167 with a native EDI row-access helper. Read
`.analysis/csv-deque-next/`, `csv-stream-next/`, `csv-closure-next/`,
`csv-insert-next/` and `csv-sdk-next/` before repeating old extern/member controls.
Growmap `410050/341` still differs by35 save/call scheduling bytes; the extern
length-error control emits357. The deque range-insert wrapper `410840/95`
passes `this` on the stack and returns with `RET 28h`; the normal VC8 SDK
instantiation is 88 B with register `this` and `RET 24h`. In the current real
LTCG file graph the wrapper instead inlines into the row copy constructor.
An extern-template consumer with the real instantiation in a separate CIL TU
still inlines the wrapper. See `.analysis/string-row-range-next/CURRENT.md`.
None of these roots is accepted. Three range-body callees **are** exact:
`push_front` `4110C0/92`, `pop_front` `411120/80`, `pop_back` `4103D0/85`.
The same SDK TU also emits three now-accepted `logic_error` providers:
`what` `4016E0/14`, scalar delete `4016F0/71`, destructor `401740/50`.
The `length_error` copy constructor (`402620/25`, bound by its catchable type)
and the checked-string destructor (`401E00/38`, seen in `_Xlen` cleanup) also
passed cold replay as genuine SDK COFF owners.
The two `logic_error` constructors (`401670/107`, `4017A0/113`) and string-row
`_Xlen` (`410430/124`, including the terminal INT3) are exact in the linked
file graph. Their ordinary COFF variants remain nonexact. All three 79 B EH
regions and 425 B of associated exception records are checked, but not credited.
`410430` is also called at `4177E8`; do not count a native folded entry twice.

## Large candidates

All paths below are ignored local state, absent from a fresh GitHub clone.
Transfer the workspace separately. Preserve source/header pairs and whole-owner
boundaries; read rejected controls before trying another source shape.

| Candidate | Canonical source and evidence | Current full diagnostic |
| --- | --- | --- |
| Tenshi update `6C3950` | `.analysis/tenshi-object-next/work/reviewed.cpp` + `work/TenshiObjectUpdate.hpp`; `CURRENT` | 58,412 owned bytes;27 unequal bytes in817/820. All1,894 relocations and1,086 literal sites checked. |
| Patchouli update `558DF0` | `.analysis/patchouli-object-next/work/positive_fades.cpp` + `work/PatchouliObjectUpdate.geometry.hpp`; `CURRENT` | 64,308 source /64,496 native owned;58,973 unequal bytes.1,924 relocations,1,142 literal sites. |
| Sakuya update `501BE0` | `.analysis/sakuya-object-next/blend_correct.cpp` + `SakuyaObjectUpdate.hpp`; `CURRENT` | 45,784 /45,800 owned;39,146 unequal bytes.1,124 relocations;638 source /639 native literal sites. |
| Marisa update `4D5200` | `.analysis/wip/characters/MarisaObjectUpdate.{cpp,hpp}`; `.analysis/wip/marisa-audit-20261202/README.md` | 60,764 /60,756 owned; remaining812/827/861/862/869/910/920 source/codegen differences.1,370 relocations,890 literal sites. |

Tenshi:817 phase0 frame-load/register choice and820 addition operand order remain
open. Iterative C2 rank write `10B269F5` and descending comparator `10BB6490`
explain the current field-first choice; they do not recover original source.
The latest `.analysis/tenshi-817-register-next/` observation found **zero writes**
to the selected symbol+3C / operand+C fields and **zero subsequent reads** of
three operand+C IDs. These fields do not establish physical allocation. Both
observed outputs retain every58,412 code byte and1,894 raw relocations. Tools
exited, lock free. Do not repeat those field watches or the old declaration,
helper, alias and precision grids. Runtime heap addresses are not reusable.

Patchouli: all37 native actions reviewed. Preserve both active geometry pair
and frozen reviewed baseline. Remaining801 shared motion, x87 ranks and900
parent-params lifetime; bounded tail observation already completed in
`.analysis/patchouli-tail-observe-next/`. Pass the geometry header explicitly to
private `compare-full.py`; its default is the old header. Earlier generators
omit later work and must not overwrite current sources.

Sakuya: packet-hoisting/float-facing controls are recorded and rejected.
Marisa: old99.76% was a length ratio;928 difficulty intervals are6/3/2 for1/2/3.
None of these diagnostics establishes partial exact coverage.

## Other unresolved work

| Candidate | Resume evidence and limit |
| --- | --- |
| Design loader `40B310` | `src/ui/DesignBaseLoad.cpp`; native 2,666-byte body plus two alignment bytes and seven jump entries ending at `40BD98`. The rectangle-vector constructor `40C920` is exact in `design-loader-v1`; its caller is context only. Resume from `.analysis/select-constructor-next/CURRENT.md`. |
| Script line parser `405930` | `src/battle/ScriptFileLoading.cpp`; now 399 B, matching native extent but not bytes. Its caller `405810` and map lower bound `405FF0` are exact. This is the second native caller of deque push `405BB0`, also called by texture acquisition `4026A0`. |
| Score loader `433330` | `.analysis/score-load-next/CURRENT.md`; `load-native-reader.cpp` + local headers.1,672-byte owner, six unequal SIB bytes; no repeated source/type/fold-watch grid. |
| Score progress refresh `431250` | `.analysis/score-progress-next/CURRENT.md`; enum COFF2,473 /native2,507, real CIL2,717. Extra erase calls remain unbound; no public enum change or provider credit. |
| AttackObject normal dtor `46B600` | `.analysis/attackobject-destructor-next/CURRENT.md`; source358 /native296 because `_Tidy` inlines. Native72-byte provider `72DB10`; profile/spec/context controls rejected. |
| Collision-frame preparation `465E10` | `.analysis/attack-transition-next/CURRENT.md`; full2,138-byte owner,160 unequal bytes, all40 relocations checked. Caller `47D0D0/1560` is accepted; this callee is not. |
| Collision gates/helpers | `.analysis/collision-gates-refine-next/CURRENT.md`: general hit `47AA50/1910`, selector `469F70/642`, queue advance `468D10/198` remain unaccepted. |
| Aya update `6800F0` | `.analysis/aya-work/SUMMARY.md`; equal23,456-byte extent with129 diagnostic nonrelocation differences in810; not strict exact. |
| Utsuho init `7B5F10` | `.analysis/utsuho-work/SUMMARY.md`;4,200 /4,220 owned,415/416 over-shares with404/406. Old58/59 is not acceptance. |
| Suwako init `7829F0` | `.analysis/suwako-entry-next/` and `suwako-recovery-next/SUMMARY.md`; baseline3,569, split6513,573 /native3,601. Old3,617 claim is stale. |
| Suika / Chirno control | `.analysis/control-mode-roster-audit.json`, `suika-control-audit-next/`, `chirno-push-next/`. Suika centerRNG4+10.0, edges12.0; corrected candidate still nonexact. |
| Animation transforms `438E00` / `439190` | `.analysis/adjacent-leaves-next/render-scheduling-audit.md`;439/456-byte candidates each retain FILD/PUSH scheduling differences. |

CharacterObject normal destruction `4ADAA0/145` is **already accepted**, including
associated35-byte EH code /44-byte data checked without extra coverage. Its
`.analysis/characterobject-destructor-next/` directory contains accepted proof,
not a pending promotion. AttackObject normal destruction is the pending one.
All21 input policies, every distinct CPU policy and19 of21 control modes are
accepted. Fighter ActionState roots, remaining roster roots, engine/UI/network,
origin review and product linking still need work.

## Verification and transfer

Pinned target: Japanese1.10a,4,816,896 bytes, SHA-256
`f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`.
Compiler: VC8 SP1 `14.00.50727.762`, TH123's own Wine prefix/heavy lock.
Default `/O2 /GS- /GR /EHsc /MT`; explicit flags replace the entire profile.
Use each unit's evidenced recipe. Ghidra12.1.3 uses TH123's own read-only
analysis workflow. TH105/TH075 are read-only references; verify every TH123 fact.

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/validate-tracking.py
python3 scripts/progress.py --check
python3 scripts/ci.py

# Only after changing reconstruction code or its inputs:
python3 scripts/replay-exact-units.py --unit UNIT_NAME
```

Preserve current comparison artifacts and receipts. The private
`.analysis/handoff-20261203/` index records retained digests, compressed history
and removed reproducible output. Restore an archived diagnostic with `gzip -dk`
before running an older script that names its uncompressed path. No TH123
compiler/debugger/analyzer is left running or holding the heavy lock.
