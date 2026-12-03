# TH123 accepted checkpoint notes

Counts and context-specific provider status in older entries describe their
checkpoint, not the current tree.
For current work and pending candidates read [RE_HANDOFF.md](RE_HANDOFF.md);
[PROGRESS.md](PROGRESS.md) and the exact ledgers remain the count authority.

## Collision debug geometry renderer

`46A780/3049` matches all 106 code relocations. The verified TH123 receiver
uses the prepared primary pointer, group A/B box and shape arrays, and
signed activity fields. The native oriented edges use endpoints relative
to the upper-left origin; the owner-only bar uses the `+4BA` short and the
native x87 4.0 double literal. All direct branches remain inside the owner;
20 calls resolve to line rendering and one to rectangle rendering. The
single affected unit was cold-replayed.

## Fighter PAT group deque teardown

The real VC8 deque `_Tidy` specialization at `467960/125` matches all
three relocations, including destruction of each remaining PAT group.
Destructor `4689D0/5` is the full native tail jump to `_Tidy`; its sole
relocation is verified. Only the five owners from the changed container
instantiation TU were cold-replayed.

## Fighter PAT collision-box insertion and fill assignment

The native collision-box stack copy uses four DWORDs. Representing the
16-byte element as four coordinates recovers fill assignment `4669D0/122`
and insertion `465510/600` from the VC8 SDK. Insertion has 16 code
relocations and both inline catches, with separately verified 27-byte
unwind code and 140-byte EH metadata. Five copy/fill helpers bring the
checkpoint to seven new owners (996 bytes). The shared element layout
change replays its actual include closure, not the whole inventory.

## Fighter PAT frame-vector insertion and fill assignment

Keeping the actual frame constructor/destructor in `src/battle/PatGroup.cpp`
lets VC8 see the cleanup implementation and reproduce the native catch
schedule and destructor call sites. Frame insertion `4674D0/804` matches
with both inline catches, 24 code relocations, and 196 associated EH bytes
with 12 further relocations. Fill assignment `467880/215` verifies 11 code
relocations and 101 EH bytes with seven relocations. Eight copy, fill,
move and destroy helpers also match. The 49 units in the consolidated TU
were cold-replayed; the 4,078-byte loader remains exact.

## Fighter PAT frame copy and collision-vector closure

Native assignment `466BF0/419` copies the 24-byte extension as six DWORDs
and the six-byte extension as three WORDs. Using these actual element widths
recovers the exact implicit assignment without adding explicit copy code.
The native frame copy constructor `466A50/412` and vector copy constructor
`4672B0/250` also match, including all EH and the latter's inline catch.
The complete 27-owner closure adds 3,252 bytes, including collision
vector copy, descriptor assignment, fill, and rollback helpers. Only the
324 units affected by the shared frame header or the new owners were replayed.

## Shared PAT texture-handle type and fighter group providers

Texture range erase `40C580/99` verifies the class-value copy loop rather
than VC8's scalar `memmove_s` specialization. The effect loader uses the
same handle type as the fighter loader without changing its verified code
or EH. All 33 existing owners from that changed TU cold-replayed. The
fighter frame range erase `4671B0/129` and placement copy `467800/123` also
verify from the existing fighter PAT object; placement copy has 88 bytes
of associated EH with six relocations.

## Fighter PAT resource loader and container dependencies

`4679E0/4078` is exact with 103 body relocations. Its 123-byte unwind code
and 92-byte metadata match with 19 relocations; all 15 object literals were
checked against the target. The loader appends texture handles, applies the
alternate palette rule, resolves and links PAT groups, and reads the TH123
frame extensions. The observed scalar-looking texture stride is a four-byte
handle **class** value; passing its value-initialized temporary to `resize`
reproduces the native initialization and the non-scalar SDK copy family.
The common dispatch `4689E0/31` and six associated texture/collision vector
owners also match. The loader and its two group lifetime owners share a TU.

## TH123 fighter PAT frame layout and constructor

The TH123 fighter frame has stride `0xA8`, not the inherited `0x88`.
The PAT decoder reads 24 bytes at `+0x88` and six at `+0xA0` for format
version 4 and later. The historical `PatRecord88` type name is retained.
Its constructor `466E20/300` matches with all 13 body relocations, including
its `memset` of `0xA8` bytes. The associated 57 bytes of unwind code and
60 bytes of metadata match with all 10 relocations. This layout change
cold-replayed 286 affected units before the loader was accepted.

## Effect PAT allocation and tree balancing providers

The existing effect loader translation unit supplies 23 additional exact SDK
owners (2,224 bytes and 33 code relocations). These cover frame allocation,
fill/copy/backward-move loops, vector range cleanup, and group-tree iterator,
node and rotation helpers. Node insertion `4573F0/509` includes the complete
length-error path and all 12 code relocations. Its 35-byte unwind code and
44-byte metadata match with six relocations, without separate credit.
Only the 23 new units were cold-replayed.

## Fighter resource initialization

`46C0B0/381` is exact with all 17 relocations. It passes the real character
name/palette and three container references to the PAT reader at `4679E0`,
then initializes waves, spells, the portrait, back textures, and cutin. The
native TH123 receiver offsets replace the earlier inherited offsets. Only
this root and the existing same-TU cutin loader were cold-replayed. None of
the called PAT or wave bodies gains credit from this caller.

## Effect PAT frame vector and group tree providers

Six direct SDK dependencies are exact from the existing effect loader object:
frame insertion `4235D0/880`, range erase `4234C0/126`, copy construction
`423A50/203`, group deque map growth `4659F0/341`, group tree erase
`439E00/695` and pair insertion `457BE0/185`. The vector copy includes its
rollback and terminal INT3; tree erase reaches its shared normal epilogue.
The 2,430 body bytes contain 60 relocations. Three associated EH regions
match in full (377 bytes, 24 relocations) and earn no separate credit.
The sources and toolchain were unchanged; only the six new units were
cold-replayed.

## Complete effect PAT resource load

`43B460/2608` is exact through normal and early-return cleanup, with all
72 code relocations. The 112-byte unwind/handler and 84-byte metadata
sections match with 17 further relocations. The original parser uses
260-byte path buffers and a 28-byte optional frame payload. Version 5+
reads independent scaled values at `+08/+0C`; previous versions reuse one
value. The loader keeps the original group chains, alias lists and
per-frame file reads.

Four direct providers also match: the real file-resource owner constructor
`414CD0/9`, frame-vector count assignment `423B20/256`, group-tree lookup
`43F2F0/105`, and group placement copy `423EC0/117`. The assignment and
placement copy verify their own associative EH, without separate credit.
Shared EffectManager, FrameData and FileReader header changes required
cold replay of 380 new or affected units, selected through include and
recipe dependencies. No whole-inventory replay. All receipts matched; ten
linked receipts retain the earlier builds of the shared FileLoadingContext
artifact path.

## Replay slot allocation and uninitialized construction

The strict-GS vector translation unit also supplies nine verified callees
(722 B and 29 relocations): size, allocation and length throw, range destroy,
allocator destroy, the uninitialized move/fill adapters, and the actual
uninitialized copy and fill. Both construction loops (`42E320` and `42E470`,
162 B each) retain their inline rollback and external unwind paths. These
and the vector length throw have 359 associated EH bytes and 24 relocations,
verified without separate credit. Ordinary fill `42E2F0` and backward move
`42E440` remain unaccepted.

## Replay slot vector count assignment and insertion

The genuine VC8 `std::vector<FixedSlotEnvelope>` growth instantiation matches
`42E8F0/218` and `42E5D0/786` with scoped `strict_gs_check(on)`. This
reproduces the native cookies and register allocation without changing the
slot type or inserting padding. All 39 code relocations and all 19
relocations in the 285 associated EH bytes are verified. Insertion includes
two inline catches and a separate unwind funclet, so the oracle checks both
in the same owner. No additional credit was taken for EH. The replay and
session callers refer to the dedicated provider rather than emitting their
own default-profile bodies. Ten targeted units and ten EH tests passed.

## Complete replay recording save

`42B2D0/575` is exact, with all 21 relocations and the complete 57-byte
unwind/handler and 44-byte xdata sections (seven more relocations). It
normalizes the directory separators, checks the directory, writes the version
and timestamped header, and serializes each selected slot. The save and load
owners share the native header/slot layout. The serializer now uses the real
`CFileWriter` type. Both observed callers of `40D350` pass the module path
object in ECX; the path splitter is now a member with the same verified body.
Only the 31 affected/new owners were replayed; all 23 defined object literals
across their translation units were also checked. No EH or ABI aliases earn
separate coverage.

## Complete replay recording loader and slot storage

`42EAC0/872` is exact through the final seven bytes omitted by the native
analysis inventory: it cleans up on a failed slot read and jumps to the
shared epilogue. The pinned VC8 code matches all 38 relocations. The 73-byte
unwind/handler and 60-byte xdata sections match with all 11 relocations,
without separate credit. The path, header variant and slot count checks,
per-slot read, and sequence/frame publication are part of the same owner.

The slot envelope uses the native flat layout with naturally aligned scalar
pairs. The copy constructor copies words; the custom assignment still copies
side bytes separately. Six exact helpers cover vector clear, erase, copy and
destroy plus envelope copy construction and destruction. Existing assignment,
serialization, deserialization, and session configuration were replayed with
the shared type. All twelve defined literals across the five affected objects
were checked. The vector growth owners were verified separately above.

## Fixed replay slot deserialization

`42D7F0/359`, called by the native replay loader at `42ED62`, is exact with
all three external relocations. The complete reader uses the virtual file
read slot, appends both side payloads, clears the private payload and rejects
its length above `0x40000000` before appending it. The serialized layout is
shared with the accepted `42B0C0/526` writer; both owners and the two object
literals were verified. The outer replay loader was accepted separately above.

## Checked short-deque copy construction

The genuine short deque copy constructor at `42DCE0/254` is exact with all
8 relocations. Its root COMDAT includes the normal return, inline catch at
`42DDCC`, and compiler terminal INT3 at `42DDDD`. The catch rolls back with
`_Tidy` and rethrows. Associative handler `84DCE0/27` and xdata `879574/88`
match with seven relocations; both defined literals also match. Only the new
constructor was cold-replayed, with no separate credit for the catch or EH.

## Checked short-deque mutation and growth

The SDK insertion callees are now exact: pop back/front `42A5C0/23` and
`42AB10/52`, checked iterator subscript `42AB50/96`, push front/back
`42CA80/122` and `42CF90/119`, and map growth `42C920/344`. Map growth
calls the checked pointer-array allocator `44DC00/91` and deque length
throw `479090/118`; both are exact through the compiler's terminal INT3.
These eight bodies total 965 B with 27 relocations. The length throw also
verifies 35 B of associative cleanup/handler code at `851CC0` and 44 B
of xdata at `87CED8` (six relocations); these earn no additional credit.
Its handler entry is eight bytes into the handler section, after the
string unwind funclet. Both EH modes pass the same targeted test suite.

## Checked short-deque assignment and range helpers

The VC8 `std::deque<short>` assignment instantiation at `42DBB0/297`
also emits complete range erase, const iterator add, copy/copy-backward,
their dispatch and element loops, and the range insert wrapper. The ten
owners are 1,917 B with 45 relocations. The mutable and const iterator
entry aliases (and const vs. mutable copy) retain their typed COFF
relocations without crediting duplicate native addresses. Both literals
emitted in the assignment TU were verified separately against native data.
The genuine range wrapper at `42DB50/88` was verified first. The full
bidirectional insertion body `42D010/1818` is now also exact, including its
inline catch funclets at `42D288` and `42D5CF` and all 55 code relocations.
The two associative sections (`84DC90/27` handler and `8794BC/140` xdata)
match with nine further relocations and no separate owner or byte credit.
The opt-in oracle also verifies both defined literals; seven positive and
negative tests cover the accepted shape and rejection of malformed evidence.

## Checked deque access and vector range erase

Cold VC8 COFF verifies four SDK owners in `src/library/CheckedSequenceAccess.cpp`:
short deque begin/end `42AA60/46` and `42AA90/46`, front `42AAC0/71`,
and unsigned vector range erase `40E240/90`. The native short deque
assignment calls both iterator providers, and the battle input paths call
front. Score defaults calls the vector erase on the unlocked music ID
vector. All six relocations to the checked-iterator failure and secure move
providers match; no iterator aliases are counted as extra owners.

## Character-object list size check

The `std::list<CharacterObject *>::_Incsize` specialization at `47D030` is
complete 160-byte ordinary `/GS` COFF, distinct from `4029D0/165`. It retains
the native eight relocation sites. Separately verified all 79 bytes and six
relocations of its cleanup/handler/FuncInfo in the fresh object; those bytes
are not credited as new owners. Both defined literals match. Only this new
unit was cold-replayed. Private associated proof:
`.analysis/resource-handle-providers-next/character-list-growth-proof.json`.

## Direct3D device reset

`415100/281` is exact through both listener passes and all normal/failure
returns. The observed call sequence enters the lock, notifies loss, releases
the existing swap chain, resets/reacquires the device chain, notifies reset,
and leaves the lock. The audited 27 relocations include 22 concrete backend
member references, three Kernel32 calls and two checked-iterator calls.
The existing texture query also cold-replayed in the updated graph. All eight
texture contract tests passed; unrelated groups were not replayed.

## Direct3D texture-size query

`405200/148` is exact in the genuine VC8 `/GL /GS` graph. The real backend
object owns the `+04` critical section, the typed lookup is referenced at its
actual CIL entry, and each COM call is retained byte for byte. All five code
relocations and both defined literal values passed. The binder, token lookup,
and backend lifetime code supply context but are not credited as exact.

Because linked routing/receipt scripts changed, only the 17 linked units
were cold-replayed; no COFF units were rebuilt for this change. All 67 tests
across the four linked contract suites passed.

## Input-selection and session accessors

Thirteen new normal COFF units add 122 complete callable bytes and 14
relocations. `43E010` confirms the `7EC` stride of the two profile slots at
`898868`; `43E020` clears the selected input pointer and puts `-2` into the
source byte. `43E060` returns the counter subobject at cluster offset `38`,
while `43E080` tail-calls the exact `40A8E0` source accessor. The input/config
and session globals are bindings, not newly reconstructed initializers. Only
the new owners were cold-replayed; all four defined literal occurrences in
the two affected objects were verified separately.

## Linked resource-list size check

`4029D0/165` is the real VC8 `std::list<unsigned>::_Incsize`. The ordinary
SDK build emitted 160 B; the separate `/GL /GS` instantiation linked with
file/CSV SDK providers emits the native aligned EH frame and all eight
relocations. The exact 79-byte handler/data/cleanup graph is folded with
`_Xlen` in the target; the 17-byte `list<T> too long` literal is independently
verified in COFF and the actual PE. The eleven affected file units were cold
replayed (1,698 B, 64 relocations), and 29 mutation/contract tests passed.

## Resource-list and string SDK providers

Six normal COFF owners over two checkpoints: list node factory `415530/51`,
list teardown `402420/72`, SDK character allocation `4028F0/84`, secure
character move `4028C0/33`, character traits compare `405560/142`, and
std::string byte comparison `405C70/110`. These add 492 complete callable
bytes and 11 relocation sites. The full teardown includes the sentinel
release and final null head store beyond its earlier 60-byte boundary;
character allocation includes the terminal throw trap. Only the new and
translation-unit-affected owners were replayed. The handle recycle and
list size-check owners remain unaccepted.

## Startup error dialog and integer throw

The file-check helper `409550` calls the User32 `MessageBoxA` import with a
null window and `MB_OK`, then throws an `int` zero. Both startup call sites
pass a message and caption. The complete 45-byte COFF body includes the
terminal `INT3`; the remaining three CC bytes align the next function. Only
this unit was cold-replayed. All three code relocations and the associated
63 B primitive ThrowInfo/catch/type records (four relocations) matched;
the data is not counted as an owner.

## Linked SDK logic_error constructors and deque length throw

The existing file-loading CIL graph already produces the full SDK string
constructor `401670/107`, copy constructor `4017A0/113`, and string-row `_Xlen`
helper `410430/124`. The COFF schedules were not promoted. `_Xlen` ends in
the `CxxThrowException` call plus its terminal `INT3`, with four following
alignment bytes. Only this fixed owner uses that proof; returning roots retain
their RET/CFG oracle.

In addition to 344 exact B and 18 code relocations, the proof checks three
complete 79 B GS/EH regions, 425 B of vtable/RTTI/throw records (39 metadata
relocations), and actual linked exception providers. The checked-string dtor
and `length_error` copy were separately cold-replayed as COFF owners in the
preceding checkpoint. Only the new and affected file units were cold-replayed
(10 units, 1,533 B, 56 relocations); all 28 file graph tests passed.

## SDK logic_error virtual providers

The checked string deque instantiations already emit the genuine SDK
`std::logic_error::what` (`4016E0`, 14 B), scalar deleting destructor
(`4016F0`, 71 B), and ordinary destructor (`401740`, 50 B). Only the three
newly registered units were cold-replayed: 135 B and seven relocations.
The two vtable slots at `857604` were also checked (8 data bytes, no extra
coverage). Constructors remain nonexact and were not registered.

## Checked string deque insertion and removal leaves

The native range body at `4108A0` identifies SDK `push_front` (`4110C0`, 92 B)
and `pop_front` (`411120`, 80 B); the latter works alongside `pop_back`
(`4103D0`, 85 B), called in the back-insertion cleanup. The front push calls
map growth, operator new and the accepted placement constructor. Each pop
inlines checked-string teardown and calls operator delete only for heap storage.
Three new complete owners (257 B, five relocations) and both existing owners
in `src/assets/StringRowOperations.cpp` passed selected cold replay. The range
wrapper and its bidirectional body remain unaccepted.

## String-row allocation and SDK exception providers

The genuine VC8 SDK `_Allocate` instantiations for deque elements (`410600`,
97 B) and the block map (`4106E0`, 91 B) also emit the exact `bad_alloc`
destructor (`401630`, 11 B), scalar deleting destructor (`401640`, 36 B),
and copy constructor (`402950`, 25 B). The first terminal `INT3` after
`CxxThrowException` belongs to each full allocation COMDAT; the remaining CC
runs are alignment. Both allocation inventory bounds were extended by one.
The two small exception entries omitted by Ghidra are tracked in the exact
ledgers, not counted as additional Ghidra candidates.

Only these five units were cold-replayed (260 B, 17 relocations). The associated
274 B of vtable/RTTI/throw data, all 24 metadata relocations, and the complete
15 B `bad allocation` literal independently match; no data or CRT dependency
is credited as an additional function. Private data audit:
`.analysis/string-row-allocation-next/accepted-closure.json`.

## Complete profile/score defaults and owning-string primitives

Four complete owners add 3,186 callable/owned bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Profile default bindings and 80 decks | `4358C0` | 372 |
| ScoreData default maps/records and publication | `4329E0` | 2,384 |
| Actual std::string byte assignment | `402200` | 193 |
| Actual std::string byte append | `408620` | 237 |

The real extern-template member declarations and separate explicit instantiation
TU restore native owning-string call boundaries. Actual std::basic_string types,
reference returns and RET8 contracts are preserved; no fake view, ABI replacement,
forced-inline attribute, padding or machine bytes are used. Both provider bodies
are independently whole-byte exact. Source organization is a reconstruction,
not a uniquely recovered original declaration arrangement.

Score defaults uses the actual `7EC` profile temporary, 20 character maps and
complete 24-byte records at `1A4`. Native signed deck keys, CSV-load success guard,
difficulty/key filtering, duplicate suppression, zero counters, legacy import,
flag/column resets, refresh and initialized publication remain in native order.
The source's missing CSV-success guard explained the initial 2,368-byte candidate;
the complete guarded function matches 2,384 bytes through the final RET.

All 112 EH-code bytes and 84 metadata bytes also match, with 17 relocations and
the actual two cookie checks. The five-byte local CSV destructor is checked with
no extra credit. Only four new and 19 header-affected units were cold-replayed:
23 owners/6,155 bytes/216 relocations, 11 objects/25 defined literals. Current
hashes, complete new boundaries and existing related EH/static data all pass
independent audit. No all-unit replay or compiler/comparator/profile change ran.
Evidence: `.analysis/score-defaults-next/accepted.json`.

## Full 80-deck profile lifetime and native guide rendering

Three complete owners add 464 callable/owned bytes: profile constructor
`42F880` (192 B), destructor `42F940` (205 B), and guide render `443260` (67 B).
Construction and destruction establish the actual 80-deque array: 20 characters
times four decks, stride `14`, offset `1AC`, total profile size `7EC`.
The actual handle type and InputBindings blocks preserve every native store.

The two complete EH code/funcinfo pairs add 296 separately verified bytes and
24 relocations. Actual global CInputManagerEx/base RTTI and vtable add 192 B/16
relocations; the affected replay constructor's unwind payload adds 137 B/11
relocations. Associated 5/30-byte input destructor helpers also match, with no
extra function credit. The existing 27-byte input constructor keeps its native
unit/address while its nominal symbol now names the canonical global class.

Guide rendering now matches the actual single virtual draw at `(0, 464)` and
native alpha/mode handling. The previous unaccepted two-draw/456 body was
contradicted by TH123 bytes. Every one of the 90 COFF-defined literals across
34 affected objects has a verified native byte witness after this correction.

Only new/affected units were cold-built: two new profile roots plus 55 header
dependents, followed by the guide TU's three existing owners and new renderer.
The 58 unique owners total 11,694 callable/11,723 owned bytes and 521
relocations, including eight internal ones. All current source/object hashes
and complete new boundaries pass independent audit. Unchanged older receipts
retain a frozen manifest whose individual recipes equal the current ones.
No all-unit replay, comparator change, fake string ABI or owner shrinking was
used. Evidence: `.analysis/profile-defaults-next/accepted.json`.

## Memory codecs and bounded linked-PE oracle

Two complete authored wrappers add 304 callable/owned bytes: encoding `409A10`
(153 B) and decoding `409AB0` (151 B). Actual GL/LTCG produces the original
EBP/eight-byte-aligned stack from ordinary z_stream source; the plain COFF
157/155-byte hypotheses remain rejected. All six actual provider REL32 calls,
two PE HIGHLOW pointer sites, and the complete read-only `1.2.3` literal match.
Native early failures still skip End; four-argument cdecl contracts are intact.

The real upstream zlib 1.2.3 provider graph is pinned by size, Git blob and
SHA-256, with original notices/license retained. The compiler, linker, three
additional libraries, headers, CIL/COFF objects, DLL, MAP and source inputs are
captured in the cold build receipt. The provider/library bytes add no coverage.
The DLL is never executed. No stubs, forced unresolved linking, source padding,
fake ABI, fabricated COFF or masked address operands are used.

The new bounded oracle derives complete owners from actual MAP/export/CFG,
checks every relocation/literal and rejects unsupported source/control-flow
contracts. Sixteen tests on modified copies of the linked output pass. Only
the two new roots and save/raw-flag COFF dispatch regressions were cold-built:
four owners, 1,465 bytes and 46 relocations. All current hashes, native owner
boundaries, COFF literals and save EH/RTTI pass independent audit. The original
COFF comparator and old profiles are unchanged; no all-unit replay ran.
Evidence: `.analysis/ltcg-codec-next/accepted.json` and [ORACLES.md](ORACLES.md).

## Story-event publication, key clearing and set providers

Six complete owners add 465 callable/owned bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Story-event publication | `431C20` | 66 |
| Record-key clearing | `42F740` | 50 |
| Unsigned-set recursive node deletion | `42F340` | 53 |
| Unsigned-set lookup | `42F780` | 105 |
| Unsigned-set insertion | `430450` | 185 |
| Raw replay-version flag | `43DC10` | 6 |

Publication preserves two complete DWORD arguments/RET8, offline guards,
aggregate and per-event masks, actual refresh `431250` and accepted save
`42FA10` in native order. It has no TH105 dirty-byte or event-14 additions.
Clearing operates on the actual set at `198` and restores its sentinel/count.
The set providers use ordinary source instantiations, checked unsigned key
comparisons and the actual allocator. The six-byte getter returns the raw AL
flag from `88291C`, shared with the accepted header-code provider.

Only these six and 19 affected units were cold-replayed: 25 complete owners,
3,720 bytes, 128 external plus one recursive internal relocation, nine objects
and 12 literals. All boundaries, branches, following CC and cold hashes passed
independent audit. The affected lifecycle EH, save EH/RTTI and global zero/CRT
storage were rechecked in full. Music recipe inputs now include the actual
header and shared hash source. Evidence: `.analysis/score-progress-next/accepted.json`.
No shared compiler profile or comparator changed; no all-unit replay ran.

The full 2,507-byte refresh routine remains unaccepted. Four-byte enum vectors
reproduce the native nonscalar fill/append/insert providers, unlike the current
int hypothesis, but the whole refresh still differs in erase inlining and size.
The private provider evidence adds no coverage and does not uniquely establish
the original nominal type. Public vector layout is unchanged pending complete
implementation and associated verification.

## Complete score persistence and file-writer lifetime

Seven complete owners add 1,297 callable/owned bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| ScoreData persistence | `42FA10` | 1,155 |
| Byte-buffer destruction | `42EE30` | 17 |
| File-writer destruction | `4077D0` | 21 |
| File-writer write | `4077F0` | 35 |
| File-writer last-write size | `40D170` | 4 |
| File-writer scalar-deleting destruction | `407840` | 45 |
| Current replay-header code | `43DC20` | 20 |

Natural C++ preserves the real serialization order, mutable 20-character loop
bound, full 24-byte records, 512 KiB buffers, compression call and reverse/XOR
output. The header flag is the actual byte at `88291C`; the provider preserves
the complete integer return. Buffer cleanup clears the cursor before delete[],
retaining the real normal return beyond the inventory's false boundary.

Only these seven and nine ScoreData-header affected units were cold-replayed:
16 complete owners, 2,777 bytes, 111 root relocations (45 new), nine literals
and seven objects. All owner boundaries, branches, following CC and cold input
hashes pass independent audit with the unchanged strict comparator. Evidence:
`.analysis/score-persist-next/accepted.json`.

Associated EH code (51 B), unwind/funcinfo (60 B) and writer vtable/RTTI (115 B)
also match in full, including 22 relocations. The COFF weak external's actual
fallback supplies the scalar-deleting vtable target. These 226 bytes add no
function coverage. Writer seek is an existing accepted 25-byte reader alias;
it was checked without duplicate credit. No unproven writer-constructor,
loader or codec implementation is registered. No all-unit replay ran.

## Spell display callback and ScoreData global startup/exit

Three complete owners add 266 callable/owned bytes: indexed callback `4366E0`
(234 B), global initialization `8556C0` (22 B), and global destruction `855DA0`
(10 B). Only these three and the same-TU six-byte getter were cold-replayed:
four owners, 272 bytes, 12 relocations and seven defined literals in two objects.
All complete boundaries/following CC and cold hashes passed the unchanged oracle.
Evidence: `.analysis/spell-display-next/accepted.json`.

Display uses actual TH123 record resources `54/5C`, the original four float
cells, name-based width capped at 272, and both real CSprite virtual slot `10`
calls with seven DWORD arguments/RET28. The pointer-only display view allocates
no record and preserves the callback's full two-int/RET8 interface.

The actual global ScoreData definition also reproduces 740 zero-initialized
bytes and the natural eight-byte BSS alignment before native object `89A248`.
The source CRT relocation resolves exactly to the original initializer pointer
at `85732C`. Its constructor call, `atexit` registration and destructor tail
jump are all exact. This separately verified data adds no function coverage.

The complete 1,672-byte loader candidate retains six actual unequal SIB bytes
and receives zero credit. Its full ordinary-delete cleanup is retained beyond
the automatic inventory boundary. Rejected controls and complete relocated
comparisons are preserved in `.analysis/score-load-next/CURRENT.md`.

## Complete ScoreData construction and destruction

The constructor `441070` (351 B) and full destructor `440DB0` (446 B) add 797
callable/owned bytes. The latter ends at the real RET at `440F6D`, retaining all
cleanup after the inventory's falsely non-returning `free`. Natural C++ uses
ordinary container lifetimes and clears only initialized byte `00`. Genuine
`/GS` reproduces native cookie `8943B8` setup and the EH handlers; `/GS-` emits
339/434-byte rejected controls. No shared compiler profile was changed.

The two complete 148-byte associated EH code sections and two 108-byte
funcinfo/unwind sections are separately byte-exact, with all 46 relocations
resolved consistently. The 512 associated bytes receive no extra ledger credit.
Native auxiliary erase proves four-byte elements. Unsigned DWORD representation
for `7C/8C` retains the second cleanup family, while primary signed-index buffers
use the first. The covered lifecycle behavior does not uniquely recover the
original nominal C++ typedef; physical offsets, operations and every byte agree.

Only these two and the five existing ScoreData-header units were cold-replayed:
seven owners, 1,448 bytes and 60 root relocations. All seven defined literals
across five objects, full RET/following-CC boundaries, and all cold input hashes
pass independent audit with the unchanged comparator. Evidence:
`.analysis/score-lifecycle-next/accepted.json` and `eh-exact.json`.

## Score observations and native record layout

Two complete owners add 350 callable/owned bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Sequence-result counter update | `42F5E0` | 159 |
| Observed-count and maximum update | `42F680` | 191 |

Natural C++ preserves the original checked-vector iteration, including every
invalid-parameter call and the self-owner check. All 20 new external relocations
match. Only these two and the three existing ScoreData-header units were cold
replayed: five owners, 651 bytes and 30 relocations. Complete boundaries,
following CC, cold input hashes and all four defined literals across four
objects were independently checked with the unchanged oracle. New owners have
no tables or EH payload. Evidence: `.analysis/score-observations-next/accepted.json`.

Both routines bypass nonzero game mode/session option two, select a vector at
`1A4 + selector * 10`, and compare keys at record `00/08`. They update the first
match only: sequence counter `0C`, or update counter `10` followed by the signed
maximum at `14`. Full constructor reads independently confirm the actual set
at `198` and the 20 vector records at `1A4`; the inherited header is corrected.

The lifecycle investigation preserves a complete 446-byte destructor beyond
the inventory's false 117-byte non-return boundary. Its 351-byte constructor
and 446-byte destructor candidates reach zero root-byte differences under
native `/GS`. The initial associated EH vector-family mismatch was withheld
at this checkpoint and subsequently resolved as recorded above; no per-site
symbol substitution is used to force two native families into one type.

## Card readiness, selection and ScoreData accessor

Three complete owners add 301 callable/owned bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Card entry readiness | `468E80` | 141 |
| Current-card selection | `468DE0` | 154 |
| Static ScoreData accessor | `43DF50` | 6 |

Only these three new units/two new TUs were cold-replayed. Existing source,
shared headers, compiler profile and comparator were unchanged. All ten
external relocations, both COFF-defined literals, complete RET boundaries,
following CC and cold input hashes passed independent audit. No owner contains
tables or EH payload. Evidence: `.analysis/card-readiness-next/accepted.json`.

Readiness preserves the actual signed-byte count/index, unsigned WORD cost,
weather-two discount and minimum-one clamp, including the repeated real deque
lookup on the unclamped arm. Two explicit success returns retain the target's
AL results and branch order; the OR-expression and negative-guard controls
remain rejected. Selection keeps the native nonzero-count gate and full DWORD
source token. It records the two `34C` keys and signed card ID through the real
three-int score method, resets the effect at receiver `+3EC`, and invokes the
actual InfoManager indexed callback with two ints and RET8.

The accessor returns the address `899F60` without an indirection or allocation.
It does not establish the inherited ScoreData layout, which these new sources
never dereference. Dependent statistics/callback functions were independently
read in full and remain imported. The 346-byte consumption candidate retains
59 unequal bytes and receives no new coverage.

## Capped resource, scalar refresh and guard-crush providers

Three complete owners add 325 callable/owned bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Capped resource adjustment | `468B00` | 59 |
| Scalar modifier table refresh | `468B50` | 78 |
| Guard-crush damage | `4691F0` | 188 |

The first two live in `CollisionResourceState.cpp`; guard crush lives in
`CollisionGuardCrush.cpp`. All five new external relocations match. Only these
three and the 32 existing runtime-header units were cold-replayed: 35 owners,
9,349 owned bytes, 263 external and eight internal relocations. The independent
audit verifies full native boundaries, following CC, all original tables/tail
jumps, cold input hashes and all 34 defined literals across 18 objects using
the unchanged oracle. No new owner contains tables or EH payload. Evidence:
`.analysis/collision-gates-refine-next/accepted.json`.

Capped adjustment uses signed level/limit bytes and signed amount arithmetic,
the actual control-`7CC` gate, and VC8's genuine `__min` intrinsic for 500.
Scalar refresh walks both complete 32-byte tables through the receiver's
unsigned-character representation. It keeps negative baseline entries zero;
nonnegatives become four under override `56E` or retain their baseline value.
The explicit zero-extended local preserves the native branchless selection.

Guard crush retains each original signed comparison and narrowing store,
borrows 500 only with a positive card level, reduces timer `8971CC` using
integer multiplication/division under weather seven, emits effect 160 at
`xEC/yF0 + 100.0`, and advances the queue. Its effect declaration preserves the
real full DWORD argument slots/RET20; the byte facing is naturally promoted.
The full 198-byte queue provider was independently read but remains unaccepted.
Rejected general-hit, selector and queue candidates add no coverage.

## Hit multipliers, resource steps and forwarded-hit pair

Four complete owners add 1,331 callable/owned bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Snapshot/base hit multiplier | `463F50` | 342 |
| Live-frame hit multiplier | `463D90` | 435 |
| Signed-byte resource-step consumption | `463A00` | 149 |
| Forwarded-hit pair application | `47B1D0` | 405 |

Natural first builds match all 26 new external relocation sites. Selected cold
replay passed these four, the 26 prior shared-header units and two affected
animation-wrapper TU units: 32 owners, 9,024 owned bytes and 266 relocations
(258 external, eight internal). Full boundaries, following CC, original tables
and external tail jumps, and all 31 defined literals across 16 COFF objects were
independently verified using the unchanged oracle. No new owner contains tables
or EH payload. Evidence: `.analysis/collision-quantity-next/accepted.json`.

Both multiplier functions preserve their actual float stores and promoted-float
double cells. The snapshot function uses signed `1B4` life before the signed
`18C` index / source table `6A4`, prepared-frame flags and owner status multipliers.
The live function uses frame `158` and applies current life `184` after the status
multipliers, retaining both real flag-`1000` control arms. Bit `10` multiplies
0.925f; no rounded double-decimal replacements or manual instruction padding
are used to force agreement.

Resource consumption retains the real signed-byte request/RET4 and signed
200-point word arithmetic, then invokes InfoManager slot `18` with three ints.
Normal/story tables resolve that slot to the already accepted `47EB70`/`481760`
providers; their complete code confirms RET12. The forwarded pair keeps its six
real arguments/RET18, conditional dynamic multiplier, exact resource recovery
predicate, native short health-credit overwrite, Windows min/max clamp, virtual
terminal marking and statistic factor `55C`.

The existing 42-byte forwarding wrapper now names the actual phase provider and
verified pointer views. Its two target addresses remain `47B1D0` and `8985E4`;
its same-TU 37-byte wave dispatch also remains exact. Their recipe inputs and
caller binding were updated without additional function credit. Other private
collision candidates remain rejected and receive no new coverage.

## Complete outcome A/B, resource exhaustion and exchange reset

Four complete business functions add 1,886 callable/owned bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Outcome path A | `47BF90` | 840 |
| Outcome path B | `47C2E0` | 678 |
| Resource-exhaustion outcome | `47B370` | 275 |
| Hit-exchange scratch reset | `4799B0` | 93 |

All 38 new external relocation sites match. Only these four and the 22 existing
shared-header units were cold-replayed: 26 owners, 7,614 owned bytes and
236 relocations (228 external, eight internal). Native boundaries, following CC
and all defined literals across 12 COFF objects pass independent audit through
the unchanged comparator. No new owner contains tables or associated EH payload.
Evidence: `.analysis/collision-hit-refine-next/accepted.json`.

The outcomes retain TH123's target-owner `558` health reduction, source `56D`
terminal gate and repeated current-frame byte `48` recovery checks. Path A uses
three distinct recovery arms and a signed scaled/narrowed frame `34` quantity;
path B and exhaustion use raw signed frame `34` for deferred half-quantity
subtraction. Signed-short float conversion fixes A's rejected 870-byte control:
the genuine `_ftol2_sse` call restores the native scheduling and complete 840 B.
The source introduces no manual bytes, padding, volatile or synthetic ABI.

Exhaustion conditionally invokes real signed-byte `consume(1)` before exchange
reset, result/frame output assignment, owner flag `4AD:4`, window `4BA4000`,
resource forwarding and event/effect/reset. The full 149-byte external consume
provider confirms the argument and RET4, adding no acceptance credit. Exchange
reset uses the existing InfoManager indexed-entry view and actual `8985E8`
global, snapshots target health and resets owner accumulators/factor before
calling entry `16C + signed player350*34`.

Full general-hit, selector, resource and geometry candidates remain private and
unaccepted. The new boolean-selector and shared-PAT-leaf controls also reject;
size gaps and partial byte matches do not add coverage.

## Outcome dispatch, frame quantities and normal terminal marking

Four complete owners add 544 callable / 574 owned bytes:

| Function | Entry | Callable / owned B |
| --- | --- | ---: |
| Outcome switch dispatch | `47C590` | 446 /476 |
| Signed frame quantity `1C` | `464A80` | 37 /37 |
| Signed frame quantity `20` | `464AB0` | 37 /37 |
| Normal-manager terminal marking | `481AA0` | 24 /24 |

All 28 new relocation sites match: 20 external, eight same-section. Selected cold
replay passed these four and the 18 prior shared-header units, totaling 22 owners,
5,728 bytes and 198 relocations. All complete owned bytes, following CC intervals
and defined literals across eight TUs were independently checked through the
unchanged comparator. Private proof: `.analysis/collision-hit-next/accepted.json`.

The switch includes its actual two-byte `8BFF` compiler alignment and seven table
entries at `47C750`; no source padding or table bytes are pasted. The source uses
the existing action virtual slot `08` and scratch receiver at fighter+4, with
explicit low-byte consumption of the full-EAX grounded predicate. Both quantity
providers call the base-quantity function, multiply its x87 result by the signed
frame word and tail-jump directly to the real `_ftol2_sse` conversion helper.

The phase's pointer-only receiver view now models the real vptr and ordinal
unused slots, preserving every offset. Normal constructor `438720` publishes
`8588EC`, whose slot `2C` is `481AA0`: mark fighter `574` only outside mode 8.
Story bootstrap `4387E0` publishes `858934`; its `480080` override is distinct.
These TUs emit no new receiver object or vtable.

Complete general-hit (`47AA50`) and selector (`469F70`) candidates still reject
at 1,900 vs 1,910 B and 634 vs 642 B. Their full relocated owners, literals,
field assertions and rejected controls remain private. The size gaps do not
measure actual mismatching bytes; no partial coverage is claimed.

## Collision leaf outcomes, ownership and resource deduction

Four complete owners add 579 callable/payload bytes:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Frame-flag pair outcome | `47B5D0` | 143 |
| Group-B leaf response | `47B6F0` | 93 |
| Compound ownership change | `465100` | 245 |
| Response-resource deduction | `47A9E0` | 98 |

All 11 new external relocations match. Selected cold replay passed these four
plus 14 existing units sharing the expanded collision runtime header: 18 owners,
5,154 bytes, 170 relocations. Independent native-boundary and CC-gap checks,
complete direct-call binding checks and all defined literals across the five TUs
also pass. No tables, hidden EH payload or unrelated cold replay is involved.
The unchanged oracle and cold receipts are retained in
`.analysis/collision-leaves-next/accepted.json`.

Group-B returns success immediately for equal owners, preserving both extents
and counters. Otherwise it checks the source flag and overlap, invokes the
other object's real ownership provider, increments the source counter and resets
extents. The provider uses ordinary self-tail recursion through parent `174`,
then updates the root and its immediate children, reversing facing `104`, copying
source `16C/170`, and incrementing `1A0`. It preserves alias-sensitive source
reads rather than snapshotting them or recursively visiting all descendants.

Resource deduction retains the actual two-DWORD-argument contract. Inclusive
signed action 500..599 and positive `4C8` shift the signed amount by repeat count
minus one; its low word subtracts from signed `49E`, which clamps below zero.
Signed recovery `4A2` is compared against the complete second argument before
the low-word store. No invented short ABI or code-generation padding is used.

Unaccepted group-A leaf, candidate-flag and geometry experiments remain private
with complete-owner rejections in `.analysis/collision-leaves-next/`. A two-byte
opcode mismatch in the otherwise equal 144-byte leaf still grants zero credit.

## Collision response providers and root assignment

Six additional complete owners, 1,150 callable/payload bytes, are accepted:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Fighter attack gate and outcome dispatch | `47C770` | 234 |
| Group-B clash selection | `47B750` | 237 |
| Group-A compound wrapper | `47C990` | 213 |
| Group-B compound wrapper | `47CA70` | 247 |
| Positive-Y/state-window predicate | `46A200` | 53 |
| Root clash-result assignment | `464F70` | 166 |

Natural C++ in `CollisionResponses.cpp` and `CollisionResultPropagation.cpp`
passes all new 38 relocation sites. Selected cold replay also covers the eight
prior shared-header units: 14 complete owners, 4,575 bytes, 159 relocations. All
following CC intervals and every defined literal in the three COFF objects were
verified through the unchanged oracle. No switch or associated EH is hidden.

The predicates use independently verified TH123 fields, including actual window
`4BA` rather than the old legacy `49E` view. Compound clash codes reach the root
and update its immediate child list. A tail-recursive source emits the exact
parent walk. Explicit distinct 800/1000 checks and early guard returns preserve
original scheduling; the 226/220/168-byte controls remain rejected private inputs.
The real bool clash return and full-EAX predicate return are reflected in both
provider declarations and existing caller bindings; the latter caller keeps its
observed low-byte test with an explicit cast. No adjusted receiver or synthetic
stack parameter was introduced. Private native/cold proof is retained in
`.analysis/collision-response-next/accepted.json`.

## Collision families and compound-hit result propagation

Seven further complete functions are accepted, totaling 1,865 callable/payload B:

| Function | Entry | Whole B |
| --- | --- | ---: |
| Family-1 object-clash dispatch | `47CB70` | 686 |
| Family-2 against family-1 dispatch | `47CE20` | 525 |
| Candidate against fighter resolution | `47C860` | 302 |
| Result/counter propagation to compound object and children | `465020` | 218 |
| Standard child-list iterator inequality | `44DAE0` | 41 |
| Standard child-list iterator dereference | `464DD0` | 36 |
| Standard child-list iterator postfix increment | `464E00` | 57 |

The extracted `CollisionPhaseRuntime.hpp` shares the verified receiver prefixes.
Two ordinary C++ TUs implement the four runtime functions; VC8 emits the three
actual STL helpers from genuine checked-list iteration. Selected cold replay
passed all seven new units and the affected existing phase: 3,425 bytes and 121
external relocations. Every complete owner and outside-owner CC interval, plus
all defined literals in both COFF objects, was independently checked. No tables,
associated EH payload, handwritten thunks, masks or trimmed code are involved.

TH123's snapshot/live slot gates are signed >0. Result propagation has a real
source-pointer argument and preserves the original compound receiver, copying
result `190` and counter `196` and applying the captured snapshot/live difference
to every member's own snapshot. The initial 296-byte resolver hypothesis used
an incorrect no-argument/child receiver; the native 218-byte provider establishes
the corrected contract, restoring all 302 caller bytes. Dependencies and cold
provenance are in `.analysis/collision-family-next/accepted.json`.

## Attack/projectile collision phase

The complete 1,560-byte phase at `47D0D0` is accepted from
`src/battle/CollisionPhase.cpp`, with all 50 external relocations and both manager
virtual calls verified. Only this new unit was cold-replayed. Native owner end
`47D6E8`, eight following CC bytes, all defined literals and actual slot-24 list
getters in all 21 primary roster manager tables were independently checked.

TH123 introduces parent-link `174` handling before the unparented candidate
paths, owner player `350`, manager `6F8`, cached state bytes `574/575` and deferred
life clamping to `[1,max]`. Negative deferred guard settlement preserves the
original low-word arithmetic. All argument-consuming instructions in the complete
188-byte guard provider support the local short view, without changing stack
slots or the existing imported int views elsewhere. Original nominal spelling
is not asserted. Source uses genuine checked STL iteration and Windows min/max
operations; no padding, handwritten machine code or relocation mask is present.

The original 1,543-byte control was rejected. Correct branch order, clamp source
expression and low-word negation produce all 1,560 original bytes. The 2,138-byte
preparation callee remains independently nonexact at 160 unequal bytes; four
ECX-only calls in this accepted phase add caller evidence, not callee credit.
Local native/cold evidence: `.analysis/collision-phase-next/accepted.json`.

## Auxiliary sprite replacement and handle recipe repair

Complete auxiliary replacement `466670` is accepted: 344 callable/payload bytes,
ten external relocations, no tables or EH payload. The natural source is
`src/battle/AnimationAuxiliaryReplacement.cpp`. Actual TH123 arithmetic proves
frame stride `A8`, subscript `[0]` and signed frame prefix fields; the prior owner
view incorrectly declared `88`-byte frames. The pointer-only frame/sequence views
now match this provider. Width/height survive the texture lookup in their native
registers, while texture X/Y spill. Texture setup and pivot/scale/angle stores
then match every original byte.

Selected cold replay passed this unit and all 84 prior units transitively including
the changed auxiliary header. It exposed a stale existing handle-release recipe:
the old TU no longer emitted the declared specialization. Restoring the original
natural body to `src/characters/CHandleManagerRelease.cpp` and updating the recipe
recovers its complete 170 bytes/seven relocations without adding unit credit.
Both TUs' entire defined-literal inventories were verified by the unchanged
comparator, as were native boundaries and following CC gaps. Provenance and failed
source controls are in `.analysis/auxiliary-replacement-next/`.

## Animation object normal and scalar destruction

The genuine destructor at `423230` (53 B) and compiler-generated scalar deleting
destructor at `47E4B0` (73 B) are accepted from
`src/characters/AnimationObjectDestruction.cpp`. All nine relocations and every
byte compare exactly. The source uses genuine `delete` on the existing auxiliary
wrapper, followed by automatic member destruction; no vptr stores are authored.
The construction header now types pointer `154` to that checked wrapper.

Selected cold replay passed both new and eight prior shared-header units:
769 bytes and 33 relocations. Native complete boundaries, subsequent 11/7 CC
alignment intervals, real vtable slot zero and the sole 15-byte COFF literal
were independently checked. Associated CharacterObject/AttackObject constructor
EH bundles were rechecked and remain exact. Evidence is retained in
`.analysis/animationobject-destructor-next/accepted.json`.

Actual TH123 auxiliary allocation/replacement is `466670`, not the stale
`45CD70` reference comments in older headers. The independently decoded 344-byte
provider allocates `108` bytes and stores the CSpriteEx wrapper at owner `154`;
it adds no exact-unit credit. AttackObject normal destruction remains private:
its `_Tidy` inlining difference persists with the resolved base implementation.

## Attack object construction and list sentinel

Three complete functions are accepted, totaling 343 callable/payload bytes and
eight external relocations:

| Function | Entry | Whole B |
| --- | --- | ---: |
| AttackObject constructor | `46B7F0` | 287 |
| Compiler-generated scalar deleting destructor | `46B730` | 30 |
| Standard pointer-list sentinel allocator | `609410` | 26 |

The new TU is `src/characters/AttackObjectConstruction.cpp`, using `/O2 /GS /GR
/EHsc /MT`. The real list at `178` constructs after the animation base and before
the constructor body. A genuine 40-byte `memset` initializes the ten DWORD words
at `320`; field `348` follows the two flag stores independently. Direct repeated
scalar assignments were two bytes short and are retained only as a rejected
private control. All recovered fields have physical offset assertions.

Cold replay passed all three new units and the five prior units sharing the
construction header: all 643 bytes and 24 external relocations. The independent
constructor EH code (35 bytes) and metadata (44 bytes) also match with all six
relocations; no associated-unit credit is added. The unchanged comparator
verified the sole 15-byte COFF string literal against the target, including NUL.
Complete native owners and following CC intervals were independently checked.

The normal AttackObject destructor remains external: its private natural model
is 358 versus 296 bytes because list cleanup over-inlines. No extent was trimmed
and no padding, assembly or replacement ABI was added. Its rejection and the
accepted constructor provenance are in `.analysis/attackobject-destructor-next/`.
This checkpoint leaves the older separate battle/AttackObject.hpp model intact.

## Character object normal destruction

The complete normal destructor at `4ADAA0` is accepted: 145 callable/payload B,
seven external relocations and zero unequal bytes. Its new TU is
`src/characters/CharacterObjectDestruction.cpp`, compiled with the native `/GS`
profile. Genuine packet-array and renderer deletion precede automatic base
cleanup; the renderer reuses the existing nonpolymorphic 0x54-byte runtime view.

Removing blanket `throw()` from the construction hierarchy and keeping only the
imported AttackObject destructor's `__declspec(nothrow)` summary preserves the
native EH state and cookie. The four prior units sharing that header were
cold-replayed with the new destructor: all five passed, totaling 300 bytes and
16 external relocations. No unrelated or full replay was run.

A supplemental audit relocated and compared all 35 independent generated EH code
bytes, all 44 metadata bytes and their six relocations. The main's full boundary
and its following 15 CC alignment bytes were independently re-read. Associated
sections add no extra function credit; the comparator remains unchanged. The TU's
complete defined-literal inventory is the 15-byte `bad allocation` string, which
the existing comparator verified against `870F7C` including its terminator.

Private evidence: `.analysis/characterobject-destructor-next/accepted.json` and
`promoted-associated-audit.json`; cold result: `.analysis/exact/characterobject-dtor.json`.
The Attack constructor/destructor remain external providers. The no-throw summary
models the observed caller permission, not the behavior of an arbitrary throwing
custom invalid-parameter handler.

## Character object construction and virtual destruction

Four complete shared functions passed strict comparison and new-only cold
replay, adding 155 callable/payload B and verifying all nine external relocations:

| Function | Entry | Whole B |
| --- | --- | ---: |
| CharacterObject constructor | `4ADCC0` | 78 |
| CharacterObject scalar deleting destructor | `4ADB40` | 30 |
| CharacterObjectExBase destructor | `4ADB60` | 11 |
| CharacterObjectExBase scalar deleting destructor | `4ADB70` | 36 |

`src/characters/CharacterObjectConstruction.cpp` contains two ordinary C++
definitions: the constructor and an empty virtual destructor. VC8 emits both
scalar deleting destructors naturally from the real virtual hierarchy. Their
conditional flag-mask-1 delete, returned receiver and RET4 are compiler output.
The constructor preserves zero-handle-at350 before lifetime34C=1, calls the real
AttackObject constructor, and clears the packet/render fields, two bookkeeping
words and health words with the original vptr/store order.

The isolated `th123::construction` prefix views retain checked physical offsets
and the actual RTTI ancestry. Original primary vtables have 17/19 slots; ExBase
first adds the two pure spawn interfaces. Allocation spans remain separately
modeled by the roster pools. The base Attack constructor and CharacterObject
normal destructor remain independently read external dependencies; these four
accepted callers do not establish those providers as reconstructed. Function
owners contain no jump tables or literals; referenced vtables were independently
read and bound. RTTI and vtable data have separate verification scopes.

Only these four new units were cold-replayed, sharing one new translation unit.
Existing headers, compiler profile and comparator are unchanged. Native and
cold provenance: `.analysis/characterobject-construction-next/accepted.json`.

## Inclusive action-range query

The complete signed action predicate at `469F50` is now accepted: 28 callable/
payload B, no calls, relocations, literals or tables. It reads signed word `13C`
and returns full-EAX one for `[95,99]`, zero otherwise. Its two Patchouli816
callers consume AL; the provider defines all of EAX.

Natural VC8 C++ was added to `src/battle/FighterObjectQueries.cpp`. Selected
cold replay passed the new unit and both existing queries sharing that source.
No other cold replay was run. Following four CC bytes lie outside the complete
callable. Local native and cold evidence:
`.analysis/patchouli-shared-query-next/accepted.json`.

## Fighter queries and layout scalar publication

Four complete shared functions passed strict comparison and selected cold replay,
adding 82 callable/payload bytes:

| Purpose | Entry | Whole B |
| --- | --- | ---: |
| Signed action range `[50, 150)` | `469EF0` | 28 |
| Surface result combined with byte `4C4` | `463530` | 23 |
| Background layout scalar setter | `4294C0` | 10 |
| Global scalar publication forwarder | `439470` | 21 |

The new source is `src/battle/FighterObjectQueries.cpp`. The two scalar helpers
were already implemented in unchanged translation units; their complete owners
are now registered and verified. Grounded input always calls the independently
accepted surface test before reading byte `4C4`, then combines the normalized
full-EAX result with the byte's zero test using bitwise AND. The action predicate
uses signed word comparisons and returns full-EAX zero or one. Existing caller
declarations that consume only AL were not changed.

The publisher ignores its incoming receiver and forwards to the global layout
at `898600`, whose setter writes the float at `+40`. All three relocation sites
were independently resolved and replayed. These four functions own no tables.
Only these four new units were cold-replayed; no shared header, profile or
comparator changed. Local native evidence is indexed by
`.analysis/tenshi-shared-query-next/accepted.json`.

## Object motion and shared spawn helpers

Seven further complete helpers are accepted, totaling 2,045 callable/payload B:

| Purpose | Entry | Whole B |
| --- | --- | ---: |
| Ellipse/ribbon heading and magnitude | `48C650` | 248 |
| Six-segment hue conversion | `48C750` | 553 |
| Ping-pong motion and periodic child spawn | `48C980` | 452 |
| Ping-pong initialization | `48CB50` | 323 |
| Heading toward related target | `48CCA0` | 314 |
| Shared unparented/parented spawn forwarding | `59B6C0` / `5B8ED0` | 78 / 77 |

The five motion units passed selected cold replay, then the two new forwarding
units passed their selected cold replay. No existing source, shared header,
profile or comparator changed, and no all-unit replay was run. All 50 external
relocation sites and every COFF-defined literal in the five motion helpers are
resolved and verified. These helpers own no switch tables; their complete RET
boundaries and following outside-owner alignment were independently read.

The ribbon helper computes length from the scaled **unrotated** vector. The
rotated coordinates round separately before atan2; their length is not reused.
Real double partial products preserve the observed call and square/add order.
The hue helper uses signed phase modulo 360 and double arithmetic followed by
natural unsigned-byte conversion; it needs no hand-emitted conversion code.

The initializer's virtual slot `+0C` targets `4652A0` in independently read
AttackObject/CharacterObject/SakuyaObject/RemiliaObject primary vtables. Its one
DWORD argument load feeds only `TEST AX`, `STORE AX` to `13E`, and a decrement
loop tested through AX; upper bits have no reachable consumer. A local `short`
sequence view therefore models the independently established word contract,
while retaining the real four-byte stack argument/RET4. It restores the six
remaining call-setup byte differences. This does not uniquely recover the
original nominal source declaration. The existing shared `int` view has the
same low-word sequence behavior and was not changed.

All 42 examined roster Object primary vtables share spawn slots `44/48` at
`59B6C0/5B8ED0`. The wrappers forward complete DWORD argument slots through
owner `398` -> manager `6F8`, with related `16C` and parent zero/self. The typed
manager interface calls real slot `04` and returns the new object pointer.
Downstream managers store facing/layer bytes; that does not establish the
original nominal formal widths of the DWORD-preserving forwarding wrappers.
Cold-replay records are in `.analysis/exact/<unit>.json`. Each source investigation
has its corresponding ignored `.analysis/object-*-next/` directory; the
initializer's accepted candidate is `object-motion-init-next/word-sequence/`.

---

## Adjacent animation and object helpers

Seven additional complete functions are accepted: animation color dispatch
`439040` (315 callable /332 owned B, including its four-entry switch table and
alignment), crop setup `438FC0` (88 B), position-based stage height `439360`
(65 B), and the four object helpers `48CDE0/48CE30/48CE90/48CF60`
(66/86/200/82 B). Their pinned-profile cold replay passed, together with the
12 existing units affected by the animation-frame header and StageGeometry TU.
Every relocation and COFF literal uses the unchanged strict comparator.

Independent TH123 reads establish that phase 4 at `48CE30` clears index `194` and
returns 1 while preserving phase `190` and counter `396`; only phase 8 increments
the counter. The common owner link in `48CE90/48CF60` is `364`, distinct from
the roster object link `398`. Color dispatch supports 0/1/2/3; the TH105 five-mode reference does
not apply unchanged. Crop source offsets are signed WORDs at frame `C/E`; height
lookup rounds with double 0.5 and clamps the two outer bounds.

Two other complete animation transform hypotheses remain private at
`.analysis/animation-render-transforms-next/`:438E00 (439 B) and439190 (456 B).
Each has the same five-byte FILD/PUSH-EDI ordering mismatch as its already
nonexact TH105 reference; all subsequent bytes agree. This is not acceptance.
The reference's prior local/type/LTCG experiments and the independent TH123
stack-equivalence audit are linked in
`.analysis/adjacent-leaves-next/render-scheduling-audit.md`. Do not repeat that
grid or publish these functions as exact.

---

## Legacy import and corrected spell/loading providers

Eight new whole functions add 1,420 callable/owned bytes: legacy score import
`4308B0/937`, resource-group ctor `431D40/118`, spell-map sentinel allocation
`42F3C0/55`, real reader dtor/read/size/scalar-dtor
`40D120/21`, `40D140/35`, `40D180/13`, `40D190/45`, and loading render
`41F5E0/196`. All 57 new relocation sites and defined literals are exact.

The old `4C` record caused one constructor byte mismatch at the sentinel NIL
write. Independent CSV instruction stores recover the real scalar widths and
fields through `50`; handles are `54/58`, row `5C`, total `60`. Native allocation
is `74`, NIL is `71`, and key/record pair is `64`. The corrected owning type
also replaces the display callback's separate pointer view. No padding or
unproven container supplies the missing bytes.

The importer preserves native reverse/XOR/decode, unsigned-set imports,
existing-key maximum merges, and skipped common/record data. Genuine inline
CFileReader implementations, a canonical 260-byte INI type, and the shared
8-byte score buffer close the providers without substitute ABIs. The existing
17-byte buffer destructor and four-byte/25-byte reader aliases add no duplicate
coverage. Complete import/resource EH and reader RTTI/vtable: 416 B/36 relocs
exact, separately uncredited; old save/defaults associations rechecked.

A broader literal audit found a stale, unaccepted TH105-like loading renderer
with `448.0f`, which has no native read-only witness. Native CLoadingSV vtable
slot 2 points to `41F5E0`; the complete 196-byte function draws the base sprite
at zero, then a second sprite with opposite signed phases at `(582,446)` and
`(605,428)`, with mode 2/1. The corrected natural C++ is independently exact.

Only eight new plus 77 existing header/TU dependents were cold-replayed.
The six scene-TU owners were repeated after the loading correction. Whole
boundaries, both loading RET paths, following alignment, every relocation,
all 146 emitted literals in 43 objects and cold input hashes are independently
audited in `.analysis/score-legacy-next/accepted.json`: 85 unique owners,
27,120 callable /27,662 owned bytes, 1,052 relocations. Earlier cold receipts retain the
exact frozen manifest and unchanged per-unit specifications. No full replay,
shared compiler/profile/comparator change or original game-data edit occurred.

---

## Complete spell CSV parsing and native record providers

Seventeen whole owners add 6,096 callable/owned bytes and 175 relocations.
The main all-record and selected-ID resource parsers are `437D50/1777` and
`437460/2127`. Their exact C++ preserves every parsed field, real texture calls,
16-record composite batches, reverse handle assignment, and no-resource path.
Both complete owners include the branch emitted after the normal RET; its
final instruction jumps back inside the owner. Following alignment is outside
coverage: 15 CC before `438450` and one CC before `437CB0`, respectively.

The corrected `60`-byte record now models three WORDs at `40` and three bytes at
`46` as arrays. Native copy grouping independently supports this model: the
implicit constructor becomes exact `4367D0/231`, while six standalone scalar
fields generated 247 bytes. The CSV stores and all parser instructions remain
exact. This does not uniquely establish original nominal declarations. The
actual record and key-record destructors `42F590/71`, `42F830/71` are accepted;
const/nonconst pair destructor ICF does not add duplicate credit.

Other accepted providers: map find/decrement/insert/node insertion at
`42F490/105`, `436370/137`, `4371C0/185`, `436FC0/509`; map rotations
`42EFC0/78`, `42F050/82`; signed-short set sentinel/find/insert/range erase/dtor
`4364D0/55`, `4365B0/109`, `436D80/189`, `436EF0/201`, `437280/52`; and
texture-handle deque append `417510/117`. The actual 52-byte set destructor
extends beyond the inventory's false 36-byte non-return cut, through normal
free/zero/RET. No owner is shortened to fit a candidate.

An ordinary inline checked-back implementation closes the all-record parser's
two remaining commutative operand bytes. The selected parser uses standard
`deque<unsigned>::back`. Real owning-string extern-template declarations
supply native call boundaries. No forced attributes, explicit record-copy
recipe, fake ABI, assembly, padding, masks or compiler/oracle change was used.

The complete four EH code/data pairs are independently exact: 234/253/79/79 B,
645 B total with all 56 relocations. Real cleanup providers are checked against
native unwind call destinations with one consistent binding per symbol;
associated bytes add no extra function coverage. Old defaults EH and the prior
import/resource/reader associations are rechecked. Only 17 new plus 46 existing
shared-header/TU dependents were cold-replayed: 63 whole owners, 26,237 callable
/26,779 owned bytes, 974 relocations and 130 defined literals in 31 objects.
All source/input/object/manifest hashes match their cold receipts. Private
exact-body, boundary, literal and cold-hash evidence:
`.analysis/spell-parser-next/accepted.json`.

---

## Canonical CSV ownership and complete string/cleanup functions

Five complete owners add 594 callable/owned bytes: `40F7A0/245` output-string
read, `40FBB0/67` checked field iterator, `40FFD0/125` nested rows tidy,
`4101B0/152` string row tidy and `431E40/5` CsvReader destruction. All 21 new
relocations and defined literals match. Existing integer read `40F6A0/249`
changes only its source-facing symbol to the canonical member and adds no
coverage. The arrow/dereference iterator ICF alias is checked without counting
its shared native bytes twice.

The real 30-byte CsvReader owns a nested deque and two checked iterators.
Its standard construction/destruction replaces a duplicate class, an opaque
field view and four manually initialized derived readers. Both resource
parsers, score defaults and default-deck loading remain whole-function exact.
Call bindings now name the genuine STL cleanup provider, not an invented
clear-method entry. String output is a normal void reference member with
natural conditional branches; all eight native callers ignore EAX. Entire
callee bytes and RET4 preserve the actual physical ABI. The unique original
nominal return declaration is not claimed.

Four changed caller EH contexts and related record-copy/map-insert contexts
remain exact: score defaults 196 B/17 relocations, spell group 645 B/56, and
default-deck 165 B/15, totaling 1,006 B/88. Full cleanup providers are rechecked
with the actual canonical CsvReader destructor. Associated data adds no new
coverage; the independently registered five-byte destructor is counted once.

Only five new plus 19 affected units were cold-replayed: 24 complete owners,
9,681 bytes, 305 relocation sites and all 24 defined literals in five objects.
All cold hashes, new-owner branches/RET/tail-jump boundaries and following CC
are verified in `.analysis/csv-closure-next/accepted.json`. No full corpus
replay or shared compiler/profile/comparator change ran. Native private ABI
row advance and stream parsing remain explicitly unaccepted; no code stubs or
register declarations bypass their genuine CIL context requirements.

---

## File buffers, natural private CSV entries and linked-context validation

Seven complete functions add 1,034 callable/owned bytes and 31 relocations:
plain loading `419970/234`, encoded loading `419A60/267`, CSV dispatch
`408AB0/140`, reader-owner open `40D1E0/213`, CSV reset `40F950/151`, buffer
cleanup `4055F0/14`, and reader-owner cleanup `40D1C0/15`. The last is ordinary
COFF; the other six arise naturally from a real `/GL /GS /LTCG` source graph.
The 14-byte buffer destructor ends at `4055FD`; both following CC bytes are
alignment, not callable code. Every owner includes all instructions and pointers.

The actual file/package/CSV implementations and real container/global/CRC
providers close the graph. No stubs, assembly, register ABI declarations,
synthetic COFF, forced padding, masks or shortened candidate owners are used.
Full GS handler/cleanup/FuncInfo pairs match for both loaders (79 bytes each,
shared native ICF region). Mutable role initial bytes, real imports, all ten
virtual slots and their complete providers, and all 8,192 CRC table bytes are
independently verified. Associated/provider bytes receive no extra coverage.

The separate `file-loading-v1` linked contract pins the source/include closure,
actual CIL and provider COFF, DLL/MAP, scripts, compiler/SDK headers and static
C/C++ runtimes. The additional `libcpmt.lib` is pinned in the file input lock;
existing COFF/compiler/codec contracts are unchanged. It refuses altered code,
providers, literals, pointer coverage, EH, globals, callers, MAPs and stale inputs.
All 25 new focused mutation tests and 16 preexisting codec tests pass.

The real CSV caller (176 source/170 native) and its differing GS handler are
frozen witnesses for private edges, explicitly unaccepted. Its 44-byte EH table
and eight-byte cleanup match separately. CSV parse (575 callable/635 owned),
package opening (356 native), and global startup/cleanup remain unaccepted.
Whole-game linking/execution and nominal startup RTTI are not established.

Only seven new plus 30 affected units were cold-replayed, 37 complete owners,
11,315 bytes, 352 relocation sites. All 64 defined literals in 22 COFF objects
and every cold source/object/input hash match. Existing associated CSV/defaults/
spell contexts remain exact (1,006 B / 88 relocations). No full corpus replay.
Private native boundaries, complete output, provenance and limitations are in
`.analysis/file-buffer-next/accepted.json` and `CURRENT.md`.

---

## Complete CSV load caller and full EH closure

One complete owner adds 170 callable/owned bytes and seven relocations:
`CsvReader::load` at `40F370`. Its complete 27-byte GS handler, eight-byte
FileBuffer cleanup and 44-byte FuncInfo/unwind data also match, 79 bytes and
six relocation fields, without extra coverage. Both normal returns and all
calls/addresses match. The function ends at `40F41A`, followed by six CC bytes.

The stream source now calls the real `std::string::clear()` member. Ordinary
extern-template declarations and a normal SDK provider TU preserve observed
public end/insert/string-row-push/tidy boundaries. This produces the native
private parser entry convention naturally and closes the caller's previously
unequal stack/register layout. No custom ABI, code stub, forced attribute,
source padding, masks or machine bytes are used. Both tidy providers remain
complete 152/125-byte exact in the new object, seven relocations; no duplicate
credit. The other three normal SDK bodies differ and remain unaccepted.

Earlier frozen nonexact caller/handler hashes are removed from the input lock
and verifier. All private file/CSV entries are now qualified through exact real
caller/cleanup code. EH comparison is unconditional; there is no partial-handler
option. Public and private function extents, mutable data, vtables and complete
virtual providers, CRC tables, all normal-object literals and provenance remain
fully checked. The stream parser is still unaccepted, source583/native635 owned
bytes. Package opening and global startup/cleanup also remain unaccepted.

Only one new plus six affected linked owners were cold-replayed, seven roots,
1,189 bytes and 38 relocation sites. All eight defined literals in seven normal
COFF objects match through the unchanged literal verifier. All 25 updated
mutation tests pass with complete-caller refusal checks. No unrelated cold
replay, shared-header change, compiler/COFF profile change or COFF oracle change.
Private complete boundaries, provider checks, provenance and recorded source
controls: `.analysis/csv-stream-next/accepted.json` and `CURRENT.md`.

---

## Whole checked-string end and erase members

Three complete SDK owners add 478 callable/owned bytes and eight relocations:
end `40FE10/90`, iterator range erase `40FD00/257`, and offset/count erase
`4022D0/131`. Their full native owners end at `40FE6A`, `40FE01`, `402353`,
followed by six, fifteen and thirteen genuine CC bytes respectively. All
instructions, branches, normal returns and named calls match. No owner is
shortened and no relocation is masked.

End and range erase use actual CIL SDK member instantiations with a real normal
COFF offset-erase provider. Offset erase is separately registered once through
COFF; the identical linked provider is checked completely without extra credit.
The native `_String_base::_Xran` identity at `7FB93A` is independently supported
by its invalid-string-position string and std::out_of_range construction/throw;
`memmove_s` retains its existing verified native binding. No SDK body is copied
or rewritten, and no fake ABI, code stub, byte source, forced attribute or inert
padding is introduced.

The fixed `string-iterators-v1` contract validates both SDK recipes before using
the existing direct-call/RET/CFG/literal PE proof, extracted without relaxing its
checks. Codec validation and the separate file-loading rules are unchanged.
Every normal-object defined literal and the full actual read-only CIL literal
match. Receipts pin source/header/provider/object/DLL/MAP/script/library and
compiler/SDK header inputs; no comparison DLL is executed.

Only three new plus nine affected linked owners were cold-replayed: twelve
whole functions, 1,971 bytes and 54 relocation sites. All 42 defined literals in
19 normal COFF objects and every current cold hash match. All 13 new SDK,
16 codec and 25 file mutation tests pass. The ordinary COFF oracle and shared
headers/profiles are unchanged; no full corpus replay occurred.

CSV stream parsing remains unaccepted, as do the rejected private separate-clear
and explicit begin-first-helper controls. These two iterator roots have their
own real CIL recipe and do not establish an exact parser, complete CRT, authored-
only coverage, or a linked runnable product. Private native boundaries, provider
identity, full comparisons, provenance and remaining controls:
`.analysis/csv-sdk-next/accepted.json` and `CURRENT.md`.

---

## Complete checked-string insertion and provider code closure

Four complete owners add 674 callable/owned bytes and 14 relocations: iterator
insert `40FC00/244`, offset/count/character insert `410250/253`, character fill
`4104B0/88`, and checked const-iterator add `4105A0/89`. The final three are
ordinary SDK member definitions instantiated by `String28Insert.cpp`. Their
observed public member boundaries close the natural CIL iterator insert. Every
instruction, branch, return and call field matches without masks, owner cuts,
handwritten SDK code, ABI shims, forced attributes or inert padding.

The fixed string contract now accepts three CIL owners. All four real normal
providers, including previous offset erase, match complete native bodies and
all 11 relocation fields: 561 bytes total with no duplicate credit. The actual
DLL provider bytes also match the compiler-produced COFF after all actual named
MAP call resolutions, with exact normal object ownership, complete extents and
alignment, and no unaccounted PE relocation. Object/source provenance alone is
not substituted for checking actual linked provider code.

Only four new plus two affected SDK roots were cold-replayed: six functions,
1,021 bytes /20 relocation sites. Fifteen focused tests pass, including new
mutations of all insert-provider definitions and actual DLL provider code.
An initial test launch overlapped the cold build and saw temporary missing
objects; it was rerun sequentially after the cold process completed, without
relaxing any verification rule. All current hashes and defined literals match.

Shared PE body/dispatcher/replay scripts, compiler profiles, headers and the
COFF oracle are unchanged; no codec/file graph or full-corpus cold replay ran.
CSV stream parsing is still unaccepted (583 source/635 native owned bytes),
and these independent SDK owners do not establish a runnable reconstructed
product. Full boundaries, actual object/DLL provider proofs and provenance:
`.analysis/csv-insert-next/accepted.json` and `CURRENT.md`.

---

## Complete string-row push and GS placement construction

Two complete SDK owners add 188 callable/owned bytes and six relocation sites:
row push `40FB10/91` and placement construct `410670/97`. They arise naturally
from actual SDK template instantiations in `StringRowOperations.cpp`, `/GS`.
The row function includes the full three-byte RET4 at `40FB68`, ending `40FB6B`
with five CC bytes. Earlier unaccepted 89-byte row notes were a return-operand
counting error; native inventory already said 91. No accepted ledger extent was
truncated and no byte mismatch was hidden.

The complete constructor EH code/data also match: 17-byte placement-delete
cleanup plus 27-byte GS handler plus 44-byte FuncInfo/unwind data, 88 bytes and
six relocations. The actual SDK placement delete's one-byte RET matches at
`40B170`, without new coverage. No handmade SDK implementation, ABI shim, empty
stub, forced attribute, source assembly/bytes or inert padding is introduced.

The normal CSV provider in the actual file graph now compiles with `/GS`,
preserving the native 97-byte constructor instead of its 84-byte normal
`/GS-` instance. All seven existing file owners remain complete exact. Both
new bodies and the full 88-byte constructor context also match in the actual
DLL, with complete function/funclet/handler boundaries, real call identities,
read-only data and all five relevant HIGHLOW fields accounted for. Associated
provider/EH bytes add no duplicate credit.

Only two new plus seven affected owners were cold-replayed: nine functions,
1,377 bytes and 44 relocation sites. All ten defined literals in eight normal
objects and every current cold source/input/object/artifact hash match. All
25 existing file refusal tests pass after the build completed. No shared header,
compiler/default profile or COFF oracle change, SDK iterator/codec rebuild or
full replay. Private complete boundaries and constructor code/data/actual-DLL
proof: `.analysis/csv-deque-next/accepted.json` and `CURRENT.md`.

The 341-byte growmap controls still differ by 35 bytes of save/call scheduling;
an extern length-error control emits 357. Stream parsing remains 583/635 owned
source/native bytes and unaccepted. None is admitted by length alone, caller
similarity, masks, source attributes or shortened owners.

---
