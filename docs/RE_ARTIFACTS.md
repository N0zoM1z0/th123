# TH123 private artifacts

Keep private inputs and analysis outside Git. The ignore rules cover targets,
game data, downloaded tools, Wine prefixes, databases, and native build artifacts.

## What is on disk (2026-12-24)

| Path | Purpose | Safe to delete? |
| --- | --- | --- |
| `resources/th123.exe` | Pinned Japanese 1.10a target; supply your own copy | No |
| `.tools/wine-msvc8/` | Compiler Wine prefix, about 715 MB | No (rebuildable by bootstrap) |
| `.tools/msvc80-sp1`, `ghidra`, `jdk` | **Symlinks** into the TH105 repository and a shared tool directory | No; deleting the targets breaks this repo |
| `ghidra-project/` | TH123 analyzer database, about 85 MB | No |
| `.analysis/tools/` | Exploratory compile, search and compiler-tracing scripts | No; not in Git |
| `.analysis/<owner>/` | Annotated native listings and per-owner helpers | No; not in Git |
| `.analysis/exact/` | Cold-replay results and compile logs | Yes, replay rewrites them |
| `build/c2ghidra/` | `c2.pdb`, symbols and Ghidra project of `c2.dll`, about 53 MB | Rebuildable, but slow |
| Other `build/` output | Candidate objects, sweep copies, receipts, trap-patched compiler copies | Yes; recompile or replay |

`.analysis/` holds work that exists nowhere else. An earlier cleanup removed
candidate sources from it, and several owners had to be written off (see
[RE_HANDOFF.md](RE_HANDOFF.md)). Put a source candidate worth keeping in `src/`
and commit it, even when it is not exact; only `config/matches.csv` grants
credit.

`owner-diff.py`, `owner-sweep.py` and most search scripts write under `build/`,
which grows by hundreds of megabytes. Delete everything there except
`build/c2ghidra/` when no search is running.

Do not use `git clean -xfd` on this repository: it would remove the target,
toolchain, analyzer database and `.analysis/`. Delete specific paths after
checking that no process is using them. Decompiler output is evidence, not
reconstruction source, and must remain uncommitted.

To transfer the workspace, copy `.analysis/` and `ghidra-project/` along with
the repository, and provision the target and tools on the other machine
(`scripts/bootstrap-local-tools.py`); do not copy the symlinks as they are.

The public `resources/title-screen.png` is an explicitly requested runtime
screenshot; `resources/progress.svg` is generated from the ledgers. Neither file
contains the executable or the original game data archives. Capture provenance
is documented in [resources/README.md](../resources/README.md).

## Storage cleanup, 2026-12-24

About 460 MB of `build/` output was removed (variant searches, sweep copies,
`owner-diff` objects and listings, trap-patched compiler copies, scratch
objects) and the Wine prefix's temporary directory was emptied. `build/c2ghidra/`,
`.analysis/`, the toolchain, target and analyzer database were kept. Older
cleanup records are in Git history.
