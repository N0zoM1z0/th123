# TH123 reconstruction handoff

Updated 2026-12-23. The target is the original Japanese TH123 1.10a.
[PROGRESS.md](PROGRESS.md) records **1,902 exact owners**, **1,437,582 callable
bytes** and **1,483,481 owned bytes** with switch tables, which is **31.65% of
`.text`** by callable bytes. There is no whole-product link and no 100% match.

## Before changing code

1. Read [AGENTS.md](../AGENTS.md) and [RE_WORKFLOW.md](RE_WORKFLOW.md).
2. Check `config/matches.csv` by **target address** before starting anything.
   The ledgers override notes and the unreviewed boundaries in
   `config/functions.csv`.
3. Commit messages are plain and descriptive: no model prefix, no trailers.
4. Replay only the units your change affects. Never run `--all` routinely.
5. Other reconstruction projects may be compiling on the same machine. Watch
   CPU and memory and leave their processes alone.

The project owner's standing priority is the largest and hardest functions,
one at a time, with their small related functions, rather than easy small ones.

## Comparing a large owner

`scripts/owner-diff.py` covers the five unfinished object updates:

```bash
python3 scripts/owner-diff.py reimu             # differing instructions per action
python3 scripts/owner-diff.py reimu 815 8       # hunks of one action, with source lines
python3 scripts/owner-diff.py reimu --check     # literal values, symbol bindings, case order
python3 scripts/owner-diff.py reimu --flow      # lockstep control-flow walk
```

Run `--check` and `--flow` before blaming the compiler. The per-action diff
normalises relocated operands and branch targets, so it can hide a wrong
constant, callee or jump. On 2026-12-23 these checks found a `0.1f` that should
have been `0.2f` (Reimu), a `3.0` that should have been `1.5` (Patchouli), and
`default:` cases calling `advance_frame()` where native calls
`update_default_action()` (Reimu and Patchouli). To add an owner, extend the
`OWNERS` table in the script.

## Unfinished object updates

All five have every native action ported, none is registered in the ledgers,
and `--check` reports no wrong literal or binding and the right case order.
Figures are from `owner-diff.py` on 2026-12-23. Ordered by how few differences
remain.

| Owner | Native callable / payload | Emits | Differing instructions |
| --- | --- | ---: | --- |
| **Reimu** `004B1070` | 39,397 / 40,128 | 40,144 | 32: 815 (26), 910 (5), 817 (1) |
| **Udonge** `00636360` | 44,079 / 44,969 | 45,081 | 36: 849 (31), 900 (2), 852/910/920 (1 each) |
| **Sakuya** `00501BE0` | 45,090 / 45,800 | 45,820 | 72 over 14 actions, largest 815 (26) |
| **Alice** `00527280` | 87,760 / 89,084 | 89,144 | 81: 852 (26), 849 (24), 858 (15), 900 (8), 940 (4), 831 (3), 805 (1) |
| **Patchouli** `00558DF0` | 63,436 / 64,496 | 64,528 | 140: 801 (73), the rest 8 or fewer per action |

Sources are `src/characters/<Name>ObjectUpdate.{cpp,hpp}`.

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
  has `fmul [vx]` (803, 811, 816, 849, 856, 858, 860, 900); an `else` or early
  `return` between them gives `fmul` but changes the flow. (2) 815 loads 0.0 and
  1.0 in the opposite order. (3) `rotation_12c + params[1]` add order
  (859, 862, 901). (4) 823 cases 5 and 9 are identical in native, but VC8 merges
  them when written identically.
- **Alice.** Compiler allocation only: x87 0.0f/5.0f order at one 852 join,
  constants 2/9 not hoisted at the 858 switch, zero-register placement in 831,
  register swaps in 849/900/805. Vetoing one `UndoRegCandidate` call in `c2.dll`
  for almost any 0.0f load fixes all of 852
  (`.analysis/tools/veto_undo.gdb.py`), so one more counted 0.0f reference in
  source would do it. About 500 mutations did not find one.
- **Patchouli.** x87 operand order of `rotation_12c += field_378` differs by
  region, and 801 state 0 loads facing into EAX instead of ECX, so other states
  cannot share its movement tail. The newer spelling levers below have only
  been tried on a few lines here; a greedy search
  (`.analysis/tools/greedy.py .analysis/patchouli/casecmp.py`) was stopped early
  after improving one line. This is the least exhausted of the five.

Also open: **Meirin object action entry** `00738F70` (10,566 / 10,936),
`src/characters/MeirinObjectActionEntry.cpp`. Frame `0x18` versus native
`0x14`, x87 lifetimes and shared-tail layout remain.

## Lost candidates: do not look for them

Earlier handoffs pointed to private sources under `.analysis/` that are no
longer on disk and were never in Git. Treat these owners as unported:

- Aya object update `006800F0` (last reported 141 unequal bytes; the obstacle
  was an extra constant-5 register load where native uses immediates).
- Komachi fighter action state `006448B0`, Suika fighter action state
  `005EE620`, and the other TH105-based `F+28` ports except exact Yukari.
- Probes and notes for the select/design loaders, balloon render, timeline
  loader and score load.

`.analysis/ghidra/` exports, `rtti-vtables.json` and the old `accepted.json`
evidence files cited by historical notes are also gone. Exact units are not
affected: each rebuilds from `src/` and the ledgers.

## Untouched large targets

Object updates with no source: Utsuho `007BA1F0` (83,809), Chirno `006FDFF0`
(80,537), Sanae `0074F190` (71,594), Suwako `007876D0` (70,611), Namazu
`007EE460` (37,054), Meirin `007304D0` (34,486), and Aya as above. Fighter action states (`F+28`) are the largest group: of 21 only
Yukari is exact, the biggest being Suwako `00765AB0` (114,444). Sizes are
callable bytes from the inventory. The full roster is in
[RE_REFERENCE.md](RE_REFERENCE.md).

A method that worked for Patchouli, Sakuya and Reimu: draft from the TH105
source (`.analysis/tools/draft_from_th105_example.py`), rewrite each differing
action from the annotated native disassembly (`.analysis/reimu/ann.py`), then
run `--check` and `--flow`. New v1.10a-only actions written from native often
match on the first compile; trust native over TH105 whenever they disagree.
Never point a draft generator at a file in `src/` that has been edited by hand.

## Levers that have closed VC8 differences

- **Case order.** VC8 lays blocks out in source order. Sorting Reimu's cases by
  native address took it from 1,353 differing lines to 91.
- **Tail merges.** Whether a case ends in its own `return` or `break`s to shared
  code decides which identical tail survives. Search pairs of flips
  (`.analysis/tools/pairs_search_example.py`), or trace `c2.dll` (below).
  Adjacent retire tests written as one `||` or as two `if`s also differ.
- **x87 operand order.** Try `{float &h = x; h += y;}`, `{float s = a; a = s + b;}`,
  parentheses around a product, or an int term in a local. The winning form can
  flip after unrelated edits, so settle it last.
- **Comparison direction.** `> N` against `>= N+1`, and `0.0f == x` against
  `x == 0.0f`, change branches and block placement.
- **Allocation.** An inline accessor changes load order; narrowing a
  byte-sourced `const int` to `const char` can restore a register swap. A whole
  register swap across a large action has also turned out to be a **missing
  statement**, so read the native stores first.
- **Return types** show in the test (`test al,al` needs a byte return).
- **Byte field signedness.** In the Youmu update an `unsigned char` stored with
  `-1` made VC8 keep 255 in `bl`, which swapped the registers holding 0 and 1
  across a 7.5 KB action (132 differing instructions). Check the signedness of
  every byte field that is given a constant.
- **A late operand-order residual is a parity effect.** The last two Youmu
  instructions (`fld` of the two sides of one `+=`) flipped with the count of
  earlier statements: writing one earlier `x_ec += a * b` as
  `x_ec = x_ec + (a * b)` closed it, while two such rewrites cancelled. Try the
  compound and long forms one at a time (`.analysis/youmu/r29.py`).

## Tracing the compiler

`.analysis/tools/gdbcl.py SRC OBJ SCRIPT` runs one compile under gdb with a
private, trap-patched copy of the pinned `bin` directory. The copies were removed
to save space; recreate them by copying `.tools/msvc80-sp1/bin` and changing one
byte of `c2.dll` from `0x83` to `0xCC`:

| Copy | File offset | Script | Purpose |
| --- | --- | --- | --- |
| `build/traced/bin` | `0x306C0` | `trace_merge.gdb.py` | tail-merge decisions |
| `build/traced_ra/bin` | `0x588E0` | `veto_undo.gdb.py` | register-candidate undo (`TRACE_DIR=build/traced_ra`) |

A Ghidra project of `c2.dll` is kept in `build/c2ghidra/`
(`.analysis/tools/c2dec.sh`). In the tail merger, `10B2CCF0` walks tuples and
`10B306C0` compares referrers; a match needs more than 20 bytes of common suffix.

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
- **Script commands** `004056C0` (`clear_commands`), the line parser and map find.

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
