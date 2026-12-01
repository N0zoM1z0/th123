# 東方非想天則 ～ 超弩級ギニョルの謎を追え (Touhou 12.3 / TH123)

Byte-exact C++ reconstruction of the original Japanese TH12.3 v1.10a executable
using pinned VC8 SP1 (`14.00.50727.762`) and strict COFF/PE relocation and
switch-payload verification.

## Target

Supply your own Japanese `resources/th123.exe` (v1.10a):

| Property | Required value |
| --- | --- |
| Version | Japanese 1.10a (`th123_110a`) |
| Size | `4,816,896` bytes |
| SHA-256 | `f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e` |
| MD5 | `df35d1fbc7b583317adabe8cd9f53b2e` |
| Image base | `0x00400000` |
| Entry point | `0x008218B2` |
| Compiler | VC8 (`14.00.50727`, linker `8.0`) |

## Quick start

```bash
python3 scripts/bootstrap-local-tools.py
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/replay-exact-units.py --unit UNIT_NAME
python3 scripts/progress.py
```

See [AGENTS.md](AGENTS.md), [docs/RE_HANDOFF.md](docs/RE_HANDOFF.md), and
[docs/PROGRESS.md](docs/PROGRESS.md).
