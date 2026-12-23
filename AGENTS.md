# TH123 reconstruction rules

Reconstruct the original Japanese `resources/th123.exe` v1.10a pinned in
`config/target.toml` (SHA-256 `f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`).
Never modify or commit original game executables/data, decompiler dumps,
analyzer databases, toolchains, Wine prefixes, or scratch builds.

## Workflow and exactness

- Follow the short exact-first loop: inspect target, write natural VC8 C++,
  compile early, compare the complete function (including switch jump/index
  tables and every relocation) with zero byte differences, update ledgers, and
  commit coherent checkpoints.
- Commit messages are plain and descriptive: no model prefix, no trailers.
- For an unfinished large owner, run `python3 scripts/owner-diff.py OWNER --check`
  and `--flow`; instruction diffs alone can hide wrong literals, callees and jumps.
- Only cold-replay affected units (`python3 scripts/replay-exact-units.py --unit NAME ...`).
  Do not run full `--all` cold replay on routine changes unless a shared header,
  compiler profile, or comparator change affects all units.
- Never mask relocations for acceptance, shrink an owner to hide mismatches,
  paste assembly or machine bytes into source, fake ABIs, or insert inert padding.
- Every COFF-defined constant literal (`__real@...`, `__xmm@...`, `??_C@...`) is
  verified byte-for-byte against the resolved PE target by `scripts/compare-coff-function.py`.
- TH105 (`~/coding/codex_ida/th105-reconstruction/th105`) and TH075
  (`~/coding/codex_ida/th075-reconstruction/th075`) are valuable engine/layout
  references (TH123 uses the exact same VC8 build 50727 compiler and Tasofro
  engine lineage as TH105), but every TH123 address, vtable, field offset,
  callee, global, and byte must be independently verified against `th123.exe`.

## Tools and state isolation

- Compiler: pinned VC8 SP1 (`14.00.50727.762`) via `scripts/compile-unit.sh`
  in TH123's own `.tools/wine-msvc8` prefix with `.tools/heavy-tool.lock`.
- Analyzer: local headless Ghidra 12.1.3 via `scripts/ghidra.py` in TH123's own
  `ghidra-project/` and `.analysis/ghidra/`.
- Run `python3 scripts/verify-target.py` and `python3 scripts/verify-toolchain.py`
  on bootstrap or tool changes. Update `docs/PROGRESS.md` via
  `python3 scripts/progress.py` when `config/matches.csv` changes.
