# TH123 reconstruction handoff

Source/ledger checkpoint: `b3d3902` (2026-12-13). The target is the original
Japanese TH123 1.10a. At this checkpoint, [PROGRESS.md](PROGRESS.md) records
**1,899 exact owners**, **1,286,774 callable bytes** and **1,329,721 owned
bytes** with switch tables. Callable coverage is **28.33% of `.text`**, not a
measure of authored-only coverage or a runnable reconstructed executable.
There is no demonstrated whole-product link or 100% target match.

## Before changing code

1. Read [AGENTS.md](../AGENTS.md) and [RE_WORKFLOW.md](RE_WORKFLOW.md). Work
   against `resources/th123.exe` and the pinned VC8 SP1 profile. Use TH105 or
   TH075 only as read-only references, and verify every binding against TH123.
2. Check `config/matches.csv` by **target address** and look up the recipe in
   `config/match-units.toml`. Those ledgers override historical notes, private
   `CURRENT` snapshots, and the unreviewed boundaries in `config/functions.csv`.
   A checked-in source file or a match of one switch case does not imply credit.
3. Pick one large owner. Start from its best verified candidate and audit,
   then compile one meaningful source change at a time. Keep the pinned
   compiler and headless analyzer serial; reuse existing analysis and use
   `nice -n 10` for exploratory builds. Preserve the complete function,
   jump/index tables, literal bytes, relocations and associated EH.
4. Only after zero differences, register the complete owner, cold-replay it
   and any other affected units, run `scripts/progress.py`, validate tracking,
   and commit a small coherent checkpoint. Do not blanket-replay `--all`.

For historical findings, including prior case experiments, the previous
2,109-line handoff is preserved unchanged in Git:

```bash
git show b3d3902:docs/RE_HANDOFF.md
```

Its older sections report results at the stated commit, not current status.
[RE_REFERENCE.md](RE_REFERENCE.md) maps roster slots and layout caveats;
[RE_CHECKPOINTS.md](RE_CHECKPOINTS.md) records additional accepted work.

## Resume here: large nonexact owners

Sizes below are native **callable / complete payload** bytes. Residuals describe
named witnesses, not a claim of acceptance or runtime equivalence. Prioritize
finishing whole large owners over adding unrelated small matches.

| Owner | State and source to resume |
| --- | --- |
| **Alice object update** `00527280`, 87,760 / 89,084 | `src/characters/AliceObjectUpdate.cpp` (every native case ported; updated 2026-12-23, after the checkpoint above). Emits 89,144 B with the native frame and packet slots; a lockstep control-flow walk finds no behaviour, literal or receiver difference. Parked on compiler allocation only: x87 0.0f/5.0f order at an 852 join (one more counted 0.0f reference fixes it and gives 89,100 B), constants 2/9 not hoisted at the 858 switch, zero-register placement in 831, register swaps in 849/900/805. Compare with `.analysis/alice/cfgcmp.py` and `constcheck.py`. |
| **Komachi fighter action state** `006448B0`, 72,012 / 73,104 | `.analysis/komachi-f28-next/505-506-reuse-packet/KomachiActionState.{cpp,hpp}` and sibling `CURRENT.md`. Frame `0x4F0` and full extent agree; 530/531 exit hosts, 550/551 shared continuation, and 601/604 loop layout remain open. |
| **Suika fighter action state** `005EE620`, 101,293 / 103,008 | `.analysis/suika-f28-next/CURRENT.md`. The original pair in `.analysis/actionstate-port/work/suika/` is the comparison baseline (emits 103,072 B). `flight-late-label/` is a useful 214/217 source lead, not a replacement (emits 102,800 B). Compare the native `0x6B8` frame and 605 packet/timing paths. |
| **Aya object update** `006800F0`, 22,930 / 23,456 | `.analysis/wip/characters/AyaObjectActionState.{cpp,hpp}` and `.analysis/aya-constant-next/{CURRENT.md,probe-unit.toml,strict-result.json}`. **141 unequal bytes**, including moved relocation operands; 129 was the structural-only count. |
| **Patchouli object update** `00558DF0`, 63,436 / 64,496 | `src/characters/PatchouliObjectUpdate.cpp` (all native actions ported; updated 2026-12-23). Emits 64,528 B; a lockstep control-flow walk (`.analysis/patchouli/cfgcmp.py`) finds only operand-order and packet-push differences. Parked on: (1) x87 operand order of `rotation_12c += field_378` differs by region (native loads rotation first at 801-820, 848-850, 900-920); (2) action 801 state 0 loads facing into EAX instead of ECX, so other states cannot share its full movement tail. Compare with `casecmp.py` and `tails.py`; search placement with `flips.py`/`triples.py`. Not registered in the ledgers. |
| **Reimu object update** `004B1070`, 39,788 B (function extent 40,128 with tables) | `src/characters/ReimuObjectUpdate.cpp` (rebuilt from the v1.10a disassembly, 2026-12-23; `.analysis/reimu/translate.py` must not be rerun). Emits 40,144 B, 32 differing lines; `casecmp.py` shows every action exact except 815 and 910; `constcheck.py` and `symcheck.py` check clean and `cfgcmp.py` diverges only at those two residuals. Parked on: (1) 815 keeps zero in `ebx` where native tests and stores immediates; it appears once other actions compile alongside it (`bisect815.py`, `h815.py`); (2) one 910 heading add loads `field_378` before `params_35c[0]`, and which form fixes it changes with unrelated edits. Not registered in the ledgers. |
| **Sakuya object update** `00501BE0`, 45,090 / 45,800 | `src/characters/SakuyaObjectUpdate.cpp` (all 39 native actions; rebuilt from the v1.10a disassembly, updated 2026-12-23; the older `.analysis/sakuya-object-next` files no longer exist). Emits 45,820 B with 72 differing instructions; literals and callee addresses check clean. Parked on: (1) paired wall-bounce checks emit `fld vx; fmulp` where native has `fmul [vx]` (803, 811, 816, 849, 856, 858, 860, 900). An `else` or early `return` between the checks gives `fmul` but changes the flow, and testing `x_ec` first gives `fmul` but reorders the tests; (2) 815 loads 0.0/1.0 in the opposite order; (3) `rotation_12c + params[1]` add order (859, 862, 901); (4) 823 cases 5 and 9 are identical in native but VC8 merges them when written identically; (5) 821 and 823 small scheduling. Compare with `.analysis/sakuya/casecmp.py` (per action), probe spellings with `var.py`. Not registered in the ledgers. |
| **Meirin object action entry** `00738F70`, 10,566 / 10,936 | `src/characters/MeirinObjectActionEntry.cpp`; the signed range and scale-reload revision emits the native extent but is nonexact. Frame `0x18` versus native `0x14`, x87 lifetimes and shared-tail layout remain. `.analysis/gpt-62-object-entry/MeirinIntervals.{shape,stack}` is navigation, not an oracle. |
| **Other fighter action-state roots (`F+28`)** | Of 21 roster owners, only **Yukari** is exact. Suwako `00765AB0` is the largest inventory candidate (114,444 callable B; boundary still to review). `.analysis/actionstate-port/HANDOFF.md` indexes the other TH105-based ports. Re-establish owner/table boundaries and frame sizes before relying on per-case scores. |

### Narrow next decisions

- **Komachi:** the start of 505/506 must reuse the 811 spawn packet for the
  817 ring. Keep that source and its stack-home proof. `trace.jsonl` shows
  ordinary early suffix merging removes 551's next-block tail before
  the charged-sequence tail is pooled; reordering both case bodies is
  not a fix for the whole owner.
- **Aya:** the extra constant-5 load already exists in lowered IR before
  `Color`; register selection merely assigns EDI. See `trace-color-bounded.jsonl`.
  Native uses immediate comparisons and pushes. Avoid repeating source
  variations that only rename or relocate a local.

## Accepted work not to redo

| Unit or group | Verified state at the checkpoint |
| --- | --- |
| `yukari-fighter-action-state` `005CA930` | **70,138 / 71,416 B**; nine tables and 2,139 relocations, including 827 literal sites. Live facing field reference in `clamp826` recovers native x87. `src/characters/YukariActionState.cpp`; `.analysis/yukari-f28-next/strict.json`. |
| `scenario-native-command-update` `00460900` | **6,584 / 6,692 B**; 27 jump entries, 307 body relocations, complete EH with 23 associated relocations. `src/battle/ScenarioNativeUpdate.cpp`. Keep the checked wait erase distinct from the continuation erase and the live deque-head origin distinct from the cursor snapshot. `.analysis/scenario-command-owner-next/{command-update-closure.json,command-update-cold.log}`. |
| Scene character install `0045EF50`, event cleanup `004281F0` | **697 B** with EH, and **10 B** with the `CloseHandle` relocation. Both exact; the folded event destructor is counted once. `.analysis/scenario-install-next/{cold.log,pair-aliases.json}`. |
| Base reset `0046B9A0`, arcade setup `00483200`, phase dispatch `00482E50` | **1,525 B**, **1,366 B**, **331 B** exact. Historical two-byte reset and arcade candidates are superseded. See commits `ae649a9`, `04e45a8`, `2696564`. |
| Collision preparation `00465E10`, tile render `00409DF0` | **2,138 B** in the actual geometry TU, **756 B** in the real linked number-render graph. The standalone COFF tile candidate is not the accepted witness. See `669380d`, `11ed116`. |
| Linked design dependencies | Gauge init `0041B390/360`, rectangle-vector constructor `0040C920/163` and count assignment `0040C5F0/105` are exact in `design-loader-v1`. Checked storage `40CE60`, `40CF40`, `40CF70`, `40D0C0`, `40D0F0` also have exact rows. The loader itself does not. |
| Script destructor `00405660`, tree increment `00406420` | Both already exact in `file-loading-v1`; don't promote the older parked proposals again. The line parser, map find, and `clear_commands` `004056C0` remain open. |

## Other substantial open work

- **Select/design loaders.** `CSelect` ctor `00424280` owns 5,529 B through
  the RET at `00425818`. `CDesignBase::load` `0040B310` owns 2,666 / 2,696 B
  and is source context in `src/ui/DesignBaseLoad.cpp`. Actual `design-loader-v1`
  context matters for private LTCG ABIs. `.analysis/select-constructor-next/CURRENT.md`
  indexes the owner and `.analysis/design-loader-front-next/` holds newer probes.
  Assignment outlining emits 2,624 B for the caller; the follow-up CIL number
  field probe emits 2,716 B and still differs in lifetime and list joins.
  Texture `_Insert_n` `0040CB60/628` is open: reallocation inlines `_Ufill`,
  whereas the spill arm calls it; verify EH as well. Texture file wrapper
  `00405030/99` and allocator `004026A0/364` also remain open. See the old
  handoff's select/design section for call sites and the bitmap probes.
- **Scene render and timeline.** `src/battle/ScenarioBalloonRender.cpp`
  for `0045B0D0` emits 1,333 B versus native 1,329 B; not exact. Preserve
  the native pivot/scale writes and signed half-width conversion while
  resolving clamp joins and x87 argument homes. See `.analysis/balloon-render-next/`.
  `0045A660` timeline loader owns 2,098 / 2,232 B; start from
  `.analysis/gpt-web-scenario-close/TimelineLoader-typed.cpp`. Neither the
  exact scene command dispatcher nor its dependencies close these owners.
- **Score load** `00433330`, complete 1,672 B, not the shorter inventory
  entry. `.analysis/score-load-next/CURRENT.md` indexes the private reader
  and six SIB differences; the associated EH still needs full verification.

## Verification and transfer

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/validate-tracking.py
python3 scripts/progress.py --check
python3 scripts/ci.py
# Example only if this source or one of its inputs changes:
# python3 scripts/replay-exact-units.py --unit yukari-fighter-action-state
```

For comparison-only inspection, `scripts/compare-coff-function.py --unit NAME`
reads an existing object; `scripts/compare-linked-function.py --unit NAME`
checks a linked witness and its receipt. Linked receipts may be stale when a
shared manifest fingerprint or parser version changes. The handoff audit
recompared six retained COFF owners exactly and reproduced the 141-byte
Aya residual (the Marisa and Tenshi object updates have since closed). Five retained linked checks rejected stale inputs
(design loader and number-render fingerprints, file-loading parser versions).
These are **not new cold-replay failures**: when working on one of those graphs,
regenerate its selected witness with the registered cold-replay recipe. Do not
edit receipt hashes or claim that an unchecked linked witness passed.

A plain clone does not carry private inputs or evidence. See
[RE_ARTIFACTS.md](RE_ARTIFACTS.md) for the transfer and restore policy. Supply
TH123 through the existing authorized local path; never commit it, private
analysis, compiler binaries, build outputs or game data.
