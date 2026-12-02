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
| `.analysis/wip/` | Incomplete sources and current comparison contexts |
| `build/` | Disposable compiler output |

Retain the current WIP source/header, compiler recipe, unresolved byte/instruction
locations, and target evidence needed to continue. Record useful conclusions in
the handoff before removing historical duplicate experiments. Decompiler output
is evidence, not reconstruction source, and must remain uncommitted.

The public `resources/title-screen.png` is an explicitly requested runtime
screenshot; `resources/progress.svg` is generated from the ledgers. Neither file
contains the executable or the original game data archives. Capture provenance
is documented in [resources/README.md](../resources/README.md).
