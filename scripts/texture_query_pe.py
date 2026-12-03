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
SOURCE = "src/assets/TextureSizeQuery.cpp"
IMAGE = "build/assets/TextureSizeQuery.dll"
LOCK = "config/texture-query-inputs.json"
PROFILE = ["/O2", "/GL", "/GS", "/GR", "/EHsc", "/MT"]
SYMBOL = "?get_texture_size@TitleResourceManager@th123@@QAEXIPAI0@Z"
LOOKUP = "?lookup_token@CHandleManager4@th123@@QAEPAPAXI@Z"
BIND = "?bind_texture@TitleResourceManager@th123@@QAEXUDesignTextureHandle@2@H@Z"
GLOBAL = "?g_d3d_backend@th123@@3UD3DBackend@1@A"
VA, SIZE = 0x405200, 148
PROVIDERS = ["src/engine/D3DBackendLifetime.cpp", "src/engine/CriticalSectionWrapper.cpp",
             "src/engine/D3DBackendShutdown.cpp"]
HEADERS = ["src/assets/ResourceHandleManager.hpp", "src/engine/ColorInterface.hpp",
           "src/engine/CriticalSectionWrapper.hpp", "src/engine/D3DBackend.hpp",
           "src/engine/D3DTextureQuery.hpp", "src/engine/SceneBase.hpp", "src/engine/Sprite.hpp",
           "src/engine/TextureHandleValue.hpp", "src/ui/MenuCursor.hpp", "src/ui/Tile.hpp", "src/ui/Title.hpp"]
INPUTS = sorted([LOCK, *PROVIDERS, *HEADERS])
CIL_SUFFIXES = [".ltcg.obj", ".lifetime.ltcg.obj", ".lock.ltcg.obj"]
COFF_SUFFIXES = [".literals.obj", ".lifetime.literals.obj", ".lock.literals.obj", ".shutdown.obj"]


def validate(name, unit):
    require(name == UNIT and unit == {
        "artifact_kind": "linked-pe", "linked_contract": "texture-query-v1", "source": SOURCE,
        "object": IMAGE, "profile": PROFILE, "symbol": SYMBOL, "target_address": VA,
        "size": SIZE, "compare_size": SIZE, "provider_source_lock": LOCK, "inputs": INPUTS,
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

    sources = [SOURCE, *PROVIDERS]
    for suffixes, profile in ((CIL_SUFFIXES, PROFILE), (COFF_SUFFIXES, [f for f in PROFILE if f != "/GL"])):
        for source, suffix in zip(sources, suffixes):
            obj = image.with_suffix(suffix)
            obj.unlink(missing_ok=True)
            run(["scripts/compile-unit.sh", source, str(obj), *profile], obj.with_suffix(".compile.log"))
    objects = [image.with_suffix(s) for s in [*CIL_SUFFIXES, ".shutdown.obj"]]
    libraries = [vc / n for n in ("lib/libcmt.lib", "lib/libcpmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib")]
    for path in (image, image.with_suffix(".map")):
        path.unlink(missing_ok=True)
    run(["scripts/run-headless-wine.sh", "wine", str(vc / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
         "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/BASE:0x10000000", "/FIXED:NO",
         "/MAP:" + win(image.with_suffix(".map")), "/OUT:" + win(image),
         "/EXPORT:" + SYMBOL, "/EXPORT:" + BIND, *map(win, [*objects, *libraries])], image.with_suffix(".link.log"))
    receipt.write_text(json.dumps({"schema": "th123-texture-query-pe-v1", "tools": tools, "commands": commands,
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
    owners = {image.with_suffix(suffix).name for suffix in CIL_SUFFIXES + [".shutdown.obj"]}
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


def compared_image(image, map_text, target):
    pe = pefile.PE(data=image)
    require(pe.FILE_HEADER.Machine == 0x14C and pe.OPTIONAL_HEADER.Magic == 0x10B, "not an x86 linked image")
    symbols = common.map_symbols(map_text)
    owner = Path(IMAGE).with_suffix(".ltcg.obj").name
    base = pe.OPTIONAL_HEADER.ImageBase
    for name in (SYMBOL, BIND, LOOKUP):
        entry = symbols[name]
        section = pe.get_section_by_rva(entry["address"] - base)
        require(entry["function"] and entry["owner"] == owner and section and
                section.Characteristics & 0x20000000 and not section.Characteristics & 0x80000000,
                "texture query CIL owner differs")
    start = symbols[SYMBOL]["address"]
    exports = {e.name.decode(): base + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
    require(exports == {n: symbols[n]["address"] for n in (SYMBOL, BIND)}, "texture query export graph differs")
    following = min((s["address"] for s in symbols.values() if s["function"] and s["address"] > start), default=0)
    require(0 < following - start < SIZE + 16, "no nearby next texture query owner")
    span = common.pe_bytes(pe, start, following - start)
    raw = span.rstrip(b"\xcc")
    require(len(raw) == SIZE and 0 < len(span) - SIZE < 16, "texture query extent differs")
    instructions = common.closed_body(raw, start)
    c = common.coff()
    original = c.target_bytes(target, VA, SIZE)
    common.closed_body(original, VA)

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
    # These are the only five fields allowed to move. Check their actual
    # addresses and opcode roles before applying the independently bound VAs.
    expected = {0x2F: (address + 4, 0x8A0E14, "lock subobject"),
                0x35: (source_iat[enter], native_iat[enter], enter.decode()),
                0x82: (address + 4, 0x8A0E14, "lock subobject"),
                0x88: (source_iat[leave], native_iat[leave], leave.decode())}
    highlow = [base + r.rva for block in pe.DIRECTORY_ENTRY_BASERELOC for r in block.entries
               if r.type == 3 and start - 3 <= base + r.rva < start + SIZE]
    all_relocs = [r for block in pe.DIRECTORY_ENTRY_BASERELOC for r in block.entries
                  if r.type != 0 and start - 3 <= base + r.rva < start + SIZE]
    require(len(all_relocs) == len(highlow) == len(expected) and set(highlow) == {start + off for off in expected},
            "texture query HIGHLOW coverage differs")
    by_offset = {i.address - start: i for i in instructions}
    code = bytearray(raw)
    sites = []
    for off, (linked, native, name) in expected.items():
        site = by_offset[off - (1 if name == "lock subobject" else 2)]
        require((site.size == 5 and site.bytes[0] == 0x68) if name == "lock subobject" else
                (site.size == 6 and site.bytes[:2] == b"\xff\x15"), "texture query relocation opcode differs")
        require(struct.unpack_from("<I", raw, off)[0] == linked, "wrong texture query operand: " + name)
        struct.pack_into("<I", code, off, native)
        sites.append({"offset": off, "type": "DIR32", "symbol": name, "target": native})
    calls = [i.address - start for i in instructions if i.group(capstone.CS_GRP_CALL)]
    require(calls == [0x33, 0x3C, 0x50, 0x61, 0x7F, 0x86], "texture query call graph shape differs")
    call = by_offset[0x3C]
    require(call.size == 5 and call.bytes[0] == 0xE8 and call.operands[0].imm == symbols[LOOKUP]["address"],
            "wrong actual texture lookup provider")
    struct.pack_into("<i", code, 0x3D, 0x405400 - (VA + 0x41))
    sites.append({"offset": 0x3D, "type": "REL32", "symbol": LOOKUP, "target": 0x405400})
    differences = [{"offset": i, "compiled": a, "target": b} for i, (a, b) in enumerate(zip(code, original)) if a != b]
    return {"artifact_kind": "linked-pe", "unit": UNIT, "result": "different" if differences else "exact",
            "size": SIZE, "compared_size": SIZE, "matched_compared_bytes": SIZE - len(differences),
            "relocation_count": len(sites), "same_section_relocations": 0, "external_relocations": len(sites),
            "first_differences": differences[:16], "relocations": sorted(sites, key=lambda s: s["offset"]),
            "verified_literals": known, "linked_address": start, "following_CC": len(span) - SIZE}


def compare_unit(name):
    validate(name, common.units()[name])
    image = common.local(IMAGE)
    receipt = json.loads(image.with_suffix(".link.json").read_text())
    require(receipt["schema"] == "th123-texture-query-pe-v1" and receipt["tools"] == tooling() and
            receipt["parsers"] == [capstone.__version__, pefile.__version__] and
            set(receipt["sha256"]) == artifacts(), "incomplete texture query receipt")
    for path, digest in receipt["sha256"].items():
        require(common.sha(common.local(path)) == digest, "stale texture query artifact/input: " + path)
    return compared_image(image.read_bytes(), image.with_suffix(".map").read_text(), common.coff().verified_target())
