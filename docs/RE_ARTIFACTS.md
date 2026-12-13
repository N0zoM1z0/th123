# TH123 private artifacts

Keep private inputs and analysis outside Git. The ignore rules cover targets,
game data, downloaded tools, Wine prefixes, databases, and native build artifacts.

| Path | Purpose |
| --- | --- |
| `resources/th123.exe` | Pinned Japanese 1.10a target; supply your own copy |
| `.tools/` | Locked local tools, compiler Wine prefix, and heavy-tool lock |
| `ghidra-project/` | TH123-only analyzer database |
| `.analysis/ghidra/` | Analyzer exports and logs |
| `.analysis/exact/` | Local cold-replay results, digests, and compile logs |
| `.analysis/wip/` | Older parked sources; use the handoff for the active revision |
| `.analysis/*-object-next/` | Active large candidates, `CURRENT` indexes and complete comparison evidence |
| `.analysis/characterobject-destructor-next/` | Accepted 145-byte normal destructor and associated EH proof |
| `.analysis/string-row-allocation-next/` | Evidence for five **accepted** SDK allocation / `bad_alloc` owners (`accepted-closure.json`) |
| `.analysis/tenshi-817-register-next/` | Completed compiler-field observations and unchanged-output evidence |
| `.analysis/title-capture/` | Retained image provenance, scripts and final screenshot evidence |
| `.analysis/handoff-20261202/` | Earlier cleanup manifest and historical input digests |
| `.analysis/handoff-20261203/` | Earlier cleanup manifest and historical input digests |
| `.analysis/handoff-20261203-agent-transfer/` | Historical deletion plan, protected hashes and Git packing audit |
| `.analysis/handoff-20261213/` | Current cleanup manifest, duplicate restore map and read-only comparison results |
| `build/probes/` | Retained private candidate objects and linked witnesses; source recipes live under `.analysis/` |
| `build/assets/` and other subsystem directories | Current accepted objects, linked artifacts and receipts |

Retain the current WIP source/header, compiler recipe, unresolved byte/instruction
locations, and target evidence needed to continue. Record useful conclusions in
the handoff before removing historical duplicate experiments. Decompiler output
is evidence, not reconstruction source, and must remain uncommitted.

The public `resources/title-screen.png` is an explicitly requested runtime
screenshot; `resources/progress.svg` is generated from the ledgers. Neither file
contains the executable or the original game data archives. Capture provenance
is documented in [resources/README.md](../resources/README.md).

## Storage cleanup, 2026-12-02

The handoff cleanup reclaimed **1,872,855,040 allocated bytes (about 1.74 GiB)**.
Local repository usage fell from about 2.60 GiB to 0.85 GiB at the cleanup point;
future builds and analysis will change those totals.

- Removed the disposable extracted title-capture game copy and runtime Wine
  prefix after confirming that no process used them and the original archive
  still existed. The pinned target, public image, capture provenance, scripts,
  final client image, full-screen image and window evidence were retained.
- Removed intermediate screenshots, accepted build outputs outside
  `build/probes/`, and Python bytecode caches in scripts/analysis.
- Losslessly compressed 46 historical `*.owner-audit.json` reports in the
  Patchouli, Tenshi and Sakuya investigation directories as adjacent `.json.gz`
  files. All current candidate reports, the Patchouli frozen baseline and
  reports referenced by the current digest indexes remain uncompressed.

The compiler prefix, tool symlinks, Ghidra database/exports, authored WIP sources,
headers, recipes, strict results, debug traces, cold-replay provenance and all
probe objects were retained. Before/after hashes checked 613 retained source,
configuration and candidate inputs. No accepted code or ledger changed.

Historical scripts may still name the uncompressed report. Restore that specific
file before using it, for example:

```bash
gzip -dk .analysis/patchouli-object-next/pass0.owner-audit.json.gz
```

The private `storage-cleanup.json` records every removed path and compressed
report, original byte sizes and SHA-256 hashes. `retained-inputs.json` records
the retained inputs. A fresh GitHub clone contains neither this private state
nor the incomplete candidates; transfer the workspace separately when needed.

## Handoff cleanup, 2026-12-03

At that historical transfer point, no accepted source, shared header, recipe,
ledger or comparator changed. The allocation source parked in
`.analysis/string-row-allocation-next/work/` was later promoted and replayed;
see `src/assets/StringRowAllocation.cpp` and the current ledger.

The cleanup reclaimed **45,047,808 allocated bytes (42.96 MiB)** from individual
items. `.analysis/` plus `build/` decreased by 44,896,256 bytes at measurement;
the directory measure excludes `scripts/` caches and precedes the final
manifest write.

- Removed 147 reproducible scratch native outputs and five Python cache
  directories. No receipt/JSON-referenced output was selected for deletion.
  The 147 include two explicitly identified duplicate allocation/observation
  objects removed after retaining canonical objects and comparison evidence.
- Losslessly compressed 52 completed compiler captures and historical candidate
  disassemblies. Each archive was decompressed and compared before removing its
  original path. Current/frozen owner audits, native evidence, source/header
  pairs, recipes, strict results and directly readable summary indexes remain.
- Verified 3,093 retained inputs by size/SHA-256 both before and after cleanup,
  including the pinned target, accepted sources and candidate objects. Tools,
  compiler Wine prefix, game data, Ghidra database/exports and current accepted
  COFF/DLL/MAP/receipts were preserved.

Private records: `.analysis/handoff-20261203/storage-cleanup.json` lists each
removed/compressed path and original/archive hashes; `retained-inputs.json`
records the protected inputs. `cleanup-plan.json` is the reviewed selection,
not a reusable blanket deletion command. Do not rerun the one-shot cleanup
script against a later tree. The previous handoff is retained in Git and as a
private compressed snapshot.

Historical compiler readers may still name the old uncompressed trace or
disassembly. Restore only the needed file, preserving its archive:

```bash
gzip -dk .analysis/patchouli-tail-observe-next/allnodes.json.gz
# .asm.gz and .jsonl.gz use the same command.
```

No new cold replay was run for this documentation/artifact cleanup. Target,
toolchain, ledger, generated progress and basic CI checks pass. The latest nine
accepted owners recompare exactly in their retained artifacts; the read-only
results are in `.analysis/handoff-20261203/verification.json`. Current
comparison artifacts remain available for inspection; a future
code change still requires only its new/affected cold replay. The largest local
state is the retained compiler Wine prefix, not disposable experiment output.

## Agent transfer cleanup after `fe7de71`

Removed 108 rebuildable artifacts from explicitly rejected or superseded
`build/probes/select/` experiments and 16 Python bytecode files: **12.65 MiB**
of allocated files. The gauge, rectangle, palette and script comparison logs
and their source/build recipes were retained. All 9,286 protected files
checked against before/after digests were unchanged, including the original
target, authored source, current probes, accepted build outputs and receipts.
The compiler prefix/toolchain and Ghidra projects/exports were left in place.

Packed the local Git object store without pruning (`git repack -a -d -k`),
reclaiming another **45.30 MiB** at measurement. All 3,258 pre-cleanup object IDs
and refs compared equal; `git fsck --full --no-progress` passed. Combined
savings were about **57.95 MiB** before writing the handoff manifests/commit.

The manifest for that cleanup is
`.analysis/handoff-20261203-agent-transfer/storage-cleanup.json`. Its
`retained-inputs.json` is a pre-documentation snapshot, not a verifier receipt.
Do not rerun the one-shot cleanup against a later checkout. Future cleanups
should keep the best witness, the recipe and rejected-control logs; do not
use a blanket `git clean -xfd` on this repository.

Target and toolchain verification, ledger/progress checks, and basic CI passed.
Five retained artifact units were re-compared read-only (lock guard, release,
binder, design cleanup and rectangle constructor); all were exact. No full
or scoped cold rebuild was needed for the handoff-only documentation edits.

## Handoff cleanup at `b3d3902` (2026-12-13)

Reclaimed **37,883,904 allocated bytes (36.13 MiB)** before writing the cleanup
manifests. The cleanup was limited to ignored, reproducible diagnostics and
caches:

- Removed 77 byte-identical copies of Marisa's generated
  `candidate.relocated.bin`. Each had a retained identical representative;
  complete comparison summaries, COFF objects, recipes and source variants
  remain in place. These images are compiler comparison outputs, not the
  target executable or analyzer dumps.
- Losslessly compressed 42 historical Tenshi compiler-side owner reports and
  candidate disassemblies. Verified decompressed bytes before deleting each
  uncompressed copy. Tracked/active and frozen reference witnesses, strict
  results, native disassembly, decompiler evidence, and the COFF objects
  were kept.
- Deleted 32 Python bytecode cache files with retained source. Before/after
  hashes matched for 18,859 untouched files across analysis, build, Ghidra,
  resources, scripts, source and config. The compiler/toolchain and Wine prefix
  were not changed. No scratch build, original asset, decompiler dump, or
  analyzer database was deleted.

For a private transfer, keep the sources, headers, build recipes, raw native
boundary evidence and strict results named in [RE_HANDOFF.md](RE_HANDOFF.md).
Keep `build/` witnesses required by an active private recipe; a registered
exact unit can be rebuilt locally with selected replay. A clone alone does not
include `.analysis/`, the game, the compiler or its Wine prefix. Preserve the
handoff manifest if transferring compressed or deduplicated private files.

Restore a historical Tenshi report only if needed:

```bash
gzip -dk .analysis/tenshi-object-next/orbit-level-promoted.owner-audit.json.gz
```

For a removed Marisa image, look up the original `path` in
`.analysis/handoff-20261213/storage-cleanup.json` and copy its `retained` path
back to it. The manifest records the original size and SHA-256 for verification.
The deletion plan is a historical record, not a reusable cleanup command.
No cold rebuild ran; `artifact-recompare.json` distinguishes the retained COFF
checks from the linked receipts that need regeneration.
