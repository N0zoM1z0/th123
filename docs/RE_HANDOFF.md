# TH123 reconstruction handoff

Updated 2026-12-03 after accepting complete string-row insertion and placement
construction, correcting the former unaccepted row-size note.
Public repository: https://github.com/N0zoM1z0/th123.

## Start here

Read [AGENTS.md](../AGENTS.md), this file, and the local candidate's `CURRENT.md`
or README before editing. Commit prefix: **`gpt-6.1-sol:`**. Use the short
inspect / natural C++ / compile / complete compare / affected replay loop.

- [PROGRESS.md](PROGRESS.md): generated counts and complete accepted unit list.
- [RE_WORKFLOW.md](RE_WORKFLOW.md) and [ORACLES.md](ORACLES.md): acceptance rules.
- [TOOLS.md](TOOLS.md): isolated tools, flag replacement and private include roots.
- [RE_REFERENCE.md](RE_REFERENCE.md): roster matrix, layout caveats and observed compiler patterns.
- [RE_CHECKPOINTS.md](RE_CHECKPOINTS.md): accepted checkpoint details and native evidence paths.
- [RE_ARTIFACTS.md](RE_ARTIFACTS.md): retained private state and storage cleanup.

## Accepted baseline

| Measure | Current accepted value |
| --- | ---: |
| Ghidra candidate inventory | 5,558 functions |
| Registered exact functions | 1,086 |
| Exact callable bytes | 1,011,177 |
| Exact owned bytes, including switch tables | 1,051,282 |
| Classified origins | 0 / 5,558 |

The ledgers `config/matches.csv` and `config/match-units.toml` are the acceptance
authority. Do not add a private candidate to these counts. Coverage includes
library code and unreviewed candidate boundaries; no linked runnable product
or authored-only coverage has been established.

Resumed reconstruction adds 119 functions, 28,282 callable /28,312 owned bytes.
Latest: whole row push and placement construction, 188 bytes /six relocations,
plus 88 associated EH bytes verified without additional coverage.
All checkpoints passed only selected new/affected cold replay.

## Full string-row insertion and placement construction accepted

Two whole SDK owners add 188 bytes and six relocations: row push `40FB10/91`
and placement construct `410670/97`, from `StringRowOperations.cpp` with native-
evidenced `/GS`. The complete row push ends at `40FB6B`, including all three
bytes of `RET 4` at `40FB68`, then five CC bytes. Previous unaccepted 89-byte
notes omitted two return-operand bytes. The inventory already recorded 91;
no accepted owner was truncated or hidden to admit a candidate.

The constructor's entire GS/EH context matches: 17-byte placement-delete cleanup,
27-byte handler and 44-byte FuncInfo/unwind table, 88 bytes /six relocations.
The cleanup calls the genuine SDK placement delete at `40B170`; its complete
one-byte RET also matches with no extra credit. No source SDK implementations,
ABIs, empty stubs, assembly, bytes, forced attributes or padding are invented.

The file graph's normal CSV provider now uses `/GS`, matching the real 97-byte
constructor rather than the former 84-byte normal `/GS-` instance. All seven
registered file owners remain complete exact. The actual DLL constructor/row
bodies and full 88-byte EH context also match, including all five relevant
HIGHLOW fields, whole funclet/handler boundaries and real call targets. These
associated checks add no duplicate coverage.

Only two new plus seven affected file owners were cold-replayed: nine functions,
1,377 bytes /44 relocations. Ten defined literals in eight normal objects and
all current cold hashes match. All 25 file mutation tests pass sequentially after
cold replay. No shared headers, compiler/COFF oracle/default profile change,
SDK iterator/codec replay or full replay. Current evidence:
`.analysis/csv-deque-next/accepted.json` / `CURRENT.md`.

Growmap remains unaccepted: ordinary visible-body and real CIL controls emit
341 bytes with 35 unequal bytes from delayed register saves; extern length-error
suppression emits 357. None is admitted or repaired with padding/attributes.
The stream parser also remains unaccepted (583/635 owned source/native bytes).

## Checked-string iterator insertion and exact normal providers accepted

Four complete owners add 674 callable/owned bytes and 14 relocations: iterator
insert `40FC00/244`, offset/count/character insert `410250/253`, protected
character fill `_Chassign` `4104B0/88`, and checked const-iterator `operator+=`
`4105A0/89`. The latter three come from genuine normal SDK member instantiations
in `String28Insert.cpp`. Their actual public call boundaries close the complete
244-byte CIL iterator insert. No SDK implementation is rewritten or replaced
with ABI shims, stubs, attributes, assembly, bytes or padding.

The existing fixed string contract now covers three CIL entries. All four
normal providers (including prior 131-byte offset erase) are verified completely
against native, and their actual DLL code is checked against real COFF bytes
with every actual MAP-resolved call. Owner/extent/padding and zero in-provider
PE relocation coverage are enforced. This adds 561 associated provider bytes /
11 relocation fields with no duplicate coverage. New mutation tests alter each
provider object and actual linked provider instructions.

Only four new plus two affected SDK entries were cold-replayed: six functions,
1,021 bytes and 20 relocations. All 15 focused SDK tests pass after sequential
replay; all defined literals and cold input/artifact hashes are verified. Shared
PE code, dispatch/replay scripts, COFF oracle, profiles and headers are unchanged;
old codec/file graphs were not rebuilt. Current proof:
`.analysis/csv-insert-next/accepted.json` / `CURRENT.md`.

CSV stream parsing remains unaccepted at 583/635 owned source/native bytes.
The new iterator insert is independently exact in the SDK recipe; the separate
file graph still has its previous normal context providers. Do not claim an
exact parser or whole product from these four owners.

## Actual SDK checked-string iterator and erase members accepted

Three complete owners add 478 callable/owned bytes and eight relocations:
`string::end` `40FE10/90`, iterator range erase `40FD00/257`, and offset/count
erase `4022D0/131`. The two iterator members require actual `/GL /LTCG`;
offset/count erase is independently exact through ordinary COFF. Sources are
genuine SDK explicit member instantiations, with real checked 28-byte strings
and eight-byte iterators. No handwritten SDK bodies, ABI shims, source padding,
forced attributes, assembly or machine bytes are used.

A fixed `string-iterators-v1` contract shares the existing strict direct-call/
RET/CFG/literal proof. Codec recipe validation is unchanged. The normal 131-byte
erase provider is linked from real source and checked in full, with both native
bindings; no extra provider credit. The native range-error destination `7FB93A`
was independently identified by its invalid-string-position/out_of_range throw.
The additional C++ runtime and complete bad-allocation literal are pinned in
`config/string-iterator-inputs.json`; all actual objects and tools enter receipts.

Only three new plus nine affected linked roots were cold-replayed: 12 complete
owners, 1,971 bytes and 54 relocations. The nine old roots cover shared linked
script provenance, including both codecs and the file graph. All 13 new SDK,
16 codec and 25 file mutation tests pass. The ordinary COFF oracle, shared
headers and compiler profiles are unchanged; no full replay. Private proof:
`.analysis/csv-sdk-next/accepted.json` / `CURRENT.md`.

CSV parsing remains unaccepted (583 source/635 native owned bytes). Its file
graph still uses three nonexact normal SDK context providers; the new iterator
owners are independently accepted through a separate real CIL recipe. Earlier
separate-clear and begin-first-helper controls did not close the parser and
remain private. Do not infer a parser match from these independent member roots.

## Complete CSV caller and natural private file-loading entries accepted

Eight complete owners now cover 1,204 bytes and 38 relocation sites: plain
loader `419970/234`, encoded loader `419A60/267`, CSV dispatch `408AB0/140`,
reader-owner open `40D1E0/213`, CSV reset `40F950/151`, buffer destructor
`4055F0/14`, reader-owner destructor `40D1C0/15`, and CSV load `40F370/170`.
The buffer destructor ends at RET `4055FD`, followed by two CC alignment bytes.
Only reader-owner destruction uses the ordinary COFF recipe; seven roots use
real CIL. Every complete owner byte, call and relocation matches.

The actual file/package/CSV source graph uses `/GL /GS`, real globals/providers
and genuine SDK template members. This naturally emits ESI/EDX/EAX private
conventions without ABI shims, stubs, synthetic COFF or padding. Ordinary
`CsvStringOperations.hpp/.cpp` preserve observed public SDK boundaries. Correct
`std::string::clear()` calls match the native API. Both five-slot vtables and
complete virtual providers, mutable initial bytes, all 8,192 CRC table bytes,
every defined literal and actual named call/import roles are verified.

All three owners' complete GS handler/cleanup/FuncInfo pairs are exact, 79 bytes
each; native ICF shares the two buffer loaders' region. The complete 170-byte
CSV caller is now accepted. Earlier frozen nonexact caller/handler witnesses
and optional partial EH comparison are removed entirely. Both private dispatch
and reset are qualified through this exact caller; no handler/data coverage is
added. Two ordinary tidy providers recheck exact at 152/125 bytes in the new
object without duplicate credit.

The parser remains unaccepted: current source 583 owned bytes versus native
575 callable/635 owned. Two ordinary SDK context providers still differ:
end 39/90 and insert 216/244 source/native bytes. Row push is 91 bytes in both
source and native and is now independently accepted; the old 89-byte note was
incorrect. Package opening, global startup/cleanup and a runnable reconstructed
product remain unaccepted.

Latest cold replay selected only one new plus six affected linked owners,
1,189 bytes /38 relocations. All 25 focused mutation tests pass with complete
exact-caller checks. The COFF oracle, compiler profile and shared headers are
unchanged; no full replay. The predecessor's seven new plus 30 affected owners
and old codec suite remain recorded at `62bc526`. Current proof and controls:
`.analysis/csv-stream-next/accepted.json` / `CURRENT.md`; earlier file graph:
`.analysis/file-buffer-next/accepted.json`. Avoid repeating recorded standalone
loader, TH105 context or explicit-instantiation controls.

## Canonical owning CSV reader and real cleanup providers accepted

Five complete functions add 594 bytes and 21 relocation sites: output-string
read `40F7A0/245`, field iterator dereference `40FBB0/67`, nested rows cleanup
`40FFD0/125`, string-row cleanup `4101B0/152`, and actual CsvReader destructor
`431E40/5`. The existing integer read `40F6A0/249` keeps its address/coverage
and now uses the canonical CsvReader member symbol. Field iterator arrow is
also checked against its genuine 67-byte ICF alias without duplicate credit.

`CsvReader.hpp` now owns the actual `deque<deque<String28>>`, two checked
12-byte iterators at `14/20`, and flag bytes at `2C/2D`: total `30` bytes.
The duplicate runtime class and four manually initialized reader subclasses
are removed. Ordinary STL construction/destruction generates every native
initialization and cleanup instruction. Callers directly own CsvReader;
real `_Tidy` symbols replace the old clear-rows symbol bound to an STL body.
No manual constructor stores, overlays, fake container/member API, padding,
forced attributes or private-register declarations are used.

String reading uses an ordinary void output-reference member and natural
if/else-if/else branches. All eight native call sites were independently read:
they ignore EAX and consume the output string object. Complete 245-byte/RET4
comparison preserves the physical ABI, including incidental EAX values; the
original nominal return declaration is not uniquely established. Integer read
remains complete 249-byte exact, with all 11 relocation sites verified.

Default deck loading (463 B), ScoreData defaults (2,384 B), and both resource
parsers (1,777/2,127 B) remain byte-identical after the ownership/type correction.
All four caller EH contexts and related copy/node-insert EH match: 1,006 B /
88 relocations, with no extra metadata coverage. Actual cleanup bodies and
const/nonconst pair folding are rechecked using the canonical reader destructor.
Only five new plus 19 affected units were cold-replayed: 24 owners, 9,681 bytes,
305 relocations and all 24 defined literals in five objects. Every cold input
hash is current. Evidence: `.analysis/csv-closure-next/accepted.json` and
`CURRENT.md`. No all-unit replay or compiler/profile/oracle change occurred.

The remaining row advance emits 169 B against native 167: native row access
uses an EDI receiver. Stream parse `40F420` likewise has a private EDI receiver /
ECX input; its complete extent is 575 callable /635 owned bytes, including its
switch jump/index tables. File load `40F370/170`, private dispatch and iterator
reset are now accepted through the real CIL graph above. Row advance and stream
parse remain unaccepted. Prior TH105 context controls are preserved in private
notes; no ABI shims or shortened owners bypass their remaining differences.

## Complete spell parsers and record/container providers accepted

Seventeen complete owners add 6,096 bytes and 175 relocation sites:

| Group | Native entries | Whole B |
| --- | --- | ---: |
| All-record / selected-ID CSV resource parsers | `437D50` / `437460` | 1,777 /2,127 |
| Implicit record copy / record destructor / key-record destructor | `4367D0` / `42F590` / `42F830` | 231 /71 /71 |
| Map find / decrement / insert / node insertion | `42F490` / `436370` / `4371C0` / `436FC0` | 105 /137 /185 /509 |
| Map left/right rotation | `42EFC0` / `42F050` | 78 /82 |
| Selected signed-short set sentinel / find / insert / erase / destructor | `4364D0` / `4365B0` / `436D80` / `436EF0` / `437280` | 55 /109 /189 /201 /52 |
| Texture-handle deque append | `417510` | 117 |

Both parsers preserve the actual CSV schema, texture-manager calls, 16-record
batching into 512-by-256 composite textures, reverse assignment of the latest
record handles, and the no-resource path. The selected parser builds an actual
signed-short set from the supplied deque. Native load-result, empty-batch and
error behavior is preserved. Complete code includes normal cleanup/cookie/RET
and the later emitted no-resource branch ending in an internal jump. Neither
owner is cut at its earlier RET or a decompiler non-return annotation.

The native copy constructor transfers the `40..45` region as DWORD+WORD and
`46..48` as WORD+BYTE. Modeling these as `short[3]` and byte `[3]` produces the
whole 231-byte implicit C++ copy, including both original repeated short-member
loads; six independent scalar fields produced 247 bytes. Both array layouts
preserve every independently read CSV field offset and leave the complete
parser code exact. This establishes a natural structural model, not unique
recovery of the original nominal member declarations.

The all-record parser uses the existing DwordDeque4 checked-back API, now
supplied by an ordinary inline implementation. It naturally emits every native
range check and operand order. Standard deque back differed by two commutative
operand bytes there; the selected parser's standard deque back is exact.
No forced inlining, synthetic string class, ABI substitution, explicit record
copy recipe, padding, or comparator change is used. Real extern-template
owning-string member declarations preserve the native provider calls.

Complete associated EH matches: all-record 134+100 B /21 relocations,
selected 145+108 B /23, record copy 35+44 B /6, and map node insertion
35+44 B /6: 645 B /56 relocations, separately uncredited. Compiler-emitted
cleanup bodies and the const/nonconst key-record destructor ICF alias are
also checked. The selected-set destructor is the complete 52-byte owner,
including normal delete and RET after the inventory's false 36-byte cut.
Existing defaults EH and the earlier import/resource/reader associations are
rechecked. Only 17 new and 46 recursive shared-header dependents were cold-
replayed: 63 owners, 26,237 callable /26,779 owned bytes, 974 relocations, and
130 defined literals in 31 objects. All current cold hashes and new-owner
boundaries/control flow are audited. Evidence:
`.analysis/spell-parser-next/accepted.json` and `CURRENT.md`.
No all-unit replay or shared compiler/profile/toolchain change occurred.

## Legacy score import, spell layout and loading render accepted

Eight complete owners add 1,420 bytes: legacy score import `4308B0` (937 B),
resource-group construction `431D40` (118 B), spell-map sentinel allocation
`42F3C0` (55 B), four real CFileReader methods `40D120/40D140/40D180/40D190`
(21/35/13/45 B), and loading-scene render `41F5E0` (196 B). All 57 new relocation
sites and every defined literal match. The already accepted `40D170` four-byte
accessor and `407820` seek aliases are checked without duplicate credit.

The importer uses the actual global INI object, config path and file-reader
class. It reverses/XORs and decodes two 512 KiB buffers, imports two unsigned
sets, skips old common counts, merges maxima only into existing character-map
keys, and skips complete old 24-byte records. Original count, bounds and error
behavior is preserved. Ascending C++ loops naturally produce the observed
countdown code; output-parameter reads preserve actual temporary lifetimes.
The real 12-byte CFileReader implementations are shared through an inline
header. Consumers retaining declaration-only visibility preserve their native
calls. The canonical 260-byte INI type replaces conflicting empty definitions;
the shared eight-byte score buffer retains its original 17-byte destructor.

The former SpellRecord `4C` layout was incomplete. Native CSV byte/word/dword
stores prove scalar fields through `50`, handles at `54/58`, and the final row
at `5C`: the record is `60`, tree node `74`, NIL byte `71`, and key/record pair
`64` bytes. Correcting the actual fields makes the complete constructor and
allocator exact. Display now consumes the canonical type directly. No payload
padding or guessed container was added. Original nominal signedness of unused
byte fields is not uniquely established by their low-byte parsing stores.

The literal audit also rejected an unaccepted loading-render hypothesis using
`448.0f`, absent from native read-only data. Fresh CLoadingSV RTTI/vtable reads
identify `41F5E0`. Its actual sprites are at `08/A0`, phase at `134`, and angle
at `130`; rendering uses mode 2/1 and positions `(582,446)` / `(605,428)`.
The corrected complete 196-byte function is exact, including both RET paths.

Complete import EH (79+60 B), resource constructor and destructor EH
(35+44 B each), and reader vtable/RTTI (119 B) match: 416 B /36 relocations,
without additional coverage credit. Existing save EH/RTTI and defaults EH
are rechecked. Only eight new plus 77 recursive header/TU dependents were
cold-replayed; the six scene-TU units were repeated after the render correction.
The 85 unique owners cover 27,120 callable /27,662 owned bytes and 1,052
relocations; all 146 defined literals in 43 objects are verified. No all-unit
replay or shared compiler/profile/comparator change occurred.
Evidence: `.analysis/score-legacy-next/accepted.json` and `CURRENT.md`.
Refresh `431250` and loader `433330` remain nonexact private candidates.

## Complete default data and real string providers accepted

Four complete owners add 3,186 bytes: profile defaults `4358C0` (372 B), ScoreData
defaults `4329E0` (2,384 B), byte-string assignment `402200` (193 B), and byte-string
append `408620` (237 B). All 97 new relocations and complete owned boundaries
match. Score defaults ends immediately before the still-unaccepted loader at
`433330`; no part of that loader is credited.

`String28Operations.hpp` uses VC8's real extern-template declarations for the
actual std::basic_string members. `String28Operations.cpp` supplies their real
explicit instantiations, preserving the native RET8 owning-string contracts.
This reproduces the original call boundaries with no substituted string class,
changed return type, fake ABI or code stubs. VC8 rejects simultaneous suppression
and forced instantiation in one TU, so the provider includes the owning-type
header instead of the consumer suppression header. Unique original source
organization is not established by machine-code equality.

Profile defaults initializes the actual key blocks and clears/loads all 80 decks.
Score defaults uses the verified `7EC` temporary, both sets, auxiliary buffers,
common/character maps, and 20 vectors of complete 24-byte records at `1A4`.
Deck words are consumed as signed keys, matching MOVSX. Story CSV parsing is
conditional on load success; difficulty 0..3, key filtering and duplicate-key
suppression preserve native behavior. The three counters start at zero. Legacy
import `4308B0` precedes clearing flags/three 20-byte arrays, then actual refresh
`431250` and initialized-byte publication. Import is now independently accepted above. Refresh remains an unaccepted
external provider and adds no coverage here.

The complete 112-byte unwind/dual-cookie handler and 84-byte funcinfo/table also
match, including all 17 relocations. The actual five-byte local CSV cleanup is
separately checked without credit. Existing lifecycle EH, save EH/RTTI and global
zero/CRT data were rechecked against fresh affected objects.

Only these four and 19 ScoreData-header dependents were cold-replayed: 23 owners,
6,155 bytes, 215 external plus one internal relocation, and 25 defined literals
in 11 objects. Normalized recursive dependencies include the MenuResult update.
All cold hashes and native new-owner branches/RET/following boundaries pass
independent audit. Evidence: `.analysis/score-defaults-next/accepted.json`.
No all-unit replay or shared compiler/profile/comparator change ran.

## Full profile lifetime and guide rendering accepted

Three complete owners add 464 bytes: profile construction `42F880` (192 B),
destruction `42F940` (205 B), and guide rendering `443260` (67 B). The profile
constructor ends immediately before the independently exact destructor; there
is no intervening CC. Destruction ends at `42FA0D`, retaining its complete
normal cleanup before three CC and accepted score persistence `42FA10`.

The actual temporary profile owns 20 characters times four decks: 80 deque
controls of stride `14` at `1AC`, giving size `7EC`. The former 20-deck/`33C`
lifetime declaration was incomplete. The first resource is the actual handle
value, and the two `34`-byte binding blocks use the recovered InputBindings.
Lifetime aliases now use the actual global CInputManager/CInputManagerEx
classes. Their ordinary constructor preserves the native uninitialized
resolved-mask field. The existing 27-byte constructor keeps its address/unit
and now uses the correct global symbol; it adds no coverage.

Both 80-byte EH code sections and 68-byte funcinfo/unwind sections match in
full (296 B/24 relocations). The canonical input class/base vtable and RTTI
match all 192 bytes/16 relocations, including the compiler's real weak fallback.
The affected replay constructor's 77+60-byte unwind payload also matches all
11 relocations. Two associated input destructor helpers match 5/30 bytes and
receive no extra coverage. No per-site symbol substitution is used.

The literal audit exposed an unaccepted TH105-style guide render body: the
actual TH123 owner draws once at `(0, 464)`, with its original alpha gate and
mode 2/1 changes. It does not consume scroll or wrap width. Correcting this
whole function removes the source's unsupported 456 constant; all 90 defined
COFF literals across the 34 affected objects now have verified native bytes.

Cold replay first covered the two new lifetime owners plus 55 header-affected
units. After correcting guide rendering, only that TU's three existing owners
and the new render owner were replayed. Total: 58 unique owners, 11,694 callable /
11,723 owned bytes, 513 external plus eight internal relocations. Unchanged
receipts retain their frozen original manifest hash and identical current unit
specifications; every other input/object hash is current. Recursive dependency
discovery includes normalized `../` header paths. Evidence:
`.analysis/profile-defaults-next/accepted.json`; no all-unit replay ran.

The earlier 532-byte profile initializer is now superseded by the accepted
372-byte real-template-boundary source above. Score defaults `4329E0` is also
accepted in full. The separate
legacy full menu declaration in ProfileMenu.hpp still requires construction
and following-field review; do not infer its full layout from prefix-only users.

## Both memory-codec wrappers accepted through real LTCG

Encoding `409A10` (153 B) and decoding `409AB0` (151 B) now reproduce all 304
bytes, including all six named provider calls and two literal pointer sites.
The source's ordinary 56-byte/alignment-four z_stream acquires the actual
EBP/eight-byte-aligned stack through `/GL /LTCG`. No source alignment, padding,
assembler or ABI workaround is used. The complete read-only `1.2.3` literal,
including its terminator at `87106C`, matches independently.

The new linked mode builds the actual, unmodified official zlib 1.2.3 source
graph, pinned by file size, Git blob identity and SHA-256. Its nine C TUs,
headers and original license notices are under `third_party/zlib-1.2.3/`.
The three additional CRT/import libraries are pinned in `tools.lock.toml`.
The original six compiler components and all old COFF profiles/comparator are
unchanged. The comparison DLL is never executed and is not a linked game.

`scripts/linked_pe.py` derives complete owner spans from the actual MAP/export,
checks the entire CFG/RET and every in-owner PE relocation, verifies every
authored literal, resolves each E8 through its real linked provider and compares
the resulting bytes without masks. Missing/stale inputs invalidate its build
receipt. The codec contract rejects unrelated sources, EH, switches, indirect calls/
jumps and unqualified address operands. See [ORACLES.md](ORACLES.md)
before extending it to another contract.

Only the two new roots and two COFF dispatch regressions (save and raw flag)
were cold-replayed: four owners, 1,465 bytes and 46 relocations. Sixteen tests
on copies of the linked image pass, including wrong calls/literals, missing
relocations, owner shrinking, branch escape and incomplete/stale provenance.
Native boundaries/following CC, all cold hashes, old COFF literals and save
EH/RTTI also pass independent audit. Evidence:
`.analysis/ltcg-codec-next/accepted.json`; no all-unit replay ran.

Direct absolute function bindings were rejected by the real linker and were
abandoned without stubs or forced linking. The accepted build links actual C
providers and the real DLL CRT entry. zlib/CRT bytes receive no coverage credit.
Progress refresh remains unaccepted: a genuine GL/LTCG provider graph now emits
2,717 B versus native 2,507 B. The bounded codec oracle does not accept it.
Explicit-inline Ob1, four-byte value-key, RTM-header and inline-depth controls
retain the 2,473-byte COFF candidate; do not repeat them without new evidence.

## Story-event publication and unsigned-set providers accepted

Six complete owners add 465 bytes: story-event publication `431C20` (66 B),
record-key clearing `42F740` (50 B), recursive unsigned-set node erasure
`42F340` (53 B), unsigned-set lookup `42F780` (105 B), insertion `430450`
(185 B), and raw version flag `43DC10` (6 B). The set providers are actual
compiler instantiations from the ordinary score/music sources. Their complete
boundaries and all ten relocations, including the recursive internal REL32,
match without masks. Existing music recipes now record their actual local
header/hash-source inputs.

Only these six and 19 affected units were cold-replayed: 25 owners, 3,720 bytes,
128 external plus one internal relocation, and 12 defined literals in nine
objects. Lifetime EH, save EH/RTTI, global zero storage/alignment and the CRT
initializer cell were independently rechecked against the current objects.
All cold hashes, full branches and following CC pass audit. Evidence:
`.analysis/score-progress-next/accepted.json`; no all-unit replay ran.

Event publication bypasses setup option two and active network sessions, sets
the aggregate DWORD bit and the event byte bit, then calls the actual refresh
and accepted persistence providers in order. Unlike TH105, this function does
not add dirty bytes or a special event-14 mask. Record-key clearing operates on
the independently established set at `198`; node deletion uses the original
ordinary allocator. The raw flag getter returns byte `88291C` through AL,
without boolean normalization or an invented global definition.

Whole progress refresh `431250` remains private and unaccepted. Its TH123
version branches, 31 actual music strings, character/item unlocks and vector
rebuild have been read in full. The natural int-vector source emits 2,742 B;
four-byte character-enum vectors emit 2,473 B versus native 2,507 B, retaining
extra out-of-line erase calls. Three enum providers independently match native
37/130/137-byte fill/append/insert routines, including the nonscalar placement
construction path absent from int vectors. This strengthens the type evidence
but does not uniquely recover the original nominal type. No public vector-type
change or extra enum-provider coverage is credited yet. Real ScoreData peer-TU
context is neutral; a rebuild helper adds an unproven call and is rejected.
Read `.analysis/score-progress-next/CURRENT.md` before continuing those controls.

## Score persistence, buffer cleanup and file writer accepted

Seven complete owners add 1,297 bytes: persistence `42FA10` (1,155 B), byte-buffer
destruction `42EE30` (17 B), file-writer destruction/write/last-size/deleting
destruction `4077D0/4077F0/40D170/407840` (21/35/4/45 B), and header provider
`43DC20` (20 B). Only these seven and nine existing ScoreData-header affected
units were cold-replayed: 16 owners, 2,777 bytes, 111 root relocations (45 new),
and nine defined literals across seven objects. Complete boundaries, following
CC, branch targets and all cold input hashes pass independent audit. Evidence:
`.analysis/score-persist-next/accepted.json`; no all-unit replay ran.

Persistence writes the actual three 20-byte arrays, two sets, common map,
20 character maps and complete 24-byte observed records. It uses the native
512 KiB buffers, codec `409A10`, reverse/XOR sequence and unchecked file-write
policy. The header provider reads byte `88291C`, returning full EAX `D2/100D2`.
The real byte-buffer destructor resets its cursor before releasing the array;
its normal return extends beyond the inventory's false 15-byte boundary.

All 51 bytes of associated EH code, 60 bytes of unwind/funcinfo, and 115 bytes
of writer vtable/RTTI also match, including all 22 relocations. The compiler's
actual weak vector-deleting symbol resolves through its scalar-deleting
fallback. These data/handler bytes add no function coverage. The 25-byte writer
seek shares an already accepted reader address and receives no duplicate credit.
An emitted writer constructor has no independently proven native owner and
remains unregistered.

The loader still has six unequal SIB bytes after applying the independently
verified buffer cleanup; its full root remains unaccepted. The TH105 reference
already traced the same LEA/cursor fold ordering, so do not repeat that grid or
fold watch without new earlier-expression evidence. The original private COFF
codec candidates emitted 157/155 bytes versus native 153/151. That stack-frame
difference is now resolved by the real linked build recorded above. The loader
remains unaccepted and receives no coverage here.

## Spell display callback and ScoreData global lifetime accepted

Three complete owners add 266 bytes: indexed spell display `4366E0` (234 B),
global ScoreData initialization `8556C0` (22 B), and exit destruction `855DA0`
(10 B). Only these three and the existing six-byte getter sharing the changed
global TU were cold-replayed: four owners, 272 bytes, 12 relocations and seven
defined literals across two objects. Boundaries, following CC, the real sprite
virtual slot/provider ABI, and every cold input hash pass independent audit.
Evidence: `.analysis/spell-display-next/accepted.json`; no all-unit replay ran.

The callback keeps its two-int/RET8 contract, token-zero bypass, exact float
cells 360/12/7/21, width clamp at 272 and both real sprite slot `10` calls.
TH123 display resources are at record `54/5C`; the initial pointer-only view
was superseded by the independently recovered complete `60`-byte record above. Alternate pivot uses name length times seven minus ten.
The active flag and full DWORD source token are published in native order.

`ScoreData.cpp` now defines the real global object. All 740 bytes of source BSS
match native zero initialization at `899F60`. Its natural eight-byte alignment
fits the independently constructed next object at `89A248`. The original CRT
cell at `85732C` matches the source `.CRT$XCU` relocation to initializer
`8556C0`; that initializer calls the accepted constructor and registers the
accepted destructor through the real `atexit` path. Storage/CRT evidence is
in `.analysis/score-global-next/data-exact.json`, with no extra function credit.

The whole score loader is now retained at `.analysis/score-load-next/`: actual
`433330` ends at `4339B7`, 1,672 B, beyond the inventory's ordinary-delete
non-return error. Its complete candidate matches 1,666 bytes; six SIB bytes
in the record-copy loop remain unequal. A genuine shared buffer-read helper
fixed the seventh comparison SIB. No loader coverage is credited; all source
controls, bindings and complete relocated diagnostics remain private.

## Complete ScoreData lifecycle accepted

Two complete owners add 797 bytes: constructor `441070` (351 B) and destructor
`440DB0` (446 B, ending at `440F6D`). Native `/GS` produces the real cookie
setup/checking; the new lifecycle TU alone uses that profile. Default `/GS-`
controls emitted 339/434 bytes and remain rejected. The destructor retains all
normal cleanup beyond the inventory's false non-return boundary at `free`.

Both associated 148-byte EH code sections and 108-byte funcinfo/unwind sections
also replay byte-for-byte, with all 46 relocations consistently bound. These
512 extra verified bytes receive no additional ledger coverage from the two
root rows. Nine unwind states preserve all three sets, four scalar buffers,
the map and 20-map array; the record-vector array uses the real native helper.

Native auxiliary erase `40E240` proves four-byte elements. Unsigned DWORD
representation for `7C/8C` retains the distinct cleanup family `40C550`, while
the primary signed-index buffers use `5B8F20`. No per-site symbol aliases are
needed. Lifecycle operations do not uniquely establish the original nominal
C++ typedef; every covered operation, physical offset and relocation is exact.

Only these two and the five existing ScoreData-header units were cold-replayed:
seven owners, 1,448 bytes and 60 root relocations. All seven defined literals
across five objects, complete boundaries, following CC and cold input hashes
were independently verified with the unchanged oracle. Evidence:
`.analysis/score-lifecycle-next/accepted.json`; no all-unit replay ran.

## Score-observation providers and record layout accepted

Two complete providers add 350 bytes: sequence-result update `42F5E0` (159 B)
and observed-count/maximum update `42F680` (191 B). Natural checked-vector C++
matches every byte, including all original iterator checks and all 20 external
relocations. Only these two and the three existing ScoreData-header units were
cold-replayed: five owners, 651 bytes, 30 external relocations and four defined
literals across four objects. Full native boundaries, following CC and cold
input hashes were independently audited. Evidence:
`.analysis/score-observations-next/accepted.json`; no all-unit replay ran.

Both providers skip nonzero game mode or session option two. They select the
native vector at `1A4 + selector * 10`, compare record keys `00/08`, and stop at
the first match. One increments `0C`; the other increments `10` and stores the
signed maximum at `14` only when the new value is greater. The header now models
the additional set at `198` before the 20 record vectors at `1A4`. The complete
351-byte native constructor independently confirms this layout and count.

Lifecycle investigation also found that the automatic destructor inventory
ends at an ordinary `free` call. The actual owner is `440DB0` through `440F6D`,
446 bytes. Initial `/GS` candidates reached exact roots but exposed two distinct
vector-destructor families in their associated EH sections. They were withheld
until the auxiliary DWORD representation restored consistent complete EH replay;
both lifecycles are now accepted above. The rejected single-family control is
retained in `.analysis/score-observations-next/CURRENT.md`.

## Card readiness, selection and ScoreData accessor accepted

Three complete owners add 301 bytes: readiness `468E80` (141 B), current-card
selection `468DE0` (154 B), and static ScoreData access `43DF50` (6 B).
Only these three new units/two new TUs were cold-replayed. All ten external
relocations, both defined literals, complete RET boundaries and following CC
were independently verified. Existing source, shared headers, profile and
comparator are unchanged. Evidence: `.analysis/card-readiness-next/accepted.json`.

Readiness uses a signed byte index/count and an unsigned WORD cost. Actual
`__max(1, cost - (weather == 2))` preserves the repeated checked lookup on its
non-clamped arm. Positive count/weather eleven is the second success case.
Selection preserves its nonzero-count gate, full DWORD source token, statistic
capture at `6EC/6F0`, real effect receiver `+3EC`, and the signed player `350`
index into InfoManager's `1D4` records with stride `154`. The score accessor
returns the actual object address `899F60`, with its DIR32 verified.

Complete dependent provider reads establish the three-int score method/RET12
and two-int callback/RET8. Both providers are now accepted above.
No ScoreData fields are accessed by these three sources;
the accessor does not prove the full nominal layout. The record-array offset
has since been corrected to `1A4` using its real providers and constructor.

The complete 346-byte consumption candidate has 59 actual unequal bytes in
the latter half. Return-width and record-local controls leave them unchanged.
It receives zero credit; full relocated diagnostics and source controls are
in `.analysis/card-readiness-next/CURRENT.md`. Queue advancement, general-hit,
selector and geometry work remain open.

## Capped resource, scalar refresh and guard-crush providers accepted

Three complete owners add 325 bytes: capped adjustment `468B00` (59 B),
scalar-table refresh `468B50` (78 B), and guard-crush damage `4691F0` (188 B).
All five new relocation sites match. Selected cold replay passed these three
and the 32 existing shared-header units: 35 owners, 9,349 owned bytes,
263 external plus eight internal relocations. Full native boundaries, following
CC, existing tables/tail jumps, every cold input hash, and all 34 COFF-defined
literals across 18 objects were independently verified. Evidence:
`.analysis/collision-gates-refine-next/accepted.json`; no all-unit replay ran.

The genuine VC8 `__min` intrinsic fixes the two prior capped-adjustment opcode
differences. TH123 adds the requested signed amount and caps at 500; the extra
TH105 level-based amount scaling does not apply. Refresh tests signed baseline
bytes at `6C4`: negatives become zero, while nonnegatives become four under
gate `56E`, or retain their value otherwise. Its unsigned-byte receiver view
keeps the two adjacent tables within the complete object representation.

Guard crush preserves the signed word comparison, the control-`7CC` bypass,
level `5E6` test, borrowed 500, and actual integer timer multiplication by 3/4
for weather seven. The effect provider takes the real full DWORD facing
argument/RET20; the source naturally promotes byte `104`. The double 100 cell
at `857B20` and both timer references at `8971CC` are verified individually.
Queue advancement `468D10` remains an imported provider, with zero new credit.

The complete general-hit and selector controls remain rejected (1,902/1,906
versus 1,910 B; 628/634 versus 642 B). The checked-queue advance candidate emits
190 versus 198 B with constant reuse and register differences. Sizes alone do
not measure agreement. Full candidates, rejected source controls and native
reads are retained in `.analysis/collision-gates-refine-next/CURRENT.md`.

## Hit multipliers, resource steps and forwarded pair accepted

Four whole owners add 1,331 bytes: snapshot/base multiplier `463F50` (342 B),
live-frame multiplier `463D90` (435 B), resource-step consumption `463A00`
(149 B), and forwarded-hit pair `47B1D0` (405 B). All 26 new external relocations
and all defined literals match. Only these four, 26 prior shared-header units,
and two affected caller-TU units were cold-replayed: 32 owners, 9,024 owned bytes,
258 external plus eight internal relocations. Complete boundaries, following CC,
all switch entries/tail jumps, 31 literal definitions and real InfoManager slot
`18` targets were independently audited across the 16 objects. Evidence:
`.analysis/collision-quantity-next/accepted.json`; no full replay ran.

`CollisionHitScalars.cpp` preserves the original float stores and promoted-float
constants, including bit `10`'s 0.925f multiplier. Snapshot life `1B4` is applied
before the `18C`/`6A4` signed table and prepared-frame modifiers; live life `184`
is applied after the live-frame/status modifiers, retaining both actual flag
`1000` arms. Steps consume the signed byte request, subtract 200 from `4A0`,
clamp negatives, copy `49E`, clear `4A2`, and invoke the actual three-int virtual
InfoManager effect slot. The forwarded pair preserves the native conditional
resource recovery, short health-credit assignment, min/max life clamp and
scaled statistic update. No source bytes, padding or fake ABI are introduced.

The existing 42-byte animation-object wrapper now calls this actual provider
through the verified phase/object/fighter views; its imported binding and input
provenance were updated coherently. Its original bytes and the same-TU 37-byte
wave dispatch remain exact, adding no duplicate credit.

The general-hit `47AA50`, selector `469F70`, group-A leaf and geometry candidates
remain unaccepted. Their earlier full source controls are retained; see
`.analysis/collision-gates-refine-next/CURRENT.md` for the latest controls and
`.analysis/collision-hit-next/` for the frozen large-path hypotheses.

## Outcome A/B, resource exhaustion and exchange reset accepted

Four complete business owners add 1,886 bytes: outcome A `47BF90` (840 B),
outcome B `47C2E0` (678 B), resource-exhaustion handling `47B370` (275 B), and
hit-exchange reset `4799B0` (93 B). New natural C++ TUs reproduce every byte and
all 38 external relocations. Selected cold replay passed these four and the
22 prior runtime-header units: 26 complete owners, 7,614 owned bytes,
228 external plus eight internal relocations. All native boundaries, following
CC intervals and defined literals across the 12 objects were checked separately.
Evidence: `.analysis/collision-hit-refine-next/accepted.json`.

Both outcomes preserve the target-owner `558` deferred-health reduction and
signed resource exhaustion test. A's distinct 60/60/75, 60/60/60, and 60/75/90
recovery arms use independently reloaded current-frame byte `48`; B uses
60/60/90 and checks source gate `56D` before ordinary processing. A's deferred
resource quantity uses the signed narrowed/scaled intermediate; B and the
exhaustion handler use raw signed frame `34`. The initial unsigned-float A
control emitted 870 B with x87 control-word expansion. Real signed-short
conversion restores `_ftol2_sse` and all 840 bytes without padding or ABI tricks.

The exhaustion handler can skip signed-byte `consume(1)` based on source `56D`.
The complete 149-byte consume provider was read to verify its argument/RET4,
without claiming it exact. Exchange reset snapshots health `184` to `498`, clears
target/owner accumulators, restores factor `4B0` to 1, and invokes the existing
InfoManager indexed-entry reset through actual global `8985E8` and stride `34`.

The general-hit, selector and geometry candidates remain unaccepted.
An ordinary-boolean selector control emits 628 vs 642 B; using the
shared PAT prefix in group-A leaf remains 142/144 equal bytes. These rejected
controls and the earlier source investigations are retained in
`.analysis/collision-hit-refine-next/CURRENT.md`. Remaining direct providers
include `469F70` and `468D10`; `463A00`, base quantity `463F50` and capped
resource `468B00` are now accepted above.

## Outcome dispatch, quantity and terminal providers accepted

Four complete owners add 544 callable / 574 owned bytes: outcome dispatch
`47C590` (446 /476 B), frame quantity `1C` at `464A80` (37 B), quantity `20` at
`464AB0` (37 B), and normal-manager terminal marking `481AA0` (24 B). All 20
external and eight same-section relocations match. Only these four and the
18 prior units sharing the runtime header were cold-replayed: 22 owners,
5,728 owned bytes, 190 external plus eight internal relocations. Native boundaries,
following CC and every defined literal in the eight TUs were checked separately.
Evidence: `.analysis/collision-hit-next/accepted.json`.

Dispatch includes the original seven-entry table and compiler-generated `8BFF`
alignment between its 446-byte body and table. It calls the existing real action
slot `08`, resets the scratch receiver at fighter+4, and explicitly consumes the
grounded predicate's low byte. The two quantity providers preserve signed frame
WORD multiplication and the real external tail jump to `_ftol2_sse`. The phase
view now models its actual vptr while retaining all field offsets. Normal manager
slot `2C` points to `481AA0`, which marks fighter `574` only outside practice
mode 8; story slot `2C` has a separate override at `480080`.

The complete general-hit and selector hypotheses are retained in
`.analysis/collision-hit-next/CURRENT.md`: `47AA50` emits 1,900 vs 1,910 B;
`469F70` emits 634 vs 642 B. These size differences do not count unequal bytes;
branch layout, register ranks and stack-slot reuse still differ. Full relocated
owners, literals, rejected controls and input hashes are retained. The related
59-byte resource provider is now accepted above; its original two-opcode
mismatch is retained as a rejected source control. Current general source
includes independently read TH123 boost, weather,
limit/quantity modifiers, target-owner reduction and statistic paths. Resume
those complete sources rather than retyping the nonexact TH105 reference.

## Collision leaf, ownership and resource providers accepted

Four complete owners add 579 bytes: frame-flag pair outcome `47B5D0` (143 B),
group-B leaf response `47B6F0` (93 B), compound ownership change `465100` (245 B),
and response-resource deduction `47A9E0` (98 B). They use natural C++ in new
`CollisionLeafResponses.cpp` / `CollisionResponseResource.cpp` and the existing
`CollisionResultPropagation.cpp`. All 11 new external relocations match.

Selected cold replay passed all four and the 14 prior shared-header units:
18 owners, 5,154 bytes and 170 relocations. All complete extents, following CC
intervals and defined literals across the five TUs were independently verified.
Evidence: `.analysis/collision-leaves-next/accepted.json`; no full replay ran.

The group-B leaf returns true immediately when owners match. Otherwise a real
`465100(source)` call on the other object walks its parents and updates the root
and immediate children: negate facing `104`, copy source links `16C/170`, increment
`1A0`. The source counter increments separately in the leaf. The provider retains
real source reads, including aliasing cases. Resource deduction has two full
DWORD arguments: actions 500..599 and positive repeat count `4C8` shift the amount;
its low word subtracts from signed `49E`, clamps below zero, and the recovery
comparison uses full DWORD input against signed `4A2` before a word store.

Pending complete hypotheses are recorded in
`.analysis/collision-leaves-next/CURRENT.md`: group-A leaf `47B660` differs at two
opcode bytes (MOV CX versus native MOVZX); candidate flag `47B490` emits 316 vs
308 B; geometry `47A040/47A5B0/47A740` emits 178/352/352 vs 197/398/398 B. None
is registered. Previous source/type/helper controls are retained to avoid
repeating them. General hit `47AA50` remains unregistered; complete switch dispatch `47C590`
is now accepted above. Full preparation still has its original 160 unequal B.

## Collision response providers accepted

`CollisionResponses.cpp` supplies the attack gate `47C770` (234 B), group-B clash
`47B750` (237 B), group-A wrapper `47C990` (213 B), group-B wrapper `47CA70`
(247 B), and positive-Y predicate `46A200` (53 B). Root result assignment at
`464F70` (166 B) is added to `CollisionResultPropagation.cpp`. All complete bytes,
38 new external relocations, following CC gaps and defined literals match.

Cold replay passed these six and eight prior units sharing the expanded runtime
header: 14 owners, 4,575 bytes, 159 relocations. No unrelated or full replay ran.
The header now verifies actual current frame `158`, window `4BA`, outcome byte
`4AC`, word gates `51C/51E/520`, object gates `1A1/1AC`, and sequence `1C4` fields.
Evidence: `.analysis/collision-response-next/accepted.json`.

Clash outcomes 4/5/8 use the root setter, which walks parents then updates the
root and immediate child list from each member's own snapshot. Ordinary tail
recursion generates the original 166-byte walk; the larger while-pointer control
was rejected. Distinct flag-800/1000 and early guard statements restore native
control flow without padding or masks. The clash's actual bool return and the
predicate's full-EAX int return now have coherent declarations; the existing
resolver explicitly consumes a signed-char cast to retain its native TEST AL.

Remaining dependencies are overlap helpers `47A040/47A5B0/47A740`, candidate
flag outcome `47B490`, general hit `47AA50`, and group-A leaf
`47B660`. They receive no extra credit; frame-flag and group-B leaf providers
are now accepted above. The separate 2,138-byte
frame preparation candidate still has 160 unequal bytes.

## Collision family dispatch and result propagation accepted

Four complete business functions now complement the previously accepted phase:
family-1 traversal `47CB70` (686 B), family-2 traversal `47CE20` (525 B), candidate
resolution `47C860` (302 B), and hit-result propagation `465020` (218 B).
The same emitted object also reproduces the actual child-list iterator helpers
at `44DAE0/464DD0/464E00` (41/36/57 B); these standard-library functions add
134 bytes of the 1,865-byte total. No additional handwritten ABI wrappers exist.

`CollisionPhaseRuntime.hpp` now holds the checked pointer-only views shared by
`CollisionPhase.cpp` and new `CollisionResultPropagation.cpp`. Cold replay passed
all seven new units and the existing phase affected by the TU/header change:
3,425 bytes and 121 external relocations. Every owner, following CC gap and
COFF-defined literal in both TUs was checked using the unchanged comparator.
Evidence: `.analysis/collision-family-next/accepted.json`.

TH123 uses **signed positive** snapshot `1BC` and live `194` gates, differing
from TH105's nonzero hypothesis. Candidate resolution preserves the original
compound receiver and supplies the successful parent/child as a real pointer
argument to propagation. That provider captures consumed count from snapshot
minus live slot, copies result `190` and counter `196`, and derives each parent's
or child's live slot from its own snapshot. The rejected no-argument/child-receiver
hypothesis was corrected before acceptance; genuine C++ now emits the full native
RET4 provider and caller stack/receiver sequence.

Direct providers `47B750`, `47CA70`, `47C990`, `47C770` and `46A200` are now
accepted above, with the actual root setter `464F70`. The 2,138-byte frame
preparation candidate still has its original 160 unequal bytes.

## Attack/projectile collision phase accepted

`src/battle/CollisionPhase.cpp` reconstructs all 1,560 bytes at `47D0D0`, including
50 external relocations and the two real manager virtual calls. Its original checkpoint passed new-only cold
replay; the shared-header replay above also verifies this owner. The complete owner,
its following eight CC bytes and every defined literal were independently checked.
All 21 roster manager tables' slot `24` resolve to `4D2600`, returning the real
list prefix at manager `58`. No invented virtual slot is used.

TH123's parented-object branch prepares geometry and enters only family 1 when
B geometry exists. Unparented objects preserve the A/result/slot gates and the
three collision families. Deferred life settlement applies when state `574` is
zero and clamps to `[1,max]`. Negative deferred `7C` uses the original low-word
negation. The complete 188-byte guard provider's argument consumers establish
that low-word contract; nominal original int/short spelling is not unique.
Existing imported int views in other TUs are unchanged.

Evidence: `.analysis/collision-phase-next/accepted.json` and `audit.json`.
The four calls at `47D1A7/47D2DA/47D37B/47D44D` confirm the preparation provider's
ECX-only receiver contract. That provider remains private with 160 differences.
Dispatch providers `47CB70`, `47CE20` and pair resolver `47C860` are now accepted above.

## Auxiliary sprite replacement accepted

`src/battle/AnimationAuxiliaryReplacement.cpp` reconstructs all 344 bytes and ten
external relocations of `466670`. It deletes the existing wrapper, allocates
`108` bytes, finds the signed resource ID, indexes frame zero, reads the texture
handle with `vector::at`, and publishes the frame pivot, unit scales and zero angle.
The existing owner view incorrectly used the `88`-byte frame type. Native size
arithmetic proves `A8`-byte frames and subscript `[0]`, with a single secure size
check. The corrected pointer-only frame/sequence views do not allocate records.
Dimensions are cached before the texture lookup to preserve their native lifetime.

Cold replay passed the new unit and all 84 prior units whose source transitively
includes the changed header; no full replay was run. The ordinary/scalar base
destructors remain exact. The audit checks the complete owner, following eight
CC bytes, all bindings and the TU's four defined literals via the unchanged oracle.
Local evidence: `.analysis/auxiliary-replacement-next/accepted.json`.

Affected replay also found a pre-existing stale recipe: `systemeffectobject-
handlemanager-release-handle` pointed to `CHandleManagerEx.cpp`, which no longer
emitted its implementation. The original natural template body from `5cce0a9`
is restored in `src/characters/CHandleManagerRelease.cpp`. Its complete 170 bytes
and seven relocations pass cold replay; the old ledger row now points to this
source. It adds no new exact-function credit. All defined literals in the restored
TU and its following native CC gap were checked as well.

## AnimationObject destruction accepted

`src/characters/AnimationObjectDestruction.cpp` defines the ordinary destructor
at `423230` (53 B); VC8 naturally emits scalar deletion at `47E4B0` (73 B).
Both complete owners and all nine external relocations compare exactly. The
owned pointer at `154` now uses the existing nonpolymorphic
`AuxiliarySpriteRuntimeView`; its real CSpriteEx member owns the vptr. Automatic
member destruction and genuine `delete` generate both native vptr transitions.

Cold replay passed the two new units and eight prior shared-header units:
769 bytes and 33 external relocations. Both outside-owner CC intervals, the
actual AnimationObject vtable slot zero, and all defined literals were checked.
Evidence: `.analysis/animationobject-destructor-next/accepted.json`.

Independent TH123 evidence establishes auxiliary replacement at `466670` (344 B),
allocation of `108` bytes and store to owner `154`. The older legacy Attack header still has a stale `45CD70` reference
comment. The auxiliary header is now corrected, and replacement is accepted above.

## AttackObject construction accepted

`src/characters/AttackObjectConstruction.cpp` models the real base/member
construction order, direct `std::list<AttackObject *>` at `178`, parent link at
`174`, a 40-byte zero-fill at `320`, and the independent scalar at `348`. Compiler
offset assertions cover every written field. The earlier scalar-store spelling
lost the original XOR-EAX zero-fill sequence; natural `memset` restores all
287 bytes without padding. The source also emits the real scalar deleting
destructor and standard list sentinel allocator, adding 30 and 26 bytes.

Selected cold replay passed all three new units and all five units affected by
the shared construction header: 643 bytes and 24 external relocations. The new
constructor's independent EH code (35 B), metadata (44 B), six associated
relocations and sole 15-byte `bad allocation` literal also compare exactly.
Associated sections add no extra exact-function credit; comparator unchanged.
Native boundaries and all following CC intervals were independently read.

Evidence: `.analysis/attackobject-destructor-next/accepted-construction.json`,
`promoted-associated-audit.json`, and `native-lifetime-audit.json`.
The separate legacy `src/battle/AttackObject.hpp` still has its earlier short
tail model; it was not merged into this independently checked hierarchy.

## CharacterObject destructor accepted

`src/characters/CharacterObjectDestruction.cpp` uses genuine `delete[]` for the
owned DWORD packet, `delete` for the existing nonvirtual 0x54-byte
`SecondaryAnimationRenderRuntimeView`, and automatic AttackObject base cleanup.
The renderer's offset zero is its owner pointer. No duplicate renderer layout,
virtual slot, explicit vptr store or ABI wrapper is needed.

The construction header now removes the earlier blanket `throw()` declarations.
Only the imported AttackObject destructor has `__declspec(nothrow)`, modeling the
native final-base-call summary. This does not promise recovery from exceptions
in an arbitrary custom invalid-parameter handler; original declaration spelling
is not established. The destructor TU uses its evidenced `/GS` profile; the
construction TU keeps its existing `/GS-` profile.

The complete main has 145 bytes; all 15 following CC bytes are outside-owner
alignment. Its independent generated EH code at `8520B0` (35 bytes) and metadata
at `87D1F4` (44 bytes) were also fully relocated and compared, including all six
relocations. They add no extra exact-unit credit: the unchanged comparator cannot
separate the two functions in their shared `.text$x` section without definition
extents. Every defined literal was inventoried; the sole `bad allocation` literal
is verified by the existing comparator against `870F7C`, including its NUL.

Local provenance is in `.analysis/characterobject-destructor-next/accepted.json`,
`promoted-associated-audit.json`, and `.analysis/exact/characterobject-dtor.json`.
The earlier rejected 84/153/141-byte hypotheses remain private. AttackObject's
296-byte normal destructor remains an external dependency. Its new private
candidate is documented below; its constructor is now accepted above.

## Pending AttackObject normal destructor

`.analysis/attackobject-destructor-next/CURRENT.md` retains a natural complete
296-byte target hypothesis. The current candidate is 358 bytes because STL
`_Tidy` inlines instead of calling the native 72-byte provider at `72DB10`.
The parent-removal and child-unlink body follows the actual native iterator
checks; cleanup expansion also changes save/restore placement. The strict
comparator rejects the full COFF extent. No normal-dtor body or count is added.

Completed `/Ob1`, `/GS`, exception-specification, companion-ctor and state-group
controls do not close this difference; do not repeat that grid. The genuine
constructor's `memset` correction does not fix destruction. Subsequent const-iterator,
`/Os`, and out-of-line base-definition controls also reject the complete owner;
AnimationObject base destruction itself is now accepted above. Source/object hashes,
rejections and native/Ghidra evidence are retained in the private directory.

## Pending complete collision-frame preparation

`.analysis/attack-transition-next/CURRENT.md` retains the full natural C++
2138-byte candidate for `465E10`, with verified TH123 field offsets and all
40 actual native relocation bindings. Full strict comparison is **1978/2138**:
160 unequal bytes remain. It is not registered and adds no coverage.

The complete owner ends at `46666A`, followed by six CC bytes before accepted
auxiliary replacement. Native has 39 direct calls and one external exceptional
JMP to vector `_Xran` at `4662E3`; all their relocation offsets match. There are
no switch tables. All defined literals are verified against the original PE.
The native snapshot does not perform TH105's old prepared-word clear; fields
before the cache shift by `10` and later groups by `1C`, independently checked.

Remaining differences are index-address association/register choices and
four-word descriptor-copy scheduling. Two-point descriptor composition, shared
AABB nominal type, typed helper output pointers and member-receiver controls
are all whole relocated-owner neutral. Do not repeat those controls. Baseline
source/header, full native bytes, complete difference list and input hashes are
in `candidate.{cpp,hpp,toml}`, `candidate.strict.json` and `full-audit.json`.
This investigation changes no shared header, compiler profile or comparator.
An additional explicit-copy-assignment control is also whole-owner neutral.
The complete caller phase is now accepted above; the 2138-byte provider remains
unregistered and receives no exact credit.

## Active large private candidates

These paths are local ignored state and do not exist in a fresh GitHub clone.
Keep work private until the entire owner, tables, relocations and literals pass.
A size gap, normalized comparison or matching helper counts is not an exact result.

| Candidate | Resume source and index | Current diagnostic |
| --- | --- | --- |
| Tenshi ObjectUpdate `6C3950` | `.analysis/tenshi-object-next/work/reviewed.cpp`; `CURRENT.md` / `.json` | Full 58,412-byte owner; 27 actual unequal bytes in actions 817/820. All 1,894 relocations and 1,086 literal sites checked. |
| Patchouli ObjectUpdate `558DF0` | `.analysis/patchouli-object-next/work/positive_fades.cpp` with `work/PatchouliObjectUpdate.geometry.hpp`; `CURRENT.md` / `.json` | Candidate 64,308 vs native 64,496 owned bytes; 58,973 raw unequal bytes. All 1,924 relocations, 1,142 literal sites and direct/indirect call counts checked. |
| Sakuya ObjectUpdate `501BE0` | `.analysis/sakuya-object-next/blend_correct.cpp`; `CURRENT.md` / `.json` | Candidate 45,784 vs native 45,800 owned bytes; 39,146 raw unequal bytes. All 1,124 relocations and 638 candidate literal sites checked; native has 639 sites. |
| Marisa ObjectUpdate `4D5200` | `.analysis/wip/characters/MarisaObjectUpdate.{cpp,hpp}`; `.analysis/wip/marisa-audit-20261202/README.md` | Candidate 60,764 vs native 60,756 owned bytes. Remaining source/codegen differences in 812/827/861/862/869/910/920. All 1,370 relocations and 890 literal sites checked. |

**Tenshi:** 817 phase0 frame-load/register choice and 820 x87 addition order remain
open. Actual C2 tracing preserves the baseline bytes and confirms the current
field-first rank. Pointer-address bindings, inline arithmetic and the orbit helper
were neutral; double precision changes real spills and is rejected. Read the
recorded controls rather than repeating type/helper/alias grids.

**Patchouli:** all 37 native actions have independent reviews. The active geometry
header covers the full +4 rendering receiver and actual RTTI hierarchy. The former
`work/reviewed.cpp` and old header/object remain a frozen baseline; earlier source
generators omit later fixes and must not overwrite the active candidate.
The positive fade arms align 827/860/862/970 control-flow shapes. Remaining work is
801's earlier shared-motion placement, commutative x87 ranks and 900's parent
params-member slot lifetime. The actual bounded C2 tail trace is **already done**
in `.analysis/patchouli-tail-observe-next/`; it does not establish later merges
absent. Hierarchy evidence is in `.analysis/patchouli-hierarchy-next/`.
For active diagnostics pass the geometry header as the second argument to the
private `compare-full.py`; its default is the older baseline header.

**Sakuya:** preserve the full hypothesis and independent action/field reviews.
Positive-arm/packet-hoisting and explicit float-facing controls are recorded;
none admits the owner. Matching a local action or instruction count grants no credit.

**Marisa:** the old 99.76% figure was a length ratio, not a byte-match percentage.
The actual 928 difficulty intervals are 6/3/2 for difficulties 1/2/3. The audit also
corrects 865's x87 square order and 854's promoted literals. Consult the full
rejection and binding ledger before choosing another source experiment.

## Other parked work

| Candidate | Current state and resume evidence |
| --- | --- |
| Aya ObjectUpdate `6800F0` | 23,456-byte extent matches, but 129 non-relocation probe differences remain in action810. `.analysis/aya-work/SUMMARY.md`; base in `.analysis/wip/characters/`. Not strict exact. |
| Utsuho ActionInit `7B5F10` | 4,200 vs 4,220 owned bytes; 415/416 prefix over-shares with 404/406. `.analysis/utsuho-work/SUMMARY.md`. The old 58/59 count is not acceptance. |
| Suwako ActionInit `7829F0` | Old 3,617-byte claim is stale: untouched WIP builds to 3,569; reviewed `split651.cpp` control is 3,573 vs 3,601 native. `.analysis/suwako-entry-next/SUMMARY.md` and `.analysis/suwako-recovery-next/SUMMARY.md`. Recovery footer controls over-share more code and are rejected. |
| Suika / Chirno ControlMode | Two remaining `F+5C` owners; `.analysis/control-mode-roster-audit.json`. Suika center path uses RNG4+10.0, edges use 12.0; private corrected candidate still nonexact. Read `.analysis/suika-control-audit-next/` and `.analysis/chirno-push-next/`. |
| Animation transforms `438E00` / `439190` | Nonexact 439/456-byte candidates, each with a five-byte FILD/PUSH ordering issue. `.analysis/adjacent-leaves-next/render-scheduling-audit.md`; do not repeat the previous source/type/LTCG grid. |

The root matrix and remaining roster work are in [RE_REFERENCE.md](RE_REFERENCE.md).
All 21 input policies and every distinct CPU policy are accepted; 19 of 21 control
modes are accepted. Fighter ActionState roots, remaining ObjectUpdate/entry roots,
engine/UI/network leads and all origin classifications still need work. TH105 and
TH075 are read-only structural references; independently verify every TH123 fact.

## Local state and verification

Pinned target: Japanese 1.10a `resources/th123.exe`, 4,816,896 bytes, SHA-256
`f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`.
Compiler: VC8 SP1 `14.00.50727.762`, TH123's own `.tools/wine-msvc8` prefix and
`.tools/heavy-tool.lock`. Default `/O2 /GS- /GR /EHsc /MT`; explicit trailing flags
replace the whole profile. Use `/GS` only for a unit with native evidence, such as
the pending destructor. Ghidra 12.1.3 uses TH123's own database and exports.

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/validate-tracking.py
python3 scripts/progress.py --check
python3 scripts/ci.py

# On a reconstruction change, select only new/affected units:
python3 scripts/replay-exact-units.py --unit UNIT_NAME
```

All work from the previous compiler/debugger investigations is stopped; no
compiler lock is deliberately held for this handoff. Preserve the target, compiler
prefix, analyzer DB, current WIP source/header pairs, strict results and cold
provenance. The disposable title-capture runtime was removed after checking its
archive/provenance; screenshot evidence remains. Historical large diagnostics
were losslessly compressed; see [RE_ARTIFACTS.md](RE_ARTIFACTS.md) before restoring
one. Storage inventory and the retained-candidate digest index are private under
`.analysis/handoff-20261202/`.
