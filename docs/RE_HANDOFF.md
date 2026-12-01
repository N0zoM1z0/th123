# TH123 reconstruction handoff

Target: original Japanese `resources/th123.exe` v1.10a (`th123_110a`), SHA-256
`f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`.
Compiler: pinned VC8 SP1 (`14.00.50727.762`), isolated `.tools/wine-msvc8` prefix.

## Current status

- Bootstrap complete: target/toolchain verification, VC8 SP1 compile wrapper,
  strict COFF oracle (with same-section switch-table replay and byte-for-byte
  `__real@` / `__xmm@` / `??_C@` literal validation), incremental cold replay
  (`scripts/replay-exact-units.py`), Ghidra headless wrapper, and TH105 lead scanner.
- Wave 1 complete (**80,524 callable B / 83,691 payload B**):
  - All 5 Fighter CPU `+0x58` action-policy roots (`reimu`, `marisa`/new-6, `alice`,
    `default`, `aya`) verified cold-exact with zero byte differences across all
    33 switch tables and 1,862 relocations.
- Key TH105 -> TH123 `Character` layout deltas established from `F+58`:
  - `+0x000..+0x170`: unchanged (`x` `+0xEC`, `y` `+0xF0`, `facing` `+0x104`,
    `action` `+0x13C`, `other_fighter` `+0x170`)
  - `+0x174..+0x180` -> `+0x184..+0x190` (`+0x10`)
  - `+0x482` -> `+0x49E` (`+0x1C`)
  - `+0x55A..+0x55C` -> `+0x5E6..+0x5E8` (`+0x8C`)
  - `+0x609..+0x72C` -> `+0x6A9..+0x7CC` (`+0xA0`)
  - `+0x764..+0x76E` -> `+0x818..+0x822` (`+0xB4`)
  - `+0x7A6` -> `+0x892` (`+0xEC`)

## Next high-leverage waves

1. **TH105 exact direct-match corpus**: 602 unique TH105 functions (~98 KB)
   already match `th123.exe` relocation-masked exact (core engine, RNG/math,
   rendering, backgrounds, collision prep, UI, audio, networking, script loading).
2. **Returning Fighter & Object roots**: `Komachi F+28` (`0x006448B0`, 96/100 initial
   instructions identical), `EffectObject+28` (`0x006D4EA0`), `WeatherEffectObject+28`
   (`0x006E1070`), and the 15 returning `F+28`, `O+28`, and `O+3C` roots once the
   TH123 `Character` / `CharacterObject` offset shifts are applied!
