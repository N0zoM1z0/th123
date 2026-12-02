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
| `.analysis/characterobject-destructor-next/` | Privately matched normal destructor, pending promotion and cold replay |
| `.analysis/title-capture/` | Retained image provenance, scripts and final screenshot evidence |
| `.analysis/handoff-20261202/` | Storage cleanup manifest and retained-input digests |
| `build/probes/` | Retained private candidate objects; other build output is reproducible |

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
