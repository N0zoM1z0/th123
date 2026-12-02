# TH123 comparison and acceptance

The local byte oracle is `scripts/compare-coff-function.py`. It verifies the
private target's pinned identity before comparing a selected COFF function.

An exact unit covers its declared callable extent and complete owned payload,
including switch jump/index tables. The comparator resolves same-section and
external DIR32/REL32 relocations, checks declared bindings, and compares every
resulting byte. COFF-defined `__real@`, `__xmm@`, and `??_C@` literals must match
the resolved PE bytes as well. Extra trailing COMDAT bytes may only be genuine
compiler alignment accepted by the comparator.

`config/match-units.toml` records the compiler recipe, source inputs, symbol,
target address, callable/payload extents, and external bindings. The matching
CSV row and generated progress reports must agree with this manifest.

```bash
python3 scripts/replay-exact-units.py --unit UNIT_NAME
```

Replay cold-builds selected units with the pinned compiler and writes local
results and input digests to `.analysis/exact/`. Zero byte differences over the
complete payload are required. A probe's structural match, matching COFF length,
normalized disassembly, or matching subset is not acceptance. Never infer
switch case values from physical block order: resolve the actual dispatch table.

Public CI checks metadata consistency and generated reports without the private
target. It cannot establish byte exactness. Existing ledgers record accepted
local results; a fresh local replay establishes the current selected build.

Exact units do not by themselves establish a linked runnable game. Whole-product
linking, data/resources, runtime behavior, and portability remain separate work.
