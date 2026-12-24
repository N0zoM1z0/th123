# 東方非想天則 ～ 超弩級ギニョルの謎を追え

Agent workflow: follow [AGENTS.md](AGENTS.md), then read the current
[reconstruction handoff](docs/RE_HANDOFF.md). Run exact checks for affected units.

<p align="center">
  <img src="resources/title-screen.png" width="640"
       alt="Original Japanese TH123 1.10a title screen captured under Wine">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH123 reconstruction progress">
</p>

Byte-exact C++ reconstruction of the original Japanese **Touhou Hisoutensoku
(TH12.3), version 1.10a**, using pinned VC8 SP1 (`14.00.50727.762`). Complete
function checks include switch tables, every relocation, and constant literals.
The repository layout and progress presentation follow
[th10](https://github.com/N0zoM1z0/th10).

## Exact target

Supply your own copy at the ignored path `resources/th123.exe`.

| Property | Required value |
| --- | --- |
| Version | original Japanese 1.10a (`th123_110a`) |
| Size | `4,816,896` bytes |
| SHA-256 | `f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e` |
| MD5 | `df35d1fbc7b583317adabe8cd9f53b2e` |
| Image base | `0x00400000` |
| Entry point | `0x008218B2` |
| Compiler | VC8 SP1 (`14.00.50727.762`), linker `8.0` |

Original executables, game data, analyzer projects, decompiler output, downloaded
tools, Wine prefixes, and scratch builds remain private and are never committed.
The documented title-screen capture is the only published game image.

## Current status

[PROGRESS.md](docs/PROGRESS.md) is generated from the ledgers and is the count
authority. The SVG shows exact callable bytes relative to the whole `.text`
section and exact functions relative to the Ghidra candidate inventory. These
measures include library code and unreviewed candidate boundaries; they do not
establish authored-only coverage or a runnable reconstructed product.

`src/` contains accepted functions, real comparison context, and some complete
but nonexact candidates. Only `config/matches.csv` grants exact credit. Headers
may be partial views for specific functions; check the registered scope before
reusing a layout. Analysis evidence and unpromoted private experiments do not
come with a clone. See [RE_HANDOFF.md](docs/RE_HANDOFF.md) for the active
candidates and [ORACLES.md](docs/ORACLES.md) for the acceptance boundary.

## Local setup and verification

Python 3.11+, Git, Wine, and the pinned private target are required for native
replay. The repository bootstrap installs the declared tools into isolated
`.tools/` state; compiler and analyzer profiles are recorded in
[tools.lock.toml](config/tools.lock.toml).

```bash
python3 scripts/bootstrap-local-tools.py
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/validate-tracking.py
```

Cold-build **only new or affected exact units**, for example:

```bash
python3 scripts/replay-exact-units.py --unit suwako-input-policy
```

Use repeatable `--unit NAME` selectors for a bounded batch. Routine changes do
not require full `--all` replay. A shared header, compiler profile, or comparator
change may require a broader affected set. Matching size or a structural probe
never grants exact credit.

Public CI uses only Python and Git. It checks changed machine-input syntax,
whitespace, ledger consistency, and generated progress without downloading the
game, compiler, or analyzer. It does not replace local byte-exact replay.

```bash
python3 scripts/ci.py
python3 scripts/validate-tracking.py
python3 scripts/progress.py --check
```

Regenerate both progress reports after changing the ledgers:

```bash
python3 scripts/progress.py
```

## Reconstruction order

1. Recover complete byte-exact native owners and reconcile boundaries/origins.
2. Close the faithful Windows i386 product, including data, resources, libraries,
   initialization, and link order.
3. Verify runtime semantics against the original and reconstructed products.
4. Begin portability after the native semantic baseline is established.

TH105 and TH075 are structural references for the engine lineage. Every TH123
address, layout, binding, literal, and byte still requires independent target
evidence. Reference repositories are read-only.

## Project map

- [AGENTS.md](AGENTS.md) — mandatory reconstruction and isolation rules.
- [config/target.toml](config/target.toml) — pinned target identity and PE facts.
- [config/tools.lock.toml](config/tools.lock.toml) — pinned compiler and analyzer.
- [config/functions.csv](config/functions.csv) — Ghidra candidate inventory.
- [config/origins.csv](config/origins.csv) — origin classifications and open review.
- [config/matches.csv](config/matches.csv) — accepted exact units and extents.
- [config/match-units.toml](config/match-units.toml) — build recipes and symbol bindings.
- [src/](src/) — reconstruction sources and comparison context, grouped by subsystem.
- [docs/PROGRESS.md](docs/PROGRESS.md) — generated exact counts and unit list.
- [docs/RE_HANDOFF.md](docs/RE_HANDOFF.md) — current candidates and resume evidence.
- [docs/RE_VC8_NOTES.md](docs/RE_VC8_NOTES.md) — source spellings and compiler behaviour that decide large matches.
- [scripts/owner-diff.py](scripts/owner-diff.py) — comparison of unfinished large owners.
- [scripts/owner-sweep.py](scripts/owner-sweep.py) — one-rewrite-at-a-time search on those owners.
- [docs/RE_REFERENCE.md](docs/RE_REFERENCE.md) — roster matrix and layout caveats.
- [docs/RE_CHECKPOINTS.md](docs/RE_CHECKPOINTS.md) — accepted checkpoint details.
- [docs/RE_WORKFLOW.md](docs/RE_WORKFLOW.md) — short exact-first workflow.
- [docs/ORACLES.md](docs/ORACLES.md) — complete comparison and acceptance rules.
- [docs/TOOLS.md](docs/TOOLS.md) — isolated local tools and commands.
- [docs/RE_ARTIFACTS.md](docs/RE_ARTIFACTS.md) — private inputs and retained work.
- [resources/README.md](resources/README.md) — public image provenance and private target.

## License

The reconstruction sources and tools use the [MIT license](LICENSE). Original
game artwork shown in the title-screen capture remains outside that license.
