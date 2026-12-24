# TH123 reconstruction handoff

Updated 2026-12-24. The target is the original Japanese TH123 1.10a.
[PROGRESS.md](PROGRESS.md) records **1,903 exact owners**, **1,437,815 callable
bytes** and **1,483,714 owned bytes** with switch tables, which is **31.65% of
`.text`** by callable bytes. There is no whole-product link and no 100% match.

## Before changing code

1. Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and, before
   working on a large owner, [RE_VC8_NOTES.md](RE_VC8_NOTES.md).
2. Check `config/matches.csv` by **target address** before starting anything.
   The ledgers override notes and the unreviewed boundaries in
   `config/functions.csv`.

Standing instructions from the project owner:

- The goal is 100% byte-exact reconstruction. Take the largest and hardest
  functions first, one at a time, with their small related functions. Do not
  pick easy small ones instead.
- Commit often. Messages are plain and descriptive: no model prefix, no model
  name, no trailers.
- Replay only the units a change affects. Never run `--all` routinely.
- The machine is shared with other reconstruction projects. Watch CPU and
  memory, run one compile job at a time, and leave other processes alone. It has
  run out of memory with other projects' browsers and analyzers running.

## Unfinished object updates

Seven object updates have every native action ported and none is registered in
the ledgers. For all seven, `--check` reports no wrong literal or binding and the
right case order. Figures are from `owner-diff.py` on 2026-12-24.

| Owner | Native callable / payload | Emits | Differing instructions |
| --- | --- | ---: | --- |
| **Chirno** `006FDFF0` | 80,537 / 82,144 | 82,160 | **26**: 856 (8), 815 (5), 812 (4), 990 (3), 810, 851, 989 (2 each) |
| **Reimu** `004B1070` | 39,397 / 40,128 | 40,144 | 32: 815 (26), 910 (5), 817 (1) |
| **Udonge** `00636360` | 44,079 / 44,969 | 45,093 | 35: 849 (31), 827, 852 (2 each) |
| **Sakuya** `00501BE0` | 45,090 / 45,800 | 45,820 | 72 over 14 actions, largest 815 (26) |
| **Alice** `00527280` | 87,760 / 89,084 | 89,144 | 81: 852 (26), 849 (24), 858 (15), 900 (8), 940 (4), 831 (3), 805 (1) |
| **Patchouli** `00558DF0` | 63,436 / 64,496 | 64,340 | 122: 801 (56), the rest 8 or fewer per action |
| **Utsuho** `007BA1F0` | 83,809 / 85,296 | 85,432 | 161: 802 (40), 821 (36), 862 (11), the rest 9 or fewer |

Sources are `src/characters/<Name>ObjectUpdate.{cpp,hpp}`.

### Comparing one

```bash
python3 scripts/owner-diff.py chirno             # differing instructions per action
python3 scripts/owner-diff.py chirno --lines     # every hunk with its source line
python3 scripts/owner-diff.py chirno 856 8       # hunks of one action
python3 scripts/owner-diff.py chirno --check     # literal values, bindings, case order
python3 scripts/owner-diff.py chirno --flow      # lockstep control-flow walk
python3 scripts/owner-sweep.py chirno exits      # also arms, chains, assign
```

Run `--check` and `--flow` before blaming the compiler: the instruction diff
normalises relocated operands and branch targets and can hide a wrong constant,
callee or jump. In `--flow`, confirm the walked pair count is in the thousands.
To add an owner, extend the `OWNERS` table in `owner-diff.py`.

`owner-diff.py` normalises stack offsets too. When it reports 0, register the
unit and let `replay-exact-units.py` decide.

### Notes per owner

- **Chirno** (closest; finish it first). All remaining items look like compiler
  choices. 856: native loads `related_39c->scale_y_120` before `params_35c[1]`
  in the y offset (local and accessor spellings made it worse). 815: one extra
  copy of the case 2 fade tail stays unmerged because a `movsx` uses EDX where
  native uses EAX. 812: native reloads `owner_398` once; forcing that costs about
  70 elsewhere. 990: ours keeps the constant 1 in EBX. 810, 851, 989: operand
  order of one add or multiply. A full `assign` sweep found nothing.
- **Utsuho.** About 38 of the 161 are one thing: native computes
  `scale_x_11c + field_378` loading `+11c` first, at every site. Observed: it
  flips with the number of fields first referenced between the first write of
  `scale_x_11c` (action 800 stage 0) and the first read of `field_378` (action
  800 stage 2). A self-store of one of them flips it (a probe, never commit it).
  No natural source for it has been found. Other items: in 802 and 821 the other
  copy of a shared tail survives; 855/862 load `field_12c`/`field_37c` in the
  other order; 862 native holds the constant 20 in ECX across two tests; 860,
  811, 910 load order in one scale statement; 860 tests `hit_stop_196` once more
  than native; 850 one branch placement; 826, 857, 920 are alignment padding.
- **Patchouli.** Mostly x87 order of `rotation_12c` against `field_378`; native
  has **both** orders in different actions and ours is `field_378` first
  everywhere. 801 (56) is still the largest, and the emitted function is 156
  bytes shorter than native, so something native duplicates is merged in ours.
  This is the least exhausted of the older five.
- **Reimu.** 815 keeps zero in `ebx` where native tests and stores immediates.
  It only happens once other actions compile alongside it
  (`.analysis/reimu/h815.py`, `bisect815.py`); about 150 spellings did not move
  it. One 910 heading add loads `field_378` before `params_35c[0]`. 817 is loop
  alignment that follows from the sizes.
- **Udonge.** 849 (melee endings, `63C3A4`-`63C50F`) is the only real
  difference: native shares one "owner hit stop is zero, advance or retire" tail
  after cases 1/2 and lets case 7 jump into the 5/6 fade block. Thousands of
  source mutations did not reproduce it. A new attempt needs a new idea, such as
  which pre-merge `c2.dll` pass orders the join blocks.
  `.analysis/udonge/mini.py` compiles case 849 alone.
- **Sakuya.** (1) Paired wall-bounce checks emit `fld vx; fmulp` where native
  has `fmul [vx]` (803, 811, 816, 849, 856, 858, 860, 900); it depends on the
  size of the whole function, not on the spelling. (2) 815 loads 0.0 and 1.0 in
  the opposite order. (3) `rotation_12c + params[1]` add order (859, 862, 901).
  (4) 823 cases 5 and 9 are identical in native, but VC8 merges them when written
  identically.
- **Alice.** Compiler allocation only: x87 0.0f/5.0f order at one 852 join,
  constants 2/9 not hoisted at the 858 switch, zero-register placement in 831,
  register swaps in 849/900/805. Vetoing one `UndoRegCandidate` call in `c2.dll`
  for almost any 0.0f load fixes all of 852
  (`.analysis/tools/veto_undo.gdb.py`), so one more counted 0.0f reference in
  source would do it. About 500 mutations did not find one.

Also open: **Meirin object action entry** `00738F70` (10,566 / 10,936),
`src/characters/MeirinObjectActionEntry.cpp`. Frame `0x18` versus native
`0x14`, x87 lifetimes and shared-tail layout remain.

## Untouched large targets

Object updates with no source: Sanae `0074F190` (71,594), Suwako `007876D0`
(70,611), Namazu `007EE460` (37,054), Meirin `007304D0` (34,486) and Aya
`006800F0` (22,930). Fighter action states (`F+28`) are the largest group: of 21
only Yukari is exact, the biggest being Suwako `00765AB0` (114,444). Sizes are
callable bytes from the inventory. The full roster is in
[RE_REFERENCE.md](RE_REFERENCE.md).

Porting method:

- Characters new in TH123 (Sanae, Suwako, Namazu, Meirin, and earlier Chirno and
  Utsuho) have no TH105 source. Work from annotated native disassembly:
  `.analysis/tools/ann.py LO HI`, then `compact.py LISTING LO HI`.
- Returning characters can be drafted from TH105
  (`.analysis/tools/draft_from_th105_example.py`), then each differing action
  rewritten from the native listing. Trust native whenever they disagree.
- Port every action first, then run `--check` and `--flow`, then tail and
  operand-order work. Never point a generator at a hand-edited file in `src/`.

## Lost candidates: do not look for them

Earlier handoffs pointed to private sources under `.analysis/` that are no
longer on disk and were never in Git. Treat these owners as unported:

- Aya object update `006800F0` (last reported 141 unequal bytes; the obstacle
  was an extra constant-5 register load where native uses immediates).
- Komachi fighter action state `006448B0`, Suika fighter action state
  `005EE620`, and the other TH105-based `F+28` ports except exact Yukari.
- Probes and notes for the select/design loaders, balloon render, timeline
  loader and score load.

The old `.analysis/ghidra/` exports, `rtti-vtables.json` and `accepted.json`
evidence files cited by historical notes are also gone. Exact units are not
affected: each rebuilds from `src/` and the ledgers.

## Other open work

- **Select/design loaders.** `CSelect` constructor `00424280` (5,529 B through
  the `RET` at `00425818`); `CDesignBase::load` `0040B310` (2,666 / 2,696 B),
  context in `src/ui/DesignBaseLoad.cpp`. The actual `design-loader-v1` graph
  matters for private LTCG ABIs. Texture `_Insert_n` `0040CB60` (628 B): native
  inlines `_Ufill` on reallocation but calls it from the spill arm. Texture file
  wrapper `00405030` and allocator `004026A0` are open.
- **Scene render and timeline.** `src/battle/ScenarioBalloonRender.cpp`
  (`0045B0D0`) emits 1,333 B against 1,329. Timeline loader `0045A660`
  (2,098 / 2,232 B) has no source.
- **Score load** `00433330`, complete 1,672 B, not the shorter inventory entry.
- **Script commands** `004056C0` (`clear_commands`), the line parser `00405930`
  and map find.

## Verification and transfer

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/validate-tracking.py
python3 scripts/progress.py --check
python3 scripts/ci.py
```

A plain clone does not carry the game, compiler, analyzer project or
`.analysis/`; see [RE_ARTIFACTS.md](RE_ARTIFACTS.md) for what to transfer.
Linked receipts may be stale when a shared manifest fingerprint or parser
version changes; regenerate them with the registered cold-replay recipe, never
by editing hashes.

Earlier handoff text is in Git history (`git log -p docs/RE_HANDOFF.md`). Its
claims were true at their commit, not necessarily now.
