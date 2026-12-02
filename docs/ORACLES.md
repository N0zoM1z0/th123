# TH123 comparison and acceptance

The COFF byte oracle is `scripts/compare-coff-function.py`. It verifies the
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

Replay cold-builds selected COFF or linked-PE units with the pinned compiler and writes local
results and input digests to `.analysis/exact/`. Zero byte differences over the
complete payload are required. A probe's structural match, matching COFF length,
normalized disassembly, or matching subset is not acceptance. Never infer
switch case values from physical block order: resolve the actual dispatch table.

Public CI checks metadata consistency and generated reports without the private
target. It cannot establish byte exactness. Existing ledgers record accepted
local results; a fresh local replay establishes the current selected build.

Exact units do not by themselves establish a linked runnable game. Whole-product
linking, data/resources, runtime behavior, and portability remain separate work.

## Bounded linked-PE acceptance

`scripts/linked_pe.py` and `scripts/compare-linked-function.py` handle the two
memory-codec wrappers whose native aligned frames require actual `/GL /LTCG`.
The COFF comparator and its profiles are unchanged. The linked mode currently
rejects other source contracts, switch payloads, indirect calls/jumps, EH,
unqualified address operands and unaccounted bytes. Extending it requires
explicit new contracts and negative tests.

The cold builder compiles the unmodified, hash-pinned zlib 1.2.3 provider graph
as real COFF, compiles the authored wrapper TU as CIL, and runs the pinned VC8
linker with the pinned static CRT and Kernel32 import library. It uses the same
TH123 Wine prefix and heavy-tool lock. No provider stubs, absolute function
symbols, source alignment tricks or fabricated COFF are used. The output DLL
is inspected without execution; provider/library bytes receive no root credit.

Function ownership comes from the real MAP and matching PE export. The entire
span to the next MAP function, excluding only fewer than 16 trailing CC bytes,
must equal the declared size and close through a fully accounted CFG/RET.
Every external E8 is resolved through its actual named linked provider. Every
in-owner PE HIGHLOW relocation must be an independently verified complete
read-only literal pointer; missing, partial, extra or duplicate relocations are
rejected. Every authored MAP literal is verified, including its terminator.
All relocated function bytes are compared without masks.

The build receipt hashes sources, provider inputs, CIL/COFF objects, DLL, MAP,
scripts, manifest, tools, libraries and system headers. A missing or stale input
invalidates it. Only the selected linked group is rebuilt, once for both roots.

```bash
python3 scripts/replay-exact-units.py --unit encode-score-payload --unit decode-score-payload
python3 scripts/compare-linked-function.py --unit encode-score-payload
python3 scripts/test-linked-pe.py
```

The 16 negative/positive tests use copies of the actual local linked output.
They check altered instructions/callees/literals, missing relocations, read-only
placement, owner shrinking/extension, branch escapes, MAP ambiguity, incomplete
provenance and stale source/dependency records. Without a private cold build,
the test script reports a skip; public metadata CI still needs only Python/Git.
