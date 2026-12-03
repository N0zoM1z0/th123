# TH123 reconstruction handoff

Updated 2026-12-03 for transfer to another agent. Reconstruction is stopped;
this cleanup does not add exact units. Last reconstruction checkpoint:
`f699e90` (`gpt-6.1-sol: reconstruct full string-row insertion and GS construction`).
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
| Exact functions | 1,086 |
| Exact callable bytes | 1,011,177 |
| Exact owned bytes, including tables | 1,051,282 |
| Exact callable / whole `.text` | 22.26% |
| Classified origins | 0 / 5,558 |

The resumed work through `f699e90` added 119 functions, 28,282 callable /
28,312 owned bytes. Counts include library code and unreviewed inventory
boundaries; authored-only coverage and a linked runnable product are unproven.
Private matches, associated metadata and matching size alone add no coverage.

Latest accepted work: genuine SDK row push `40FB10/91` and placement construct
`410670/97`, plus full 88-byte construction EH context verified without credit.
The earlier unaccepted 89-byte row note missed two `RET 4` operand bytes.
Its full end is `40FB6B`, then five CC bytes. No accepted owner was shortened.
Only two new plus seven affected file units were cold-replayed: 1,377 bytes /
44 relocation sites; 25 file mutation tests passed. Current proof:
`.analysis/csv-deque-next/accepted.json` and `CURRENT.md`.

## Latest private lead: SDK allocation and bad_alloc

`.analysis/string-row-allocation-next/CURRENT.md` is the next small checkpoint
ready for review. Source is parked privately in `work/StringRowAllocation.cpp`;
no unfinished allocation source remains in `src/`.

Five whole functions compare exactly through the unchanged COFF oracle:
`410600/97`, `4106E0/91`, `401630/11`, `401640/36`, `402950/25`: 260 bytes /
17 relocations. The associated 274-byte vtable/RTTI/throw graph, all 24 fields
and the sole 15-byte defined literal also match. `candidate.toml`, `check.py`,
`audit-closure.py` and `pending-proof.json` preserve recipes and current digests.
They are **not registered or cold-replayed and receive no ledger credit**.

The old allocation 96/90-byte inventory bounds omit the compiler's terminal
`INT3` after `CxxThrowException`. Full 97/91-byte source owners include that
matching byte, followed by 15/5 alignment CC bytes. This is a boundary-review
lead, not a remaining one-byte mismatch. Review both inventory bounds during
promotion. Then replay only the five new units; no existing header or recipe
was changed. Runtime dependencies are bound, not newly reconstructed.

## File and checked-string contracts

Keep these distinct when investigating SDK context. Actual build recipes and
refusal checks are in the scripts and ledgers; do not extend acceptance by
relaxing a comparator or adding synthetic ABI wrappers.

| Contract | Accepted roots and important limits |
| --- | --- |
| `file-loading-v1` | Seven real CIL roots: plain/encoded/CSV buffers, reader open, CSV reset/load, buffer destruction. Actual `/GL /GS` graph; full caller and 79-byte EH regions exact, no partial-handler witness mode. |
| `string-iterators-v1` | Three real CIL SDK roots: end `40FE10/90`, range erase `40FD00/257`, iterator insert `40FC00/244`. Four normal providers total 561 bytes /11 relocations; actual linked provider code also verified. |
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
length-error control emits357. All remain unaccepted.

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

This handoff changes no accepted code, header, recipe, ledger or comparator;
no cold replay is required for documentation/private artifact cleanup. Preserve
current comparison artifacts and receipts. The private
`.analysis/handoff-20261203/` index records retained digests, compressed history
and removed reproducible output. Restore an archived diagnostic with `gzip -dk`
before running an older script that names its uncompressed path. No TH123
compiler/debugger/analyzer is left running or holding the heavy lock.
