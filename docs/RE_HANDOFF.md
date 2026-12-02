# TH123 reconstruction handoff

Updated 2026-12-02 for transfer to another agent. Reconstruction is stopped at
accepted checkpoint `9b89d17`; the handoff cleanup changes documentation and
private storage only. Public repository: https://github.com/N0zoM1z0/th123.

## Start here

Read [AGENTS.md](../AGENTS.md), this file, and the local candidate's `CURRENT.md`
or README before editing. Commit prefix: **`gpt-6.1-sol:`**. Use the short
inspect / natural C++ / compile / complete compare / affected replay loop.

- [PROGRESS.md](PROGRESS.md): generated counts and complete accepted unit list.
- [RE_WORKFLOW.md](RE_WORKFLOW.md) and [ORACLES.md](ORACLES.md): acceptance rules.
- [TOOLS.md](TOOLS.md): isolated tools, flag replacement and private include roots.
- [RE_REFERENCE.md](RE_REFERENCE.md): roster matrix, layout caveats and observed compiler patterns.
- [RE_CHECKPOINTS.md](RE_CHECKPOINTS.md): accepted checkpoint details and native evidence paths.
- [RE_ARTIFACTS.md](RE_ARTIFACTS.md): retained private state and storage cleanup.

## Accepted baseline

| Measure | Value at `9b89d17` |
| --- | ---: |
| Ghidra candidate inventory | 5,558 functions |
| Registered exact functions | 967 |
| Exact callable bytes | 982,895 |
| Exact owned bytes, including switch tables | 1,022,970 |
| Classified origins | 0 / 5,558 |

The ledgers `config/matches.csv` and `config/match-units.toml` are the acceptance
authority. Do not add a private candidate to these counts. Coverage includes
library code and unreviewed candidate boundaries; no linked runnable product
or authored-only coverage has been established.

The latest checkpoint adds four CharacterObject construction/deletion functions,
155 bytes and nine external relocations. Selected cold replay passed for all four.
Their source is `src/characters/CharacterObjectConstruction.{cpp,hpp}`. They use
real inheritance, constructors and compiler-generated scalar deleting destructors.
The normal CharacterObject destructor and Attack constructor/destructor remain
external providers in the public recipes.

## Immediate pending candidate: normal CharacterObject destructor

This was privately matched immediately before the transfer request. **It is not
public, registered, cold-replayed or counted.** Preserve the exact candidate and
promote it as a separate reconstruction change after resuming.

| Item | Retained path or result |
| --- | --- |
| Investigation | `.analysis/characterobject-destructor-next/README.md` |
| Source | `base_nothrow.cpp`, `base_nothrow.hpp`, `BaseNothrowConstruction.hpp` in that directory |
| Complete target | `0x004ADAA0`, 145 bytes; next 15 bytes are outside-owner CC alignment |
| Strict recipe / result | `base_nothrow.toml`, `base_nothrow.results.json`: 145/145 bytes, all seven relocations |
| Compiler profile | `/O2 /GS /GR /EHsc /MT` for this TU |
| Existing four-function control | `ctor_base_nothrow.toml` / `.results.json`: all 155 bytes and nine relocations still exact |

The current public construction header's blanket `throw()` declarations are too
strong for this provider. The exact private model removes those exception specs
and applies **`__declspec(nothrow)` only to the imported AttackObject destructor**.
That models the native caller's observed base-call summary, not a guarantee for
arbitrary corrupt containers or a custom invalid-parameter handler. Blanket
`throw()` loses the required EH/cookie; removing every promise without the base
summary produces an extra eight-byte unwind-state store. The causal 84/153/141-byte
rejections are retained. Do not repeat an exception-specification grid.

Renderer at `+0x354` is a real **nonvirtual 0x54-byte object**; its `+0` is an owner
pointer. Use genuine `delete[]` for the owned words at `+0x35C`, `delete` for the
renderer, and automatic base destruction. Never introduce a virtual slot for it.
The full native EH graph, owned array allocation and dependencies are audited.

`eh-associated-audit.json` independently verifies the complete external 35-byte
code bundle and 44-byte metadata bundle with all six relocations. The unchanged
COFF comparator cannot separate the two generated functions in their shared
section because definition extents are missing. This associated audit grants no
additional exact-unit credit; do not trim or change the comparator to admit it.

To promote: update the public exception model, add the genuine destructor and
renderer view, register the 145-byte main, then cold-replay **the new destructor
and all four existing construction units** affected by that shared header.
Audit COFF literals, including any unreferenced `bad allocation` literal emitted
from the standard headers; that supplemental inventory was not completed before
the handoff. Update ledgers/progress and commit only after those checks.
Do not silently promote a private model as part of documentation cleanup.

## Active large private candidates

These paths are local ignored state and do not exist in a fresh GitHub clone.
Keep work private until the entire owner, tables, relocations and literals pass.
A size gap, normalized comparison or matching helper counts is not an exact result.

| Candidate | Resume source and index | Current diagnostic |
| --- | --- | --- |
| Tenshi ObjectUpdate `6C3950` | `.analysis/tenshi-object-next/work/reviewed.cpp`; `CURRENT.md` / `.json` | Full 58,412-byte owner; 27 actual unequal bytes in actions 817/820. All 1,894 relocations and 1,086 literal sites checked. |
| Patchouli ObjectUpdate `558DF0` | `.analysis/patchouli-object-next/work/positive_fades.cpp` with `work/PatchouliObjectUpdate.geometry.hpp`; `CURRENT.md` / `.json` | Candidate 64,308 vs native 64,496 owned bytes; 58,973 raw unequal bytes. All 1,924 relocations, 1,142 literal sites and direct/indirect call counts checked. |
| Sakuya ObjectUpdate `501BE0` | `.analysis/sakuya-object-next/blend_correct.cpp`; `CURRENT.md` / `.json` | Candidate 45,784 vs native 45,800 owned bytes; 39,146 raw unequal bytes. All 1,124 relocations and 638 candidate literal sites checked; native has 639 sites. |
| Marisa ObjectUpdate `4D5200` | `.analysis/wip/characters/MarisaObjectUpdate.{cpp,hpp}`; `.analysis/wip/marisa-audit-20261202/README.md` | Candidate 60,764 vs native 60,756 owned bytes. Remaining source/codegen differences in 812/827/861/862/869/910/920. All 1,370 relocations and 890 literal sites checked. |

**Tenshi:** 817 phase0 frame-load/register choice and 820 x87 addition order remain
open. Actual C2 tracing preserves the baseline bytes and confirms the current
field-first rank. Pointer-address bindings, inline arithmetic and the orbit helper
were neutral; double precision changes real spills and is rejected. Read the
recorded controls rather than repeating type/helper/alias grids.

**Patchouli:** all 37 native actions have independent reviews. The active geometry
header covers the full +4 rendering receiver and actual RTTI hierarchy. The former
`work/reviewed.cpp` and old header/object remain a frozen baseline; earlier source
generators omit later fixes and must not overwrite the active candidate.
The positive fade arms align 827/860/862/970 control-flow shapes. Remaining work is
801's earlier shared-motion placement, commutative x87 ranks and 900's parent
params-member slot lifetime. The actual bounded C2 tail trace is **already done**
in `.analysis/patchouli-tail-observe-next/`; it does not establish later merges
absent. Hierarchy evidence is in `.analysis/patchouli-hierarchy-next/`.
For active diagnostics pass the geometry header as the second argument to the
private `compare-full.py`; its default is the older baseline header.

**Sakuya:** preserve the full hypothesis and independent action/field reviews.
Positive-arm/packet-hoisting and explicit float-facing controls are recorded;
none admits the owner. Matching a local action or instruction count grants no credit.

**Marisa:** the old 99.76% figure was a length ratio, not a byte-match percentage.
The actual 928 difficulty intervals are 6/3/2 for difficulties 1/2/3. The audit also
corrects 865's x87 square order and 854's promoted literals. Consult the full
rejection and binding ledger before choosing another source experiment.

## Other parked work

| Candidate | Current state and resume evidence |
| --- | --- |
| Aya ObjectUpdate `6800F0` | 23,456-byte extent matches, but 129 non-relocation probe differences remain in action810. `.analysis/aya-work/SUMMARY.md`; base in `.analysis/wip/characters/`. Not strict exact. |
| Utsuho ActionInit `7B5F10` | 4,200 vs 4,220 owned bytes; 415/416 prefix over-shares with 404/406. `.analysis/utsuho-work/SUMMARY.md`. The old 58/59 count is not acceptance. |
| Suwako ActionInit `7829F0` | Old 3,617-byte claim is stale: untouched WIP builds to 3,569; reviewed `split651.cpp` control is 3,573 vs 3,601 native. `.analysis/suwako-entry-next/SUMMARY.md` and `.analysis/suwako-recovery-next/SUMMARY.md`. Recovery footer controls over-share more code and are rejected. |
| Suika / Chirno ControlMode | Two remaining `F+5C` owners; `.analysis/control-mode-roster-audit.json`. Suika center path uses RNG4+10.0, edges use 12.0; private corrected candidate still nonexact. Read `.analysis/suika-control-audit-next/` and `.analysis/chirno-push-next/`. |
| Animation transforms `438E00` / `439190` | Nonexact 439/456-byte candidates, each with a five-byte FILD/PUSH ordering issue. `.analysis/adjacent-leaves-next/render-scheduling-audit.md`; do not repeat the previous source/type/LTCG grid. |

The root matrix and remaining roster work are in [RE_REFERENCE.md](RE_REFERENCE.md).
All 21 input policies and every distinct CPU policy are accepted; 19 of 21 control
modes are accepted. Fighter ActionState roots, remaining ObjectUpdate/entry roots,
engine/UI/network leads and all origin classifications still need work. TH105 and
TH075 are read-only structural references; independently verify every TH123 fact.

## Local state and verification

Pinned target: Japanese 1.10a `resources/th123.exe`, 4,816,896 bytes, SHA-256
`f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`.
Compiler: VC8 SP1 `14.00.50727.762`, TH123's own `.tools/wine-msvc8` prefix and
`.tools/heavy-tool.lock`. Default `/O2 /GS- /GR /EHsc /MT`; explicit trailing flags
replace the whole profile. Use `/GS` only for a unit with native evidence, such as
the pending destructor. Ghidra 12.1.3 uses TH123's own database and exports.

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/validate-tracking.py
python3 scripts/progress.py --check
python3 scripts/ci.py

# On a reconstruction change, select only new/affected units:
python3 scripts/replay-exact-units.py --unit UNIT_NAME
```

All work from the previous compiler/debugger investigations is stopped; no
compiler lock is deliberately held for this handoff. Preserve the target, compiler
prefix, analyzer DB, current WIP source/header pairs, strict results and cold
provenance. The disposable title-capture runtime was removed after checking its
archive/provenance; screenshot evidence remains. Historical large diagnostics
were losslessly compressed; see [RE_ARTIFACTS.md](RE_ARTIFACTS.md) before restoring
one. Storage inventory and the retained-candidate digest index are private under
`.analysis/handoff-20261202/`.
