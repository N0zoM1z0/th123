"""Complete VC8 checked scalar-vector operations used by CSelect."""
import json
import os
from pathlib import Path
import struct
import subprocess

import capstone
import pefile

import file_loading_pe as file
import linked_pe as common
from linked_pe import require

SOURCE = "src/ui/SelectScalarVector.cpp"
IMAGE = "build/ui/SelectScalarVector.dll"
PROFILE = ["/O2", "/GL", "/GS", "/GR", "/EHsc", "/MT"]
GROWTH_PROVIDER = "src/library/SelectScalarVectorGrowth.cpp"
ALLOCATION_PROVIDER = "src/library/ScalarVectorAllocation.cpp"
INPUTS = sorted([GROWTH_PROVIDER, ALLOCATION_PROVIDER, "src/library/ScalarVectorAllocation.hpp"])
PUSH = "?push_back@?$vector@IV?$allocator@I@std@@@std@@QAEXABI@Z"
INSERT = "?insert@?$vector@IV?$allocator@I@std@@@std@@QAE?AV?$_Vector_iterator@IV?$allocator@I@std@@@2@V32@ABI@Z"
FILL = "?_Insert_n@?$vector@IV?$allocator@I@std@@@std@@IAEXV?$_Vector_iterator@IV?$allocator@I@std@@@2@IABI@Z"
INVALID = "__invalid_parameter_noinfo"
XLEN = "?_Xlen@?$vector@IV?$allocator@I@std@@@std@@KAXXZ"
XLEN_UNIT = "select-scalar-vector-length-error"
ALLOCATE = "??$_Allocate@I@std@@YAPAIIPAI@Z"
FILL_EDGES = {XLEN: 0x413E90, ALLOCATE: 0x4106E0, "_memmove_s": 0x81FCC1, "??3@YAXPAX@Z": 0x81F6FA,
              "?_Ufill@?$vector@IV?$allocator@I@std@@@std@@IAEPAIPAIIABI@Z": 0x40E2A0,
              "??$_Umove@PAI@?$vector@IV?$allocator@I@std@@@std@@IAEPAIPAI00@Z": 0x402A80,
              "??$fill@PAII@std@@YAXPAI0ABI@Z": 0x402AB0,
              "??$_Unchecked_move_backward@PAIPAI@stdext@@YAPAIPAI00@Z": 0x402AD0}
SYMBOLS = {PUSH: 0x40DFC0, INSERT: 0x40E1B0, FILL: 0x40E330, INVALID: 0x81FF70, **FILL_EDGES}
LITERALS = {"??_C@_0P@GHFPNOJB@bad?5allocation?$AA@": {"address": 0x870F7C, "size": 15},
            "??_C@_0BD@OLBABOEK@vector?$DMT?$DO?5too?5long?$AA@": {"address": 0x870F98, "size": 19}}
SPEC = {"select-scalar-vector-push-back": (PUSH, 110, 4, 2, (INVALID, INSERT)),
        "select-scalar-vector-insert-one": (INSERT, 143, 16, 5, (INVALID, FILL)),
        "select-scalar-vector-insert-fill": (FILL, 475, 16, 12, tuple(FILL_EDGES)),
        XLEN_UNIT: (XLEN, 124, None, 8, ())}


def unit_contract(name):
    symbol, size, _, _, providers = SPEC[name]
    return {"artifact_kind": "linked-pe", "linked_contract": "select-vector-v1", "source": SOURCE,
            "object": IMAGE, "profile": PROFILE, "inputs": INPUTS, "symbol": symbol, "target_address": SYMBOLS[symbol],
            "size": size, "compare_size": size, "literals": LITERALS,
            **({"symbols": {k: SYMBOLS[k] for k in providers}} if providers else {})}


def verify_units():
    owners = {k: u for k, u in common.units().items() if u["object"] == IMAGE}
    require(owners == {k: unit_contract(k) for k in SPEC}, "select scalar vector recipe differs")


def artifacts():
    image = common.local(IMAGE)
    return (image, image.with_suffix(".map"), image.with_suffix(".ltcg.obj"),
            image.with_suffix(".growth.obj"), image.with_suffix(".allocate.obj"))


def receipt_paths():
    return {*artifacts(), *(common.local(p) for p in (SOURCE, *INPUTS, "config/match-units.toml", "config/target.toml",
        "config/tools.lock.toml", "scripts/linked_pe.py", "scripts/select_vector_pe.py", "scripts/file_loading_pe.py",
        "scripts/compare-coff-function.py", "scripts/compile-unit.sh", "scripts/run-headless-wine.sh"))}


def build(name):
    require(name in SPEC, "unreviewed select scalar owner")
    verify_units()
    tools = common.tool_inputs()
    image, map_path, obj, growth, allocate = artifacts()
    receipt_path = image.with_suffix(".link.json")
    image.parent.mkdir(parents=True, exist_ok=True)
    for p in (*artifacts(), receipt_path):
        p.unlink(missing_ok=True)
    vc = common.ROOT / ".tools/msvc80-sp1"
    win = lambda p: "Z:" + str(p.resolve()).replace("/", "\\")
    env = os.environ.copy()
    for key in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH", "TH123_EXTRA_INCLUDE_DIRS",
                "TH123_MSVC8_ROOT", "TH123_WINEPREFIX", "WINE"):
        env.pop(key, None)
    env["WINEPATH"] = win(vc / "bin")
    libs = [vc / p for p in ("lib/libcmt.lib", "lib/libcpmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib")]
    ordinary = [p for p in PROFILE if p != "/GL"]
    commands = [["scripts/compile-unit.sh", SOURCE, str(obj), *PROFILE],
                ["scripts/compile-unit.sh", GROWTH_PROVIDER, str(growth), *ordinary],
                ["scripts/compile-unit.sh", ALLOCATION_PROVIDER, str(allocate), *ordinary],
                ["scripts/run-headless-wine.sh", "wine", str(vc / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
                 "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/BASE:0x10000000", "/FIXED:NO",
                 "/MAP:" + win(map_path), "/OUT:" + win(image), *("/EXPORT:" + s for s in (PUSH, INSERT, FILL)),
                 *map(win, [obj, growth, allocate, *libs])]]
    for cmd, suffix in zip(commands, (".compile.log", ".growth.compile.log", ".allocate.compile.log", ".link.log"), strict=True):
        path = image.with_suffix(suffix)
        with path.open("w") as log:
            rc = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=120)
        require(rc.returncode == 0, "select scalar vector build failed: " + str(path))
    metadata = {"schema": "th123-select-vector-v2", "commands": commands, "tools": tools,
                "sha256": {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(receipt_paths())},
                "parsers": {"capstone": capstone.__version__, "pefile": pefile.__version__}}
    receipt_path.write_text(json.dumps(metadata, indent=2) + "\n")
    return metadata


def exception_tables(graph):
    """Compare the emitted length_error ThrowInfo, catches and dispatch slots."""
    length_table = "??_7length_error@std@@6B@"
    throw_info = "__TI3?AVlength_error@std@@"
    catch_array = "__CTA3?AVlength_error@std@@"
    codes = {"??1length_error@std@@UAE@XZ": 0x401740, "??_Glength_error@std@@UAEPAXI@Z": 0x4016F0,
             "?what@logic_error@std@@UBEPBDXZ": 0x4016E0, "??_7type_info@@6B@": 0x867894}
    addresses = {length_table: 0x857A00, throw_info: 0x87FC00, catch_array: 0x87FBF0, **codes}
    catches = []
    records = []
    for typ, td_va, ct_va, copy, copy_va, count in (
        ("length_error", 0x896C98, 0x87FBD4, "??0length_error@std@@QAE@ABV01@@Z", 0x402620, "40"),
        ("logic_error", 0x896C78, 0x87FB98, file.LOGIC_COPY, 0x4017A0, "40"),
        ("exception", 0x896C3C, 0x87FB60, "??0exception@std@@QAE@ABV01@@Z", 0x81FD93, "12"),
    ):
        descriptor = "??_R0?AV" + typ + "@std@@@8"
        catch = "__CT" + descriptor + copy + count
        addresses.update({descriptor: td_va, catch: ct_va, copy: copy_va})
        catches.append(catch)
        records.append((catch, 28, {4: descriptor, 24: copy}, True))
        records.append((descriptor, 9 + len(".?AV" + typ + "@std@@"), {0: "??_7type_info@@6B@"}, False))
    records.extend([(catch_array, 16, {4 * (i + 1): s for i, s in enumerate(catches)}, True),
                    (throw_info, 16, {4: "??1length_error@std@@UAE@XZ", 12: catch_array}, True),
                    (length_table, 8, {0: "??_Glength_error@std@@UAEPAXI@Z", 4: "?what@logic_error@std@@UBEPBDXZ"}, True)])
    for symbol, size, fields, readonly in records:
        va = graph.syms[symbol]["address"]
        raw = bytearray(graph.read(va, size, readonly))
        require({a for a in graph.highlow if va - 3 <= a < va + size} == {va + i for i in fields},
                "select length-error metadata relocations differ")
        for off, to in fields.items():
            require(struct.unpack_from("<I", raw, off)[0] == graph.syms[to]["address"],
                    "wrong select length-error metadata binding")
            struct.pack_into("<I", raw, off, addresses[to])
        require(raw == graph.native(addresses[symbol], size), "select length-error metadata differs")
    return {"bytes": sum(x[1] for x in records), "relocations": sum(len(x[2]) for x in records)}


def compare_length_error(image, pe, syms, target):
    graph = file.Graph.__new__(file.Graph)
    graph.image, graph.pe, graph.syms, graph.target = image, pe, syms, target
    graph.eh, graph.iats = {}, {}
    graph.decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    graph.decoder.detail = True
    graph.highlow = set()
    for block in pe.DIRECTORY_ENTRY_BASERELOC:
        for r in block.entries:
            if r.type:
                addr = pe.OPTIONAL_HEADER.ImageBase + r.rva
                require(r.type == 3 and addr not in graph.highlow, "invalid select vector PE relocations")
                graph.highlow.add(addr)
    handler = "__ehhandler$" + XLEN
    graph.code = {"?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z": 0x402200,
                  file.LOGIC_STRING: 0x401670, file.THROW: 0x81FF80, file.STRING_DTOR: 0x401E00,
                  "@__security_check_cookie@4": 0x81FB35, "___CxxFrameHandler3": 0x81F7F7}
    roles = {handler: (0x8548E8, 1), "___security_cookie": (0x8943B8, 4),
             "??_C@_0BD@OLBABOEK@vector?$DMT?$DO?5too?5long?$AA@": (0x870F98, 19),
             "__TI3?AVlength_error@std@@": (0x87FC00, 16), "??_7length_error@std@@6B@": (0x857A00, 8)}
    graph.roles = [(s, syms[s]["address"], va, size) for s, (va, size) in roles.items()]
    size, native_va = SPEC[XLEN_UNIT][1], SYMBOLS[XLEN]
    a = syms[XLEN]["address"]
    end = min((s["address"] for s in syms.values() if s["function"] and s["address"] > a), default=a)
    span = common.pe_bytes(pe, a, end - a)
    require(len(span.rstrip(b"\xcc")) == size - 1 and 0 < end - a - size < 16, "select length-error extent differs")
    body = span[:size]  # The first INT3 belongs to the compiler's terminal throw path.
    original = graph.native(native_va, size)
    graph.throw_body(original, native_va, graph.code[file.THROW])
    code, sites = graph.normalize_instructions(body, a, native_va, graph.throw_body(body, a, syms[file.THROW]["address"]))
    graph.eh_record(XLEN, 0x8548E8, cleanup_provider=file.STRING_DTOR)
    metadata = exception_tables(graph)
    differences = [{"offset": i, "compiled": x, "target": y} for i, (x, y) in enumerate(zip(code, original)) if x != y]
    return {"artifact_kind": "linked-pe", "result": "different" if differences else "exact", "size": size,
            "compared_size": size, "matched_compared_bytes": size-len(differences), "linked_address": a,
            "first_differences": differences[:16], "relocation_count": len(sites), "relocations": sites,
            "same_section_relocations": 0, "external_relocations": len(sites), "associated_eh": graph.eh[XLEN],
            "exception_metadata": metadata}


def compare_artifact(name, image, map_text, target):
    pe = pefile.PE(data=image)
    require((pe.FILE_HEADER.Machine, pe.OPTIONAL_HEADER.Magic) == (0x14c, 0x10b), "non-i386 select image")
    syms = common.map_symbols(map_text)
    exports = {s.name.decode("ascii"): pe.OPTIONAL_HEADER.ImageBase + s.address
               for s in pe.DIRECTORY_ENTRY_EXPORT.symbols if s.name}
    require(set(exports) == {PUSH, INSERT, FILL} and all(syms[k]["address"] == v and syms[k]["function"] and
            syms[k]["owner"] == artifacts()[2].name for k, v in exports.items()), "select public SDK boundary differs")
    require(syms[INVALID]["function"] and syms[INVALID]["owner"] == "libcmt:invarg.obj",
            "select checked iterator failure provider differs")
    require(syms[ALLOCATE]["function"] and syms[ALLOCATE]["owner"] == artifacts()[4].name
            and syms[XLEN]["function"] and syms[XLEN]["owner"] == artifacts()[2].name,
            "select growth input ownership differs")
    require(syms["_memmove_s"]["owner"] == "libcmt:memmove_s.obj" and syms["??3@YAXPAX@Z"]["owner"] == "libcmt:delete.obj",
            "select scalar move/delete CRT owners differ")
    c = common.coff()
    for symbol, size, pop, _, _ in SPEC.values():
        if pop is None:
            continue
        require(not any(k.startswith(("__ehhandler$" + symbol, "__unwindfunclet$" + symbol)) for k in syms),
                "unexpected select wrapper EH")
        a = SYMBOLS[symbol]
        require(all(i.bytes == bytes((0xc2, pop, 0)) for i in
                    common.closed_body(c.target_bytes(target, a, size), a) if i.mnemonic == "ret"),
                "native select wrapper stack ABI differs")
    result = None
    for n in SPEC:
        unit = unit_contract(n)
        candidate = (compare_length_error(image, pe, syms, target) if n == XLEN_UNIT else
                     common.compare_body(unit, image, map_text, target))
        require(candidate["relocation_count"] == SPEC[n][3], "select vector relocation count differs")
        if n == name:
            result = candidate
        else:
            require(candidate["result"] == "exact", "select vector dependency differs")
    require(result is not None, "unreviewed select wrapper")
    return result


def compare_unit(name):
    verify_units()
    image, map_path, *_ = artifacts()
    receipt = json.loads(image.with_suffix(".link.json").read_text())
    require(receipt["schema"] == "th123-select-vector-v2" and receipt["tools"] == common.tool_inputs()
            and receipt["parsers"] == {"capstone": capstone.__version__, "pefile": pefile.__version__},
            "select vector tool provenance differs")
    expected = {str(p.relative_to(common.ROOT)): common.sha(p) for p in receipt_paths()}
    require(receipt["sha256"] == expected, "stale/incomplete select vector receipt")
    unit = unit_contract(name)
    result = compare_artifact(name, image.read_bytes(), map_path.read_text(), common.coff().verified_target())
    result.update(unit=name, symbol=unit["symbol"], target_address=f"0x{unit['target_address']:08X}", object=IMAGE)
    return result
