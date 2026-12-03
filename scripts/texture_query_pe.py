"""Strict linked proof for the fixed Direct3D texture-size query (not its providers)."""
from pathlib import Path
import json
import os
import struct
import subprocess

import capstone
import pefile
import linked_pe as common

require = common.require
UNIT = "titleresourcemanager-get-texture-size"
RESET_UNIT = "reset-application-d3d-device"
RECYCLE_UNIT = "texture-handle-recycle"
BACK_UNIT = "texture-cell-deque-back"
SOURCE = "src/assets/TextureSizeQuery.cpp"
RESET_SOURCE = "src/engine/D3DBackendReset.cpp"
RECYCLE_SOURCE = "src/assets/TextureHandleRecycle.cpp"
ACQUIRE_SOURCE = "src/assets/TextureHandleAcquire.cpp"
LIST_SOURCE = "src/library/TextureHandleList.cpp"
IMAGE = "build/assets/TextureSizeQuery.dll"
LOCK = "config/texture-query-inputs.json"
PROFILE = ["/O2", "/GL", "/GS", "/GR", "/EHsc", "/MT"]
SYMBOL = "?get_texture_size@TitleResourceManager@th123@@QAEXIPAI0@Z"
LOOKUP = "?lookup_token@CHandleManager4@th123@@QAEPAPAXI@Z"
BIND = "?bind_texture@TitleResourceManager@th123@@QAEXUDesignTextureHandle@2@H@Z"
GLOBAL = "?g_d3d_backend@th123@@3UD3DBackend@1@A"
VA, SIZE = 0x405200, 148
RESET = "?reset_application_d3d_device@th123@@YA_NXZ"
RECYCLE = "?recycle@TextureTokenManager@th123@@QAEXUResourceHandleToken@2@@Z"
RELEASE = "?release_title_resource_handle@TitleResourceManager@th123@@QAEEUDesignTextureHandle@2@@Z"
LIST_BUY = "?_Buynode@?$list@IV?$allocator@I@std@@@std@@IAEPAU_Node@?$_List_nod@IV?$allocator@I@std@@@2@PAU342@0ABI@Z"
LIST_GROW = "?_Incsize@?$list@IV?$allocator@I@std@@@std@@IAEXI@Z"
ACQUIRE = "?acquire@TextureTokenManager@th123@@QAEPAPAXAAUResourceHandleToken@2@@Z"
CELL_PUSH = "?push_back@?$deque@PAXV?$allocator@PAX@std@@@std@@QAEXABQAX@Z"
CELL_BACK = "?back@?$deque@PAXV?$allocator@PAX@std@@@std@@QAEAAPAXXZ"
SPECS = {UNIT: (SOURCE, SYMBOL, VA, SIZE, ".ltcg.obj"),
         RESET_UNIT: (RESET_SOURCE, RESET, 0x415100, 281, ".reset.ltcg.obj"),
         RECYCLE_UNIT: (SOURCE, RECYCLE, 0x402810, 167, ".ltcg.obj"),
         BACK_UNIT: (ACQUIRE_SOURCE, CELL_BACK, 0x4054D0, 91, ".acquire.ltcg.obj")}
CIL_PROVIDERS = [SOURCE, "src/engine/D3DBackendLifetime.cpp", "src/engine/CriticalSectionWrapper.cpp",
                 RESET_SOURCE, ACQUIRE_SOURCE]
COFF_PROVIDERS = ["src/engine/D3DBackendShutdown.cpp", LIST_SOURCE]
HEADERS = ["src/assets/ResourceHandleManager.hpp", "src/engine/ColorInterface.hpp",
           "src/engine/CriticalSectionWrapper.hpp", "src/engine/D3DBackend.hpp",
           "src/engine/D3DTextureQuery.hpp", "src/engine/SceneBase.hpp", "src/engine/Sprite.hpp",
           "src/engine/TextureHandleValue.hpp", "src/ui/MenuCursor.hpp", "src/ui/Tile.hpp", "src/ui/Title.hpp",
           "src/engine/RenderModeManager.hpp"]
INPUTS = sorted([LOCK, RECYCLE_SOURCE, "src/assets/TextureTokenManager.hpp", *CIL_PROVIDERS, *COFF_PROVIDERS, *HEADERS])
CIL_SUFFIXES = [".ltcg.obj", ".lifetime.ltcg.obj", ".lock.ltcg.obj", ".reset.ltcg.obj", ".acquire.ltcg.obj"]
COFF_SUFFIXES = [".literals.obj", ".lifetime.literals.obj", ".lock.literals.obj", ".reset.literals.obj",
                 ".acquire.literals.obj", ".shutdown.obj", ".list.obj"]


def validate(name, unit):
    require(name in SPECS, "unreviewed texture query unit")
    source, symbol, va, size, _ = SPECS[name]
    require(unit == {
        "artifact_kind": "linked-pe", "linked_contract": "texture-query-v1", "source": source,
        "object": IMAGE, "profile": PROFILE, "symbol": symbol, "target_address": va,
        "size": size, "compare_size": size, "provider_source_lock": LOCK,
        "inputs": [p for p in INPUTS if p != source],
    }, "unreviewed texture query recipe/owner")


def lock():
    contract = json.loads(common.local(LOCK).read_text())
    require(contract["schema"] == "th123-texture-query-inputs-v1", "texture query input schema differs")
    runtime = contract["cpp_runtime"]
    require(runtime["path"] == "lib/libcpmt.lib", "unreviewed C++ runtime")
    path = common.ROOT / ".tools/msvc80-sp1" / runtime["path"]
    require(path.stat().st_size == runtime["size"] and common.sha(path) == runtime["sha256"],
            "texture query runtime hash differs")
    return contract


def tooling():
    contract = lock()
    return {**common.tool_inputs(), ".tools/msvc80-sp1/lib/libcpmt.lib": contract["cpp_runtime"]["sha256"]}


def artifacts():
    image = Path(IMAGE)
    return {SOURCE, *INPUTS, IMAGE, str(image.with_suffix(".map")),
            *[str(image.with_suffix(s)) for s in CIL_SUFFIXES + COFF_SUFFIXES],
            "config/target.toml", "config/tools.lock.toml", "config/match-units.toml",
            "scripts/linked_pe.py", "scripts/texture_query_pe.py", "scripts/compile-unit.sh",
            "scripts/run-headless-wine.sh", "scripts/replay-exact-units.py",
            "scripts/compare-linked-function.py", "scripts/build-linked-unit.py", "scripts/compare-coff-function.py"}


def build(name):
    validate(name, common.units()[name])
    tools = tooling()
    image = common.local(IMAGE)
    image.parent.mkdir(parents=True, exist_ok=True)
    receipt = image.with_suffix(".link.json")
    receipt.unlink(missing_ok=True)
    vc = common.ROOT / ".tools/msvc80-sp1"
    win = lambda path: "Z:" + str(path.resolve()).replace("/", "\\")
    env = os.environ.copy()
    for key in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH", "TH123_EXTRA_INCLUDE_DIRS",
                "TH123_MSVC8_ROOT", "TH123_WINEPREFIX", "WINE"):
        env.pop(key, None)
    env["WINEPATH"] = win(vc / "bin")
    commands = []

    def run(cmd, log):
        commands.append(cmd)
        with log.open("w") as output:
            result = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=output, stderr=subprocess.STDOUT, timeout=120)
        require(result.returncode == 0, "texture query build failed: " + str(log))

    for sources, suffixes, profile in ((CIL_PROVIDERS, CIL_SUFFIXES, PROFILE),
                                      (CIL_PROVIDERS + COFF_PROVIDERS, COFF_SUFFIXES, [f for f in PROFILE if f != "/GL"])):
        for source, suffix in zip(sources, suffixes, strict=True):
            obj = image.with_suffix(suffix)
            obj.unlink(missing_ok=True)
            run(["scripts/compile-unit.sh", source, str(obj), *profile], obj.with_suffix(".compile.log"))
    objects = [image.with_suffix(s) for s in [*CIL_SUFFIXES, ".shutdown.obj", ".list.obj"]]
    libraries = [vc / n for n in ("lib/libcmt.lib", "lib/libcpmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib")]
    for path in (image, image.with_suffix(".map")):
        path.unlink(missing_ok=True)
    run(["scripts/run-headless-wine.sh", "wine", str(vc / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
         "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/BASE:0x10000000", "/FIXED:NO",
         "/MAP:" + win(image.with_suffix(".map")), "/OUT:" + win(image),
         "/EXPORT:" + SYMBOL, "/EXPORT:" + BIND, "/EXPORT:" + RESET, "/EXPORT:" + RELEASE, "/EXPORT:" + ACQUIRE,
         *map(win, [*objects, *libraries])], image.with_suffix(".link.log"))
    receipt.write_text(json.dumps({"schema": "th123-texture-query-pe-v3", "tools": tools, "commands": commands,
                                   "parsers": [capstone.__version__, pefile.__version__],
                                   "sha256": {p: common.sha(common.local(p)) for p in sorted(artifacts())}}, indent=2) + "\n")


def verify_literals(pe, symbols, target):
    known = lock()["literals"]
    c = common.coff()
    image = common.local(IMAGE)
    seen = set()
    for suffix in COFF_SUFFIXES:
        raw, sections, table = c.coff_object(image.with_suffix(suffix))
        for symbol in table.values():
            name = symbol["name"]
            if symbol["section"] > 0 and name.startswith(("??_C@", "__real@", "__xmm@")):
                require(name in known, "unqualified texture query literal")
                entry = known[name]
                body = c.coff_defined_data_bytes(raw, sections, symbol)
                require(len(body) == entry["size"], "texture query literal extent differs")
                c.verify_literal_symbol(target, raw, sections, symbol, entry["address"], 0)
                seen.add(name)
    require(seen == set(known), "incomplete texture query literal inventory")
    owners = {image.with_suffix(suffix).name for suffix in CIL_SUFFIXES + [".shutdown.obj", ".list.obj"]}
    for n, symbol in symbols.items():
        if symbol["owner"] in owners and n.startswith(("??_C@", "__real@", "__xmm@")):
            require(n in known, "unqualified linked texture query literal")
    for n, entry in known.items():
        require(n in symbols and common.pe_bytes(pe, symbols[n]["address"], entry["size"], True) ==
                c.target_bytes(target, entry["address"], entry["size"]), "linked texture query literal differs")
    return known


def iat(pe):
    result = {}
    for imp in pe.DIRECTORY_ENTRY_IMPORT:
        if imp.dll.lower() == b"kernel32.dll":
            for item in imp.imports:
                if item.name:
                    require(item.name not in result, "ambiguous Kernel32 import")
                    result[item.name] = item.address
    return result


def verify_recycle_caller(pe, symbols, target):
    start = symbols[RELEASE]["address"]
    end = min((s["address"] for s in symbols.values() if s["function"] and s["address"] > start), default=start)
    body = common.pe_bytes(pe, start, end - start).rstrip(b"\xcc")
    c = common.coff()
    native = c.target_bytes(target, 0x405110, 115)
    for stream, va, dest in ((body, start, symbols[RECYCLE]["address"]), (native, 0x405110, 0x402810)):
        ins = common.closed_body(stream, va)
        edges = [i for i, x in enumerate(ins) if x.bytes[0] == 0xE8 and x.operands[0].imm == dest]
        require(len(edges) == 1 and edges[0] >= 2, "wrong actual recycle caller edge")
        at = edges[0]
        require([x.bytes for x in ins[at - 2:at]] == [b"\x55", b"\x8b\xc3"],
                "recycle is not called with EAX receiver and packed stack token")

    # The same SDK buy-node body is independently credited at 415530; do not
    # accept a different list-node ABI merely because the map name matches.
    start = symbols[LIST_BUY]["address"]
    end = min((s["address"] for s in symbols.values() if s["function"] and s["address"] > start), default=start)
    compiled = bytearray(common.pe_bytes(pe, start, end - start).rstrip(b"\xcc"))
    require(len(compiled) == 51, "resource list allocation extent differs")
    calls = [i for i in common.closed_body(bytes(compiled), start) if i.bytes[0] == 0xE8]
    require(len(calls) == 1 and calls[0].address == start + 2
            and calls[0].operands[0].imm == symbols["??2@YAPAXI@Z"]["address"], "resource list allocator differs")
    struct.pack_into("<i", compiled, 3, 0x81FBDC - (0x415530 + 7))
    require(compiled == c.target_bytes(target, 0x415530, 51), "resource list allocation differs")


def verify_cell_back_caller(pe, symbols, target):
    start = symbols[ACQUIRE]["address"]
    end = min((v["address"] for v in symbols.values() if v["function"] and v["address"] > start), default=start)
    body = common.pe_bytes(pe, start, end - start).rstrip(b"\xcc")
    native = common.coff().target_bytes(target, 0x4026A0, 364)
    for raw, address, push, back in ((body, start, symbols[CELL_PUSH]["address"], symbols[CELL_BACK]["address"]),
                                     (native, 0x4026A0, 0x405BB0, 0x4054D0)):
        ins = common.closed_body(raw, address)
        edges = [j for j, i in enumerate(ins) if i.bytes[0] == 0xE8 and i.operands[0].imm == back]
        require(len(edges) == 1 and edges[0] > 0, "wrong actual cell back caller")
        previous = ins[edges[0] - 1]
        require(previous.bytes[0] == 0xE8 and previous.operands[0].imm == push,
                "cell back is not called on the owning texture deque after insertion")


def compared_image(image, map_text, target, name=UNIT):
    require(name in SPECS, "unknown texture root")
    _, root, va, size, _ = SPECS[name]
    pe = pefile.PE(data=image)
    require(pe.FILE_HEADER.Machine == 0x14C and pe.OPTIONAL_HEADER.Magic == 0x10B, "not an x86 linked image")
    symbols = common.map_symbols(map_text)
    owner = Path(IMAGE).with_suffix(".ltcg.obj").name
    base = pe.OPTIONAL_HEADER.ImageBase
    reset_owner = Path(IMAGE).with_suffix(SPECS[RESET_UNIT][-1]).name
    acquire_owner = Path(IMAGE).with_suffix(SPECS[BACK_UNIT][-1]).name
    for symbol, obj in ((SYMBOL, owner), (BIND, owner), (LOOKUP, owner), (RESET, reset_owner),
                        (RELEASE, owner), (RECYCLE, owner), (LIST_BUY, owner), (LIST_GROW, owner),
                        (ACQUIRE, acquire_owner), (CELL_PUSH, acquire_owner), (CELL_BACK, acquire_owner)):
        entry = symbols[symbol]
        section = pe.get_section_by_rva(entry["address"] - base)
        require(entry["function"] and entry["owner"] == obj and section and
                section.Characteristics & 0x20000000 and not section.Characteristics & 0x80000000,
                "texture query CIL owner differs")
    start = symbols[root]["address"]
    exports = {e.name.decode(): base + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
    require(exports == {n: symbols[n]["address"] for n in (SYMBOL, BIND, RESET, RELEASE, ACQUIRE)},
            "texture query export graph differs")
    following = min((s["address"] for s in symbols.values() if s["function"] and s["address"] > start), default=0)
    require(0 < following - start < size + 16, "no nearby next texture query owner")
    span = common.pe_bytes(pe, start, following - start)
    raw = span.rstrip(b"\xcc")
    require(len(raw) == size and 0 < len(span) - size < 16, "texture query extent differs")
    instructions = common.closed_body(raw, start)
    c = common.coff()
    original = c.target_bytes(target, va, size)
    original_instructions = common.closed_body(original, va)

    backend = symbols[GLOBAL]
    address = backend["address"]
    section = pe.get_section_by_rva(address - base)
    require(not backend["function"] and backend["owner"] == Path(IMAGE).with_suffix(".lifetime.ltcg.obj").name and
            section and section.Characteristics & 0x80000000 and not section.Characteristics & 0x20000000,
            "not the owning D3D backend data section")
    require(c.target_bytes(image, address, 0x1B8, allow_virtual_zero=True) ==
            c.target_bytes(target, 0x8A0E10, 0x1B8, allow_virtual_zero=True), "backend static storage differs")
    known = verify_literals(pe, symbols, target)

    source_iat, native_iat = iat(pe), iat(pefile.PE(data=target))
    enter, leave = b"EnterCriticalSection", b"LeaveCriticalSection"
    require((native_iat[enter], native_iat[leave]) == (0x85711C, 0x857118), "native lock IAT differs")
    # Fixed field offsets and roles were reviewed against each complete native body.
    if root == SYMBOL:
        globals_ = {0x2F: 4, 0x82: 4}
        imports = {0x35: enter, 0x88: leave}
        callees = {0x3D: (LOOKUP, 0x405400)}
    elif root == RECYCLE:
        require(all(i.bytes == b"\xc2\x04\0" for i in instructions if i.mnemonic == "ret")
                and symbols["__invalid_parameter_noinfo"]["owner"] == "libcmt:invarg.obj",
                "resource recycle stack ABI or CRT provider differs")
        verify_recycle_caller(pe, symbols, target)
        globals_ = {}
        imports = {0x18: enter, 0x9A: leave}
        callees = {0x34: ("__invalid_parameter_noinfo", 0x81FF70),
                   0x57: ("__invalid_parameter_noinfo", 0x81FF70),
                   0x7C: (LIST_BUY, 0x415530), 0x87: (LIST_GROW, 0x4029D0)}
    elif root == CELL_BACK:
        verify_cell_back_caller(pe, symbols, target)
        require(all(i.bytes == b"\xc3" for i in instructions if i.mnemonic == "ret")
                and symbols["__invalid_parameter_noinfo"]["owner"] == "libcmt:invarg.obj",
                "texture cell access ABI or CRT provider differs")
        globals_, imports = {}, {}
        callees = dict.fromkeys((0x10, 0x28, 0x41), ("__invalid_parameter_noinfo", 0x81FF70))
    else:
        globals_ = {9: 0x1C, 23: 0x20, 36: 0x1A4, 52: 0x178, 60: 0x19C, 65: 0x160,
                    73: 0x160, 82: 4, 94: 0x1B0, 102: 0x1B0, 119: 0x1B0, 135: 0x24,
                    153: 0x24, 162: 0x20, 172: 0x158, 184: 4, 202: 0x20, 212: 0x24,
                    222: 0x1B0, 230: 0x1B0, 248: 0x1B0, 264: 4}
        imports = {88: enter, 190: leave, 270: leave}
        invalid = ("__invalid_parameter_noinfo", 0x81FF70)
        callees = {126: invalid, 255: invalid}
    expected = {off: (address + addend, 0x8A0E10 + addend, f"{GLOBAL}+{addend:#x}") for off, addend in globals_.items()}
    expected.update({off: (source_iat[api], native_iat[api], api.decode()) for off, api in imports.items()})
    relocations = [(base + r.rva - start, r.type) for block in pe.DIRECTORY_ENTRY_BASERELOC for r in block.entries
                   if r.type and start - 3 <= base + r.rva < start + size]
    require(sorted(relocations) == sorted((off, 3) for off in expected), "texture query HIGHLOW coverage differs")

    def address_fields(insns, origin):
        return {i.address - origin + offset: i for i in insns
                for offset, width in ((i.imm_offset, i.imm_size), (i.disp_offset, i.disp_size)) if width == 4}

    source_fields = address_fields(instructions, start)
    target_fields = address_fields(original_instructions, va)
    code = bytearray(raw)
    sites = []
    for off, (linked, native, symbol) in expected.items():
        require(off in source_fields and off in target_fields, "texture query relocation field differs")
        if off in imports:
            require(source_fields[off].bytes[:2] == b"\xff\x15", "texture query import opcode differs")
        require(struct.unpack_from("<I", raw, off)[0] == linked and
                struct.unpack_from("<I", original, off)[0] == native, "wrong texture query operand: " + symbol)
        struct.pack_into("<I", code, off, native)
        sites.append({"offset": off, "type": "DIR32", "symbol": symbol, "target": native})
    direct = {i.address - start + 1: i for i in instructions if i.bytes[0] == 0xE8}
    require(direct.keys() == callees.keys(), "texture query direct call sites differ")
    for off, (symbol, target_va) in callees.items():
        call = direct[off]
        edge_error = {SYMBOL: "wrong actual texture lookup provider", RESET: "wrong reset validation provider",
                      RECYCLE: "wrong resource recycle provider", CELL_BACK: "wrong cell access validation provider"}[root]
        require(call.size == 5 and symbols[symbol]["function"] and call.operands[0].imm == symbols[symbol]["address"],
                edge_error)
        struct.pack_into("<i", code, off, target_va - (va + off + 4))
        sites.append({"offset": off, "type": "REL32", "symbol": symbol, "target": target_va})
    differences = [{"offset": i, "compiled": a, "target": b} for i, (a, b) in enumerate(zip(code, original)) if a != b]
    return {"artifact_kind": "linked-pe", "unit": name, "result": "different" if differences else "exact",
            "size": size, "compared_size": size, "matched_compared_bytes": size - len(differences),
            "relocation_count": len(sites), "same_section_relocations": 0, "external_relocations": len(sites),
            "first_differences": differences[:16], "relocations": sorted(sites, key=lambda s: s["offset"]),
            "verified_literals": known, "linked_address": start, "following_CC": len(span) - size}


def compare_unit(name):
    validate(name, common.units()[name])
    image = common.local(IMAGE)
    receipt = json.loads(image.with_suffix(".link.json").read_text())
    require(receipt["schema"] == "th123-texture-query-pe-v3" and receipt["tools"] == tooling() and
            receipt["parsers"] == [capstone.__version__, pefile.__version__] and
            set(receipt["sha256"]) == artifacts(), "incomplete texture query receipt")
    for path, digest in receipt["sha256"].items():
        require(common.sha(common.local(path)) == digest, "stale texture query artifact/input: " + path)
    return compared_image(image.read_bytes(), image.with_suffix(".map").read_text(), common.coff().verified_target(), name)
