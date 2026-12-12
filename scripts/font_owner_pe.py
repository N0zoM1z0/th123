"""Complete native font-owner LTCG graph, including private list teardown."""
import json
import os
from pathlib import Path
import struct
import subprocess

import capstone
import pefile

import linked_pe as common
from linked_pe import require

CONTRACT = "font-owner-v1"
BUILD_ONCE_PER_IMAGE = True
SOURCE = "src/assets/TextFontOwner.cpp"
IMAGE = "build/assets/TextFontOwner.dll"
LOCK = "config/texture-query-inputs.json"
INPUTS = [LOCK, "src/assets/TextFontOwner.hpp"]
PROFILE = ["/O2", "/GL", "/GS", "/GR", "/EHsc", "/MT"]
CTOR = "??0TextFontOwner194@th123@@QAE@XZ"
DTOR = "??1TextFontOwner194@th123@@QAE@XZ"
CONFIGURE = "?configure@TextFontOwner194@th123@@QAEXPBUTextFontConfig128@2@@Z"
TIDY = "?_Tidy@?$list@PAIV?$allocator@PAI@std@@@std@@IAEXXZ"
BUY = "?_Buynode@?$list@PAIV?$allocator@PAI@std@@@std@@IAEPAU_Node@?$_List_nod@PAIV?$allocator@PAI@std@@@2@XZ"
INVALID = "__invalid_parameter_noinfo"
DELETE_ARRAY = "??_V@YAXPAX@Z"
DELETE = "??3@YAXPAX@Z"
NEW_ARRAY = "??_U@YAPAXI@Z"
NEW = "??2@YAPAXI@Z"
LITERAL = "??_C@_0P@GHFPNOJB@bad?5allocation?$AA@"
EXPORTS = (CTOR, DTOR, CONFIGURE)
# Offsets and named native destinations were read from the complete native
# owners, independently of the linked image. The 71-byte tidy is private;
# its receiver is passed in ESI by the real destructor.
SPEC = {
    "text-font-owner-ctor": (CTOR, 0x4116D0, 138, {0x44: BUY}),
    "text-font-owner-dtor": (DTOR, 0x411760, 210, {
        0x1F: INVALID, 0x28: DELETE_ARRAY, 0x3C: INVALID, 0x59: DELETE,
        0x7C: DELETE_ARRAY, 0x9E: DELETE, 0xC7: TIDY}),
    "text-font-owner-configure": (CONFIGURE, 0x411840, 439, {
        0x6B: DELETE_ARRAY, 0x8A: NEW_ARRAY, 0x15D: INVALID,
        0x166: DELETE_ARRAY, 0x17A: INVALID, 0x197: DELETE}),
    "text-font-color-list-tidy": (TIDY, 0x4085D0, 71, {0x23: DELETE, 0x37: DELETE}),
}
CODE = {s: va for s, va, _, _ in SPEC.values()} | {
    BUY: 0x412C80, INVALID: 0x81FF70, DELETE_ARRAY: 0x820846,
    DELETE: 0x81F6FA, NEW_ARRAY: 0x7FB991, NEW: 0x81FBDC,
}
CRT = {INVALID: "invarg.obj", DELETE_ARRAY: "delete2.obj",
       DELETE: "delete.obj", NEW_ARRAY: "new2.obj", NEW: "new.obj"}


def recipe(name):
    sym, va, size, _ = SPEC[name]
    return {"artifact_kind": "linked-pe", "linked_contract": CONTRACT,
            "source": SOURCE, "object": IMAGE, "profile": PROFILE,
            "symbol": sym, "target_address": va, "size": size,
            "compare_size": size, "inputs": INPUTS}


def validate(name):
    units = {n: u for n, u in common.units().items() if u["object"] == IMAGE}
    require(name in SPEC and units == {n: recipe(n) for n in SPEC}, "font owner recipe differs")


def artifacts():
    image = common.local(IMAGE)
    return image, image.with_suffix(".map"), image.with_suffix(".ltcg.obj")


def tooling():
    runtime = json.loads(common.local(LOCK).read_text())["cpp_runtime"]
    path = common.ROOT / ".tools/msvc80-sp1/lib/libcpmt.lib"
    require(runtime["path"] == "lib/libcpmt.lib" and path.stat().st_size == runtime["size"]
            and common.sha(path) == runtime["sha256"], "font C++ runtime differs")
    return {**common.tool_inputs(), str(path.relative_to(common.ROOT)): common.sha(path)}


def fingerprints():
    paths = {*artifacts(), *(common.local(p) for p in [SOURCE, *INPUTS,
             "config/match-units.toml", "config/target.toml", "config/tools.lock.toml",
             "scripts/linked_pe.py", "scripts/font_owner_pe.py", "scripts/compare-coff-function.py",
             "scripts/compile-unit.sh", "scripts/run-headless-wine.sh"])}
    return {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(paths)}


def build(name):
    validate(name)
    tools = tooling()
    image, map_path, obj = artifacts()
    image.parent.mkdir(parents=True, exist_ok=True)
    receipt = image.with_suffix(".link.json")
    for p in (*artifacts(), receipt):
        p.unlink(missing_ok=True)
    vc = common.ROOT / ".tools/msvc80-sp1"
    win = lambda p: "Z:" + str(p.resolve()).replace("/", "\\")
    env = os.environ.copy()
    for k in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH", "TH123_EXTRA_INCLUDE_DIRS",
              "TH123_MSVC8_ROOT", "TH123_WINEPREFIX", "WINE"):
        env.pop(k, None)
    env["WINEPATH"] = win(vc / "bin")
    libs = [vc / p for p in ("lib/libcmt.lib", "lib/libcpmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib")]
    commands = [
        ["scripts/compile-unit.sh", SOURCE, str(obj), *PROFILE],
        ["scripts/run-headless-wine.sh", "wine", str(vc / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
         "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/BASE:0x10000000", "/FIXED:NO",
         "/MAP:" + win(map_path), "/OUT:" + win(image), *["/EXPORT:" + s for s in EXPORTS],
         *map(win, [obj, *libs])],
    ]
    for cmd, out in zip(commands, (obj, image), strict=True):
        log = out.with_suffix(".build.log")
        with log.open("w") as stream:
            proc = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=120)
        require(proc.returncode == 0, "font owner build failed: " + str(log))
    result = {"schema": CONTRACT, "commands": commands, "tools": tools, "sha256": fingerprints(),
              "parsers": {"capstone": capstone.__version__, "pefile": pefile.__version__}}
    receipt.write_text(json.dumps(result, indent=2) + "\n")
    return result


def compare_artifact(name, image, map_text, target):
    require(name in SPEC, "unreviewed font owner")
    pe = pefile.PE(data=image)
    require((pe.FILE_HEADER.Machine, pe.OPTIONAL_HEADER.Magic) == (0x14C, 0x10B), "not an i386 PE")
    base = pe.OPTIONAL_HEADER.ImageBase
    symbols = common.map_symbols(map_text)
    va = lambda s: symbols[s]["address"]
    exports = {e.name.decode("ascii"): base + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
    require(exports == {s: va(s) for s in EXPORTS}, "unexpected font exports")
    owner = artifacts()[2].name
    for s in (*EXPORTS, TIDY, BUY):
        require(symbols[s]["function"] and symbols[s]["owner"] == owner, "wrong font owner: " + s)
        require(not any(z.startswith(("__ehhandler$", "__catch$")) and s in z for z in symbols),
                "unexpected font EH owner")
    for s, provider in CRT.items():
        require(symbols[s]["function"] and symbols[s]["owner"] == "libcmt:" + provider, "wrong CRT provider: " + s)
    authored = {s for s, z in symbols.items() if z["owner"] == owner and s.startswith(("??_C@", "__real@", "__xmm@"))}
    require(authored == {LITERAL}, "unexpected font literals")
    c = common.coff()
    require(common.pe_bytes(pe, va(LITERAL), 15, True) == c.target_bytes(target, 0x870F7C, 15),
            "font allocation literal differs")
    relocations = {base + r.rva for block in pe.DIRECTORY_ENTRY_BASERELOC for r in block.entries if r.type}

    def verify(sym, address, size, calls):
        start = va(sym)
        end = min(z["address"] for z in symbols.values() if z["function"] and z["address"] > start)
        require(0 < end - start - size < 16, "font owner extent differs")
        span = common.pe_bytes(pe, start, end - start)
        require(span[size:] == b"\xcc" * (end - start - size), "non-alignment tail in linked owner")
        require(c.target_bytes(target, address + size, (-size) % 16) == b"\xcc" * ((-size) % 16),
                "native font boundary differs")
        section = pe.get_section_by_rva(start - base)
        require(section is not None and section.Characteristics & 0x20000000
                and not section.Characteristics & 0x80000000 and section.contains_rva(end - 1 - base),
                "invalid font code section")
        require(not any(start <= r < end for r in relocations), "unexpected font PE relocation")
        body = bytearray(span[:size])
        native = c.target_bytes(target, address, size)
        common.closed_body(native, address)
        sites = set()
        for i in common.closed_body(body, start):
            for op in i.operands:
                if op.type == capstone.x86.X86_OP_MEM:
                    require(op.mem.base and (not op.mem.segment or
                            (sym == CONFIGURE and i.address - start == 0x17 and i.bytes == b"\xf3\xa5"
                             and op.mem.segment == capstone.x86.X86_REG_ES)),
                            "unexpected absolute or segment-relative font memory operand")
            if i.group(capstone.CS_GRP_CALL):
                off = i.address - start
                require(off in calls and i.bytes[0] == 0xE8 and i.size == 5
                        and i.operands[0].imm == va(calls[off]), "unexpected font call")
                dest = CODE[calls[off]]
                require(native[off] == 0xE8 and address + off + 5 + struct.unpack_from("<i", native, off+1)[0] == dest,
                        "wrong native font call")
                struct.pack_into("<i", body, off+1, dest - address - off - 5)
                sites.add(off)
        require(sites == set(calls) and body == native, "font bound bytes differ: " + sym)
        return len(sites)

    # Verify all real provider/caller edges, not just the selected entry.
    # The sentinel already has a separate accepted unit; it earns no credit here.
    verify(BUY, 0x412C80, 26, {0x2: NEW})
    counts = {n: verify(*spec) for n, spec in SPEC.items()}
    _, _, size, _ = SPEC[name]
    return {"result": "exact", "matched_compared_bytes": size, "compared_size": size,
            "relocation_count": counts[name], "same_section_relocations": 0,
            "external_relocations": counts[name]}


def compare_unit(name):
    validate(name)
    image, map_path, _ = artifacts()
    receipt = json.loads(image.with_suffix(".link.json").read_text())
    require(receipt.get("schema") == CONTRACT and receipt.get("tools") == tooling()
            and receipt.get("sha256") == fingerprints()
            and receipt.get("parsers") == {"capstone": capstone.__version__, "pefile": pefile.__version__},
            "stale font owner receipt")
    return compare_artifact(name, image.read_bytes(), map_path.read_text(), common.coff().verified_target())
