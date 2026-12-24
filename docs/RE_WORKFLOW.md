# TH123 reconstruction workflow

Read [AGENTS.md](../AGENTS.md) and the [current handoff](RE_HANDOFF.md) first.
Check both exact ledgers before selecting a target address to avoid duplicates.

1. Inspect the pinned Japanese 1.10a target and establish the complete function
   boundary, including owned switch jump/index tables.
2. Write natural VC8 C++ with verified layouts and calling conventions. Compile
   early with `scripts/compile-unit.sh`; keep experimental variants in ignored
   state. A real checked-in caller/provider is not an exact match unless it has
   its own verified ledger entry.
3. Compare the full function. Structural probes and per-case length comparisons
   are navigation aids only. Resolve all calls, globals, constants, and internal
   destinations; acceptance requires zero byte differences without masking.
   For large object updates, `scripts/owner-diff.py` shows per-action differences
   and checks literals, bindings, case order and control flow;
   `scripts/owner-sweep.py` tries source rewrites and
   [RE_VC8_NOTES.md](RE_VC8_NOTES.md) lists what has worked.
4. Register an exact candidate in `config/match-units.toml` and `config/matches.csv`.
   Use complete `symbol_suggestions` from a probe as binding leads, independently
   verify them, and run strict affected-unit cold replay.
5. Run `python3 scripts/progress.py` after ledger changes. Update the handoff
   when the recommended resume point changes, and commit a coherent checkpoint
   with a plain message. Keep a candidate worth resuming in `src/`, not only
   under `.analysis/`, and record what was ruled out in the handoff.

```bash
python3 scripts/verify-target.py
scripts/compile-unit.sh src/characters/Example.cpp build/Example.obj
python3 scripts/compare-coff-function.py --list-functions build/Example.obj
python3 scripts/replay-exact-units.py --unit UNIT_NAME
python3 scripts/progress.py
python3 scripts/validate-tracking.py
```

The `Example.cpp` path is illustrative; choose an actual source and unit from the
manifest. Only replay affected units. Do not add assembly, raw machine bytes,
fake ABIs, inert padding, relocation masks, or shortened owners to obtain a match.

Sharing an engine lineage with TH105/TH075 supplies hypotheses, not TH123 facts.
Recover each target's addresses, field offsets, globals, vtables, and callees from
TH123 evidence. Keep unresolved work explicit; see [ORACLES.md](ORACLES.md).
