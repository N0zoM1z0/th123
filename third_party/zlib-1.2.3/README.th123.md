# zlib 1.2.3 memory-codec build inputs

These files are unmodified upstream source from
<https://github.com/madler/zlib>, tag `v1.2.3`, commit
`abf180a067223611620dd97dd5681df7c7fa7c9b`.
The original notices and license remain in `README`, `zlib.h` and the sources.
`config/zlib-source-lock.json` records each file's size, Git blob SHA-1 and
SHA-256. The build verifies all three before compiling.
The path-specific Git whitespace attribute preserves `trees.h`'s original
final blank line without weakening checks on authored files.

The nine C sources supply the actual memory-codec dependency graph for the
VC8 linked comparison image. `compress.c` provides `compressBound`, referenced
by `deflate.c`. Headers and implementation files retain their original bytes.
The C files compile with `/TC /O2 /MT /GS-`; the authored C++ wrappers compile
with `/O2 /GL /GS- /GR /EHsc /MT`, then link with `/LTCG` and the pinned CRT.

This checkpoint credits only the two complete authored codec wrappers.
The linked zlib and CRT functions are build context and receive no coverage
credit here. The comparison DLL is never executed and is not a game build.
