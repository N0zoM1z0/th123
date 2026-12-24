# TH123 local tools

The target is the Japanese 1.10a executable pinned in `config/target.toml`.
Tool identities and hashes are pinned in `config/tools.lock.toml`.

- Compiler: VC8 SP1, `14.00.50727.762`, via `scripts/compile-unit.sh`.
- Default profile: `/O2 /GS- /GR /EHsc /MT`.
- Compiler runtime: TH123's own `.tools/wine-msvc8` Wine prefix, serialized by
  `.tools/heavy-tool.lock`.
- Analyzer: local headless Ghidra 12.1.3 and JDK 21, via `scripts/ghidra.py`,
  using `ghidra-project/` and `.analysis/ghidra/`.

```bash
python3 scripts/bootstrap-local-tools.py
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/ghidra.py decompile .analysis/selected-function.c 0x004D5200
```

Verify the target and tools on bootstrap or tool changes. This workspace's
`.tools/msvc80-sp1` and `.tools/ghidra` are symlinks to pinned tool binaries;
when transferring to a different machine, provision the targets or bootstrap
local copies rather than copying dangling links. The Wine prefix and analyzer
project must still be TH123's own. Run captures in separate ignored runtime
state, never in the compiler prefix.

`compile-unit.sh SOURCE OUTPUT.obj [MSVC_FLAG...]` takes positional paths.
Passing any flags replaces the entire default profile. It serialises on the
heavy-tool lock and pins one CPU. For example:

```bash
scripts/compile-unit.sh src/characters/ReimuObjectUpdate.cpp build/probes/Reimu.obj
```

Set `TH123_EXTRA_INCLUDE_DIRS` for a candidate with includes outside `src/`.

`scripts/owner-diff.py` compiles an unfinished object update and compares it with
the target; `OWNER_SRC=path` compiles a private copy of its source instead.
`scripts/owner-sweep.py` tries one rewrite at a time on such copies and never
writes the tracked source. Both need the Python `capstone` package; see
[RE_HANDOFF.md](RE_HANDOFF.md). `.analysis/tools/probecc.py` is a lock-free
variant of the compile wrapper used by the compiler-tracing and case-reduction
scripts; it is not in Git and its results never grant credit.

Python 3.11+ and Git suffice for `scripts/ci.py`, `scripts/validate-tracking.py`,
and progress generation. Native exact checks additionally need the private target,
pinned tools, and Wine. See [RE_ARTIFACTS.md](RE_ARTIFACTS.md) for retained state.

Linked-PE checks also use Python `capstone` and `pefile`. A retained witness
may be rejected if its recorded parser versions or input hashes differ from the
current environment; regenerate it via selected cold replay, not by editing
its receipt. The bounded codec builder records parser versions in its receipt,
pins the additional static CRT,
legacy-name and Kernel32 libraries in `tools.lock.toml`, and hashes all consumed
system header trees. `scripts/build-linked-unit.py --unit NAME` performs a cold
linked build; normal selected replay builds and compares the group together.
The existing COFF compiler recipe/comparator is unchanged. See
[ORACLES.md](ORACLES.md) for the linked mode's explicit limits and regression tests.


The separate file-loading CIL contract uses `/O2 /GL /GS /GR /EHsc /MT`
and real linked context providers. `config/file-loading-inputs.json` pins the
additional VC8 static C++ runtime and native literal witnesses. Existing
`tools.lock.toml`, the ordinary COFF profile and the codec contract are unchanged.
Receipts include this contract, the COFF literal verifier, provider objects and
all consumed tool/header hashes. Run `scripts/test-file-loading-pe.py` against
a local cold build to check its refusal paths; it skips without private artifacts.


The fixed string-iterator CIL contract uses the ordinary `/GS-` linked profile,
real SDK member definitions and normal 131/253/89/88-byte providers. Its additional
C++ runtime/literal lock is `config/string-iterator-inputs.json`. Run
`scripts/test-string-iterators-pe.py` against a local cold build; without private
artifacts it reports a skip. The shared direct-call PE proof retains all existing
refusal rules; no COFF oracle or compiler-profile change is needed.


`StringRowOperations.cpp` uses `/GS` for the actual 97-byte placement-construction
frame. The normal CSV provider within the file-loading graph also uses `/GS`
for that same native constructor/cleanup evidence. When changing this recipe,
select the affected row and file-graph owners from the current manifest. The
file-loading witness now includes script owners and is built once per image
when replaying a selected batch.
