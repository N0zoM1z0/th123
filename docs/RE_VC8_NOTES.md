# Matching large VC8 functions

Observations from the large object updates, built with the pinned VC8 SP1 at
`/O2`. Each closed real differences in the function where it was found. Treat
them as hypotheses elsewhere: only a complete strict replay grants credit.

## Order of work

1. Port every action, then make `owner-diff.py OWNER --check` and `--flow` clean.
2. Fix size differences and frame size (`sub esp`).
3. Fix exits, arm order and shared tails.
4. Settle operand order and register choice last; unrelated edits flip them.
5. After every gain, rerun the cheap sweeps: register rotation and operand order
   shift with each edit.

## Symptom to cause

| Native against ours | Try |
| --- | --- |
| `sub esp` differs | Where `float pkt[3]` is declared. Usually one per stage, reused by every spawn in it. |
| Prologue loads the owner into EDI | One `Owner *owner = owner_398;` at function entry. `owner->` does not reload after calls; `owner_398->` does. Choose per stage. |
| `je` against `jne`, same block placed later | The two arms of the `if`/`else` are the other way round (`arms` sweep). Flipping an inner comparison does nothing. |
| `jae`/`jp` against `je` after `test ah` | The source comparison is negated: `!(y < h)`, not `y >= h`. `0.0f == x` and `x == 0.0f` also place blocks differently. |
| `je; mov [w36c],1; jmp` against a `jne` to a block at the end | `if (c) { word_36c = 1; } else { rest }`, not `{ word_36c = 1; break; } rest`. |
| Later tests jump back to a set block | Separate `if`s, not one `\|\|`. |
| Stage ends in a jump where native has the epilogue, or the reverse | `break;` against `STEP(); FRAME_EXIT();` (`exits` sweep, singles and pairs). This also decides which identical tail survives. |
| Every stage ends the same, ours rotates EAX/ECX/EDX | The shared statement was written once after the inner switch; VC8 duplicates it after allocation. |
| Fade fail path: inline epilogue, ours `jmp` | `if (color_a_113 < 10) RETIRE(); color_a_113 -= 10;` instead of `if/else`. |
| `add edi,0x44; mov eax,[edi]` against `mov eax,[edi+0x44]` | An argument was hoisted into a local; write the expression in the argument list. |
| `fild; fstp; fld; fcomp` in a loop bound | A float counter against an int bound: `if (i < n) do { } while (i < n);`. |
| `add al,al; mov cl,1; sub cl,al` | `1 - 2 * (x > 0.0f)`, not `?:`. |
| `fst [f4]; fstp [f8]` | `y = x = 0;` (`x = y = 0` stores `y` first). |
| `cmp r,[m]` with the constant in a register, or a register swap over a whole action | Check for a **missing statement** and for the signedness of every byte field given a constant (`unsigned char = -1` enregisters 255). |
| `test al,al` against a wider test | The callee returns a byte. |
| Pointer loaded before `fld` | Read it through an inline accessor (`frame_data()->offset_y_9c`). |
| Wrong register pair after that | Narrow a byte-sourced `const int` local to `const char`. |
| Same object reloaded, or not | Cache it in a local only after the state checks that precede it. |

## x87 operand order

For commutative `a + b` and `a * b` on two members, VC8 does not follow the
spelling. In these functions the order followed the order in which the fields are
**first referenced in the whole function**, and every site flips together.

- Only `this` member references counted; globals, calls, constants and unused
  locals did not.
- An inline member's references are numbered when it is expanded. Turning a
  bounds-test macro that held the first read of `y_f0` into a `__forceinline`
  member took Chirno from 76 to 35 differences.
- To diagnose, collect the native order of every field pair, then confirm with a
  temporary `f = f;` probe at the top of the function. Find which early direct
  read should be inside an inline member. Never commit a probe.
- This is an observation. In `c2.dll`, `OptLeftWeightTree` (`10BB64B0`) weights
  were equal in flipped and unflipped builds, so the choice is made later.

Where the spelling does matter:

- `a += b` loading the wrong side: `{ float s = a; a = s + b; }`, or a reference
  `float &h = x; h += y;`.
- Product chains group as written: `(p * q) * facing` and `p * facing * q` differ
  (`chains` sweep). Redundant parentheses are not neutral in huge functions.
- A late single residual can depend on the parity of earlier statements:
  rewriting one `x += a * b` as `x = x + (a * b)` closed Youmu, two cancelled
  (`assign` sweep).
- An int term in a local fixes an `fiadd`/`fsub` chain order.
- `fld b; fld a; fcompp` wants the comparison spelled from the other side.
- `fild; fmul 8.0; fadd [f]` against `fld [f]; fild; ...`: cast the int with
  `static_cast<float>` before the multiply.

## Tail merging in `c2.dll`

`10B2CCF0` walks tuples in code order (up to 16 rounds); at each label `10B306C0`
compares referrers pairwise in list order. A match needs more than 20 bytes of
common suffix, counting the final `jmp`; a jump that already absorbed a long
match keeps a bonus, so later short matches succeed. Referrer order follows
source order of the exits, so how one case exits changes which tail wins
elsewhere with identical bytes. Cases are laid out in source order: sort them by
native address first.

## Tracing the compiler

`.analysis/tools/gdbcl.py SRC OBJ SCRIPT` runs one compile under gdb with a
private, trap-patched copy of the pinned `bin` directory. Copy
`.tools/msvc80-sp1/bin` to the directory below and set one byte of its `c2.dll`
to `0xCC`. The scripts restore the byte in memory. These copies are not kept.

| Copy (`TRACE_DIR`) | File offset (original byte) | Script | Shows |
| --- | --- | --- | --- |
| `build/traced/bin` | `0x306C0` (`0x83`) | `trace_merge.gdb.py` | tail-merge decisions |
| `build/traced_ra/bin` | `0x588E0` (`0x83`) | `veto_undo.gdb.py` | register-candidate undo |
| `build/traced_fold/bin` | `0xCF40` (`0x83`) | `trace_color.gdb.py` | register coloring candidates |
| `build/traced_w/bin` | `0xB64B0` (`0x55`) | `trace_weight.gdb.py` | commutative operand weights |

`build/c2ghidra/` holds `c2.pdb`, its symbol list and a Ghidra project of
`c2.dll`; `.analysis/tools/c2dec.sh OUT LO HI` decompiles a range and
`build/c2ghidra/names.py` applies the symbol names. Integer constants are
function-wide register candidates per (type, value), so zero uses in one action
can move `xor ebx,ebx` into another. `.analysis/tools/ddcase.py` finds the
smallest set of other actions that reproduces an effect, and `ov.py` scores
source variants of one owner.
