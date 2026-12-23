# TH123 comparison and acceptance

The COFF byte oracle is `scripts/compare-coff-function.py`. It verifies the
private target's pinned identity before comparing a selected COFF function.

An exact unit covers its declared callable extent and complete owned payload,
including switch jump/index tables. The comparator resolves same-section and
external DIR32/REL32 relocations, checks declared bindings, and compares every
resulting byte. COFF-defined `__real@`, `__xmm@`, and `??_C@` literals must match
the resolved PE bytes as well. Extra trailing COMDAT bytes may only be genuine
compiler alignment accepted by the comparator.

`config/match-units.toml` records the compiler recipe, source inputs, symbol,
target address, callable/payload extents, and external bindings. The matching
CSV row and generated progress reports must agree with this manifest.

```bash
python3 scripts/replay-exact-units.py --unit UNIT_NAME
```

Replay cold-builds selected COFF or linked-PE units with the pinned compiler and writes local
results and input digests to `.analysis/exact/`. Zero byte differences over the
complete payload are required. A probe's structural match, matching COFF length,
normalized disassembly, or matching subset is not acceptance. Never infer
switch case values from physical block order: resolve the actual dispatch table.

`scripts/owner-diff.py` is a navigation aid for unfinished owners, not part of
the oracle: it normalises relocated operands and branch targets.

Public CI checks metadata consistency and generated reports without the private
target. It cannot establish byte exactness. Existing ledgers record accepted
local results; a fresh local replay establishes the current selected build.

Exact units do not by themselves establish a linked runnable game. Whole-product
linking, data/resources, runtime behavior, and portability remain separate work.

## Checked design rendering and lookup (`design-render-v1`)

`scripts/design_render_pe.py` replays eleven complete CDesignBase and SDK
owners. The graph uses `src/ui/DesignBaseRender.cpp` as CIL and the real
SDK instantiation in `src/library/UiDesignObjectTree.cpp` as ordinary COFF
for the checked find boundary. An actual SDK insertion in a separate CIL
object retains value-node allocation and private iterator decrement. None
of these private helpers is exported or replaced, and the insertion itself
receives no exact credit.

The verifier checks the native CDesignBase RTTI and seven slots at `857A30`,
complete MAP/CFG extents, export identities, return stack pops, 49 named
call and tail relocations, and both generated SDK literals. It requires
exact linked lookup providers and checks the decrement's two terminal
jumps to the actual CRT failure handler. It compares all virtual-call
instructions verbatim and rejects absolute operands, PE relocations, and
EH outside this contract. `scripts/test-design-render-pe.py` exercises
in-memory mutations of the linked witness.

## Design rectangle-vector construction (`design-loader-v1`)

The genuine `CDesignBase::load` call retains VC8's private rectangle constructor
at `40C920`, including its `RET 0Ch` ABI. The ordinary SDK instantiations in
`src/library/DesignRectangleVector.cpp` establish allocation, fill and tidy
boundaries; the caller and its file and drawing providers are context only.
The verifier checks all 163 body bytes and five named relocations, the catch
through its terminal trap at `40C9D4`, the cookie-checking handler, and all
88 bytes of associated exception metadata. It verifies the linked caller and
native call at `40B3F3` without giving the nonexact loader any coverage credit.

`python3 scripts/replay-exact-units.py --unit design-rectangle-vector-construct`
rebuilds the full bounded caller graph against the locked PNG/zlib inputs and
the real texture manager. `scripts/test-design-loader-pe.py` rejects mutations
to the constructor, callee binding, catch trap, handler, unwind state, map
ownership and enclosing caller. Folded SDK providers are not counted again.

## Script cursor and deque dereference (`script-command-v1`)

`src/battle/ScriptNextCommand.cpp` and the separate VC8 SDK instantiation in
`src/library/ScriptCommandDeque.cpp` replay `405AC0/104` and `405C20/73`.
Compiling the SDK provider as CIL with `/Ob0` keeps the real checked call and
allows the compiler to select its private EAX receiver. Both bodies must match
in the same graph, through their full CFG and all seven named direct calls.
`scripts/test-script-command-pe.py` exercises call, body and ownership mutations.

## Checked scalar-vector growth and access (`select-vector-v1`)

The real VC8 SDK instantiations in `src/ui/SelectScalarVector.cpp` produce
exact linked push `40DFC0/110`, single insert `40E1B0/143`, fill insert
`40E330/475`, checked access `40C410/95`, and throw owners `413E90/124`
(length) and `40C660/124` (range). The ordinary SDK inputs keep the
insertion and four-byte allocation boundaries and the aligned throw
frames. The fill insertion calls the actual shared `_Allocate` entry;
its previously credited folded peer is not counted again.

`scripts/select_vector_pe.py` checks all 39 body relocations, all three
generated literals, each throw's terminal trap, 79 associated EH bytes and
213 bytes of exception metadata per throw. Four independent leaves use
ordinary COFF. In-memory controls cover wrong callees, return stack cleanup,
the traps, literal bytes, and ThrowInfo.

## Texture manager lifetime (`texture-manager-lifetime-v1`)

`src/assets/TextureManagerLifetime.cpp` defines the typed, initially empty
owner at native `89FF08`. The separate COFF guard destructor at `401870`
verifies the saved lock pointer and named `LeaveCriticalSection` import;
texture acquisition and lookup use the same guard, but their bodies remain
uncredited. VC8 registers the manager's static initializer and emits
its exit callback; neither is written as a source shim. The linked proof
checks ten owners (960 B), both complete flat RTTI graphs and vtable
slots, all cache writes, and registration in the CRT initializer range.

The constructor `4052A0/193` verifies all three unwind states (120 B of
EH code and data, ten bindings). Normal destruction `405370/98` inlines
both vector cleanups; its deque cleanup retains a private ESI receiver.
The ordinary list and generation-vector inputs preserve the genuine SDK
boundaries. The shared list, vector and lock bodies are compared again
as supporting edges, without additional byte credit.

`src/ui/DesignBaseCleanup.cpp` calls the real typed storage's release
method from `src/assets/TextureManagerRelease.cpp`. This preserves the
native `40BE50/310` cleanup and `405110/115` release, including the cleanup's
out-of-range tail and the cache's Direct3D device-slot relocation. The
recycler is rechecked without duplicate credit. The lookup and the
specialized range-error body in this image are context, not new matches.

## Constant-count pointer-list growth (`font-markup-v1`)

`src/assets/TextFontMarkup.cpp` retains the real font-color insertion at
`411A30` as caller context. Its VC8 pointer-list growth helper `408710/154`
keeps ECX for the list and specializes the increment to one, so it has no
stack count. The native design loader also calls this folded owner. The
proof includes eight body relocations, 79 EH bytes and 213 bytes of
exception metadata. The 51-byte node allocation provider is checked again
without claiming the font-color caller or a folded alias.

## Number drawing and orientation startup (`number-render-v1`)

The real CDesignNumber virtuals `40B280/55` and `40B2C0/63` retain the
private `4148E0/95` value-dispatch entry. It calls the ordinary exact
integer provider or the linked fractional renderer `414A80/581`. All five
fractional tile calls resolve to the genuine `CTile::render`, which is
context only; its whole body is not yet exact. Texture binding `405190/107`
matches using the actual Direct3D C vtable slot for the populated-handle
path, including all three device loads and the checked lookup edge. The
lookup and float-angle helpers remain uncredited context.

The same build checks the orientation/PRNG constructor `4097D0/177` and
its compiler-generated CRT init tail `8551F0/5`. It verifies the complete
CRT registration, the actual cosine table and PRNG storage, and all table
and seed writes. The original pi literal is `3.1415926535`, not the nearest
double approximation to pi. Twelve authored literals are checked directly
against the pinned PE, alongside 33 body relocations across these seven roots.

## VC8 exception handling COMDATs

The opt-in `coff_eh` unit verifies a complete root code COMDAT and the
associative handler and xdata sections declared by VC8. Supported layouts
are `inline-catch` (catch funclets inside the root section), `unwind`
(unwind funclets preceding the handler in its own section), and
`inline-catch-unwind` (both). Associated bytes,
bindings and object literals are verified without separate function or byte
credit. Discardable `.debug$F` frame records are not runtime EH sections.

```bash
python3 scripts/replay-exact-units.py --unit checked-short-deque-insert-bidirectional --unit checked-short-deque-length-error --unit replay-slots-insert-count
python3 scripts/test-coff-eh.py
```

## Bounded linked-PE acceptance

`scripts/linked_pe.py` and `scripts/compare-linked-function.py` handle the two
memory-codec wrappers whose native aligned frames require actual `/GL /LTCG`.
The COFF comparator and its profiles are unchanged. The codec contract
rejects other sources, switch payloads, indirect calls/jumps, EH,
unqualified address operands and unaccounted bytes. Extending it requires
explicit new contracts and negative tests.

The cold builder compiles the unmodified, hash-pinned zlib 1.2.3 provider graph
as real COFF, compiles the authored wrapper TU as CIL, and runs the pinned VC8
linker with the pinned static CRT and Kernel32 import library. It uses the same
TH123 Wine prefix and heavy-tool lock. No provider stubs, absolute function
symbols, source alignment tricks or fabricated COFF are used. The output DLL
is inspected without execution; provider/library bytes receive no root credit.

Function ownership comes from the real MAP and matching PE export. The entire
span to the next MAP function, excluding only fewer than 16 trailing CC bytes,
must equal the declared size and close through a fully accounted CFG/RET.
Every external E8 is resolved through its actual named linked provider. Every
in-owner PE HIGHLOW relocation must be an independently verified complete
read-only literal pointer; missing, partial, extra or duplicate relocations are
rejected. Every authored MAP literal is verified, including its terminator.
All relocated function bytes are compared without masks.

The build receipt hashes sources, provider inputs, CIL/COFF objects, DLL, MAP,
scripts, manifest, tools, libraries and system headers. A missing or stale input
invalidates it. Only the selected linked group is rebuilt, once for both roots.

```bash
python3 scripts/replay-exact-units.py --unit encode-score-payload --unit decode-score-payload
python3 scripts/compare-linked-function.py --unit encode-score-payload
python3 scripts/test-linked-pe.py
```

The 16 negative/positive tests use copies of the actual local linked output.
They check altered instructions/callees/literals, missing relocations, read-only
placement, owner shrinking/extension, branch escapes, MAP ambiguity, incomplete
provenance and stale source/dependency records. Without a private cold build,
the test script reports a skip; public metadata CI still needs only Python/Git.


## Real file-loading CIL graph

The separate `file-loading-v1` contract in `scripts/file_loading_pe.py` accepts
seventeen fixed complete owners: twelve emitted from `src/assets/FileLoadingContext.cpp`,
the SDK list `_Incsize` instantiation in `src/library/ResourceHandleListGrowth.cpp`,
and four script entries in `src/battle/ScriptFileLoading.cpp` and
`src/battle/ScriptLifecycle.cpp`. The shared linked dispatcher selects
this contract explicitly; codec restrictions remain
unchanged. Actual file, package and CSV implementations are linked with real
container/global owners, critical-section code, upstream CRC tables, ordinary
SDK template providers and the pinned static C/C++ runtimes. No DLL is executed
and no context provider gains coverage merely by being linked.

Public entries have real exports. Private encoded loading, CSV dispatch/reset, buffer destruction and raw palette
loading retain their natural CIL conventions, qualified by actual
whole exact callers/cleanup. They have ordinary C++ declarations. Every source
and native owner byte must match, with actual named callees, all HIGHLOW fields,
writable global initial bytes, both five-slot virtual tables and their complete
code providers checked independently. All 8,192 CRC table bytes and every defined
literal in the normal COFF objects are verified using the existing COFF verifier.

Plain loading, encoded loading and `CsvReader::load` each compare the full
27-byte GS handler, eight-byte cleanup and 44-byte FuncInfo/unwind data, including
all pointers/provider bindings. Native ICF shares the two loaders' EH region;
associated bytes add no coverage. The same full EH verification covers raw
palette loading. Its actual 163-byte dispatch caller also compares exactly,
and the BMP reader stays a named export to preserve its public ABI. The BMP
body is not credited. There is no optional nonexact handler mode.
Returning roots close through their complete RET. Indirect jumps and switch
payloads remain unsupported; real virtual calls retain their actual instructions.
The one fixed non-returning root, string-row `_Xlen` at `410430`, must have
linear control flow ending in the named `CxxThrowException` call and its
compiler-emitted `INT3`. The owner includes that trap, not the following fill.
The two `logic_error` constructors, `_Xlen`, and the list size check have
complete GS/EH checks plus vtable/RTTI/throw records, all bound to named code
and data. The list check is exported from its own CIL input; its capacity
failure uses the native handler shared with `_Xlen`, but the function returns
normally when the count fits and uses the ordinary RET/CFG proof. Its 17-byte
error text is verified in both the normal literal witness and linked image.
Metadata adds no function coverage.

The 170-byte CSV load caller is now wholly exact, including all seven relocations
and all 79 associated EH bytes. Earlier nonexact caller/handler hash witnesses
have been removed. `CsvStringOperations.hpp/.cpp` instantiate genuine SDK
members at observed public call boundaries; natural CIL lowering produces the
private entries. The stream parser, package opener and normal end/insert
providers remain nonexact. The normal row push and placement constructor are now
independently exact, as recorded below. The two existing tidy owners
are verified in the new provider object without duplicate credit.

The script caller `405810/282`, pending-command cleanup `405770/147` and CV0
text loader `408A20/140` are verified together in the same linked graph. The
script caller checks the `CR LF NUL` delimiter at `871010`, native text and
cleanup calls, and all 79 bytes of its associated EH. The line parser at
`405930` is a real named callee but is not exact. Its actual `find` calls the
exact factory-map `_Lbound` at `405FF0/138`. The ordinary SDK string-compare
input preserves that call boundary; both parser-to-tree calls and the already
credited character-traits comparator are verified. Mutation checks cover the
private text-loader call, delimiter, script handler, tree caller and comparator.

The receipt hashes the complete source/include/provider closure, all compiler
and SDK headers, actual CIL/COFF objects, DLL/MAP, contract/comparator scripts,
manifest and libraries. The additional pinned `libcpmt.lib` is recorded in the
file input lock. Only selected groups are rebuilt. Mutation tests cover complete
owners, private exports, calls, literals, globals, vtables, CRC data, relocations,
full EH, exact callers, MAP ownership and stale inputs:

```bash
python3 scripts/replay-exact-units.py --unit filebuffer-load-plain --unit filebuffer-load-encoded --unit filebuffer-load-csv --unit filereader-owner-open --unit csvreader-reset --unit filebuffer-destructor --unit csvreader-load --unit logic-error-string-ctor --unit logic-error-copy-ctor --unit string-row-length-error --unit resource-handle-list-incsize
python3 scripts/test-file-loading-pe.py
```


The normal CSV provider uses the native-evidenced `/GS` profile. The registered
97-byte placement constructor and 91-byte row push come from real SDK member
instantiations; complete constructor cleanup/GS handler/FuncInfo (88 bytes) is
verified separately in the private row checkpoint, including actual DLL bodies,
code/data boundaries, placement delete and all five associated HIGHLOW fields.
These additional provider checks add no byte coverage beyond their two declared
COFF owners. The former unaccepted 89-byte row-size note omitted the two operands
of `RET 4`; the complete native row owner is 91 bytes.

## DDS, PNG and CV2 texture-file loading

`texture-file-v1` accepts three complete readers: DDS `409150/696`,
PNG `41AA20/703` and CV2 `41ADB0/448`. It builds the actual bitmap
fallback and readers with VC8 LTCG and links the real PNG, zlib and
import providers. Neither the ordinary BMP reader, bitmap fallback nor
its pixel upload is credited. The native DDS caller edge,
public reader paths, Direct3D creation helper and D3DX import thunk are
checked independently. The last cold block jumps back into the owner's
common `RET 10h` epilogue; the CFG must cover all 696 bytes and all
relocations and literals are verified. The separate cleanup funclet,
GS handler, FuncInfo and unwind map add 88 verified supporting bytes.
The PNG and CV2 readers verify all five bitmap vtable slots, the real
PNG callback and its named provider, and 79 EH bytes per reader. The
PNG library is a bound provider; it receives no new coverage here.

The build uses the local source cache verified by
`config/texture-file-inputs.json`. This can be seeded from a previously
verified upstream cache or fetched from the pinned upstream revisions:

```bash
python3 scripts/texture_file_pe.py --prepare
python3 scripts/replay-exact-units.py --unit dds-load-texture --unit cbitmapdata-load-png --unit cbitmapdata-load-cv2
python3 scripts/test-texture-file-pe.py
```

The D3DX import library is generated with the pinned VC8 librarian, with
only the short-import name policy set to the verified undecorated export.
No candidate DLL is executed and no code bytes are synthesized.

## Direct3D texture query, device reset and token recycling

`texture-query-v1` admits the texture-size query `405200/148`, device reset
`415100/281`, token recycle `402810/167`, and checked deque back access `4054D0/91`.
The real `/GL /GS` graph links checked lookup, texture binding, the owning
`D3DBackend` object, critical sections and exact shutdown. The actual release method supplies the recycler's
private EAX receiver and packed stack token, while ordinary SDK list members
preserve the checked node-allocation and growth call boundaries. The verifier
checks the caller edge and both named Win32 lock slots. The actual texture
allocator calls deque `back()` after inserting into that deque, preserving
its private ESI receiver. This query graph credits neither binding nor release;
those owners are verified separately in the typed number-render and manager
lifetime graphs. Allocation remains uncredited. No witness DLL is run.

The verifier checks writable backend storage, exact backend member addends,
Kernel32 IAT identity, the named lookup and CRT checked-iterator calls, and
all HIGHLOW slots. Whole-owner comparison includes the virtual COM and listener
calls. Every defined authored COFF/CIL literal is checked. Provider bodies and
runtime initialization receive no exact coverage here.

```bash
python3 scripts/replay-exact-units.py --unit titleresourcemanager-get-texture-size --unit reset-application-d3d-device --unit texture-handle-recycle --unit texture-cell-deque-back
python3 scripts/test-texture-query-pe.py
```

## Fixed SDK string iterator owners

`string-iterators-v1` in `scripts/string_iterators_pe.py` accepts exactly three
public SDK member entries from `src/assets/String28Iterators.cpp`: complete
90-byte end, 257-byte iterator range erase and 244-byte iterator insert. It
reuses the existing strict PE body proof after validating the fixed recipe, extents, source/include set,
callee bindings and literal contract. Codec validation still precedes the same
proof. EH, indirect calls/jumps, switches and unqualified pointers remain refused.

Actual `/GL /LTCG` member instantiations link against real normal-COFF providers
in `String28Erase.cpp` and `String28Insert.cpp`, plus pinned static C/C++ runtimes. All four normal providers (131/253/89/88 bytes) and every relocation
are verified independently against native. Their actual linked bytes must also
equal the real compiler-produced COFF with all MAP-resolved calls, exact normal
object ownership, complete extent/padding and no unexpected PE relocation.
Each provider is registered once as a COFF owner; associated checks add no credit.
All COFF-defined literals in the three normal input objects are checked by
`compare-coff-function.py`, and the actual complete read-only CIL literal must
match. There are no hand-coded SDK implementations,
fake function ABIs, link stubs, synthetic COFF or byte masks.

`config/string-iterator-inputs.json` pins the additional C++ runtime and native
literal. Receipts include every source/header/manifest/script, CIL and normal
objects, DLL/MAP, compiler/SDK headers and libraries. The DLL is never executed.
Fifteen focused tests mutate copies to exercise code/branch/callee/relocation,
MAP/export, recipe/literal/provider and provenance refusal paths.

```bash
python3 scripts/replay-exact-units.py --unit string28-end --unit string28-erase-range --unit string28-insert-iterator --unit string28-insert-fill --unit string28-iterator-advance --unit string28-assign-fill
python3 scripts/test-string-iterators-pe.py
```

These member owners add no credit for the still-nonexact stream parser, other
linked SDK bodies, CRT/library code, or a runnable reconstructed product.
