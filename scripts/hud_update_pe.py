"""Cold LTCG replay of the complete battle HUD record update."""
import json
import os
from pathlib import Path
import re
import struct
import subprocess

import capstone
import pefile

import linked_pe as common
from linked_pe import require

CONTRACT = "hud-update-v1"
BUILD_ONCE_PER_IMAGE = True
NAME = "battle-info-record-update-runtime"
SOURCE = "src/battle/BattleInfoRecordUpdate.cpp"
IMAGE = Path("build/battle/BattleInfoRecordUpdate.dll")
SYMBOL = "?update_runtime_46ff30@BattleInfoRecordF8@th123@@QAEXXZ"
VA, SIZE = 0x47F280, 2005
INVALID, INVALID_VA = "__invalid_parameter_noinfo", 0x81FF70
CALLS = {0x4B3, 0x4D0, 0x4E7}
VIRTUAL_CALL = 0x749


def headers():
    seen = set()

    def visit(path):
        for include in re.findall(r'^\s*#\s*include\s*"([^"]+)"', path.read_text(), re.M):
            candidates = [path.parent / include, common.ROOT / "src" / include]
            header = next((p.resolve() for p in candidates if p.is_file()), None)
            require(header is not None and header.is_relative_to(common.ROOT / "src"),
                    "unresolved/nonlocal HUD header: " + include)
            if header not in seen:
                seen.add(header)
                visit(header)
    visit(common.local(SOURCE))
    return sorted(str(p.relative_to(common.ROOT)) for p in seen)


def contract():
    return {"artifact_kind": "linked-pe", "linked_contract": CONTRACT, "source": SOURCE,
            "object": str(IMAGE), "profile": common.PROFILE, "symbol": SYMBOL,
            "target_address": VA, "size": SIZE, "compare_size": SIZE, "inputs": headers()}


def validate(name):
    units = {n: u for n, u in common.units().items() if u["object"] == str(IMAGE)}
    require(name == NAME and units == {NAME: contract()}, "HUD recipe differs")


def artifacts():
    image = common.local(str(IMAGE))
    return image, image.with_suffix(".map"), image.with_suffix(".ltcg.obj")


def fingerprints():
    paths = {*artifacts(), *[common.local(p) for p in [SOURCE, *headers(),
             "config/match-units.toml", "config/target.toml", "config/tools.lock.toml",
             "scripts/linked_pe.py", "scripts/hud_update_pe.py", "scripts/compare-coff-function.py",
             "scripts/compile-unit.sh", "scripts/run-headless-wine.sh"]]}
    return {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(paths)}


def tool_inputs():
    result = common.tool_inputs()
    for name in ("lib/libcmt.lib", "lib/libcpmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib"):
        path = common.ROOT / ".tools/msvc80-sp1" / name
        result[str(path.relative_to(common.ROOT))] = common.sha(path)
    return result


def build(name):
    validate(name)
    tools = tool_inputs()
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
        ["scripts/compile-unit.sh", SOURCE, str(obj), *common.PROFILE],
        ["scripts/run-headless-wine.sh", "wine", str(vc / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
         "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/BASE:0x10000000", "/FIXED:NO",
         "/MAP:" + win(map_path), "/OUT:" + win(image), "/EXPORT:" + SYMBOL, *map(win, [obj, *libs])],
    ]
    for cmd, out in zip(commands, (obj, image), strict=True):
        log = out.with_suffix(".build.log")
        with log.open("w") as stream:
            proc = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=120)
        require(proc.returncode == 0, "HUD build failed: " + str(log))
    result = {"schema": CONTRACT, "commands": commands, "tools": tools, "sha256": fingerprints(),
              "parsers": {"capstone": capstone.__version__, "pefile": pefile.__version__}}
    receipt.write_text(json.dumps(result, indent=2) + "\n")
    return result


def compare_artifact(image, map_text, target):
    pe = pefile.PE(data=image)
    require((pe.FILE_HEADER.Machine, pe.OPTIONAL_HEADER.Magic) == (0x14C, 0x10B), "not an i386 PE")
    base = pe.OPTIONAL_HEADER.ImageBase
    symbols = common.map_symbols(map_text)
    start = symbols[SYMBOL]["address"]
    exports = {e.name.decode("ascii"): base + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
    require(exports == {SYMBOL: start}, "unexpected HUD export")
    for sym, owner in ((SYMBOL, artifacts()[2].name), (INVALID, "libcmt:invarg.obj")):
        require(symbols[sym]["function"] and symbols[sym]["owner"] == owner, "wrong HUD provider: " + sym)
    require(not any(s.startswith(("__ehhandler$", "__catch$")) and SYMBOL in s for s in symbols),
            "unexpected HUD EH owner")
    end = min(v["address"] for v in symbols.values() if v["function"] and v["address"] > start)
    require(end - start == SIZE, "HUD owner extent differs")
    section = pe.get_section_by_rva(start - base)
    require(section is not None and section.Characteristics & 0x20000000
            and not section.Characteristics & 0x80000000 and section.contains_rva(end - 1 - base),
            "invalid HUD code section")
    relocs = {base + r.rva for block in pe.DIRECTORY_ENTRY_BASERELOC for r in block.entries if r.type}
    require(not any(start <= r < end for r in relocs), "unexpected HUD PE relocation")
    body = bytearray(common.pe_bytes(pe, start, SIZE))
    c = common.coff()
    native = c.target_bytes(target, VA, SIZE)
    # Virtual spawn slot and spawned object's action setter, both observed in native vtables.
    require(struct.unpack("<I", c.target_bytes(target, 0x85B4B0, 4))[0] == 0x47E7B0
            and struct.unpack("<I", c.target_bytes(target, 0x85B4D4, 4))[0] == 0x438CA0,
            "HUD effect ABI evidence differs")
    calls, virtual_calls = set(), set()
    for i in common.closed_body(body, start):
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_MEM:
                require(op.mem.base and not op.mem.segment, "unexpected absolute HUD memory operand")
        if i.group(capstone.CS_GRP_RET):
            require(i.bytes == b"\xc3", "unexpected HUD return")
        if i.group(capstone.CS_GRP_CALL):
            off = i.address - start
            if off == VIRTUAL_CALL:
                require(i.bytes == b"\xff\xd2", "unexpected HUD virtual call")
                virtual_calls.add(off)
            else:
                require(off in CALLS and i.bytes[0] == 0xe8 and i.size == 5
                        and i.operands[0].imm == symbols[INVALID]["address"], "unexpected HUD direct call")
                require(native[off] == 0xe8 and VA + off + 5 + struct.unpack_from("<i", native, off+1)[0] == INVALID_VA,
                        "wrong native HUD direct call")
                struct.pack_into("<i", body, off+1, INVALID_VA - VA - off - 5)
                calls.add(off)
    require(calls == CALLS and virtual_calls == {VIRTUAL_CALL} and body == native, "HUD bound bytes differ")
    return {"result": "exact", "matched_compared_bytes": SIZE, "compared_size": SIZE,
            "relocation_count": len(calls), "same_section_relocations": 0, "external_relocations": len(calls)}


def compare_unit(name):
    validate(name)
    image, map_path, _ = artifacts()
    receipt = json.loads(image.with_suffix(".link.json").read_text())
    require(receipt.get("schema") == CONTRACT and receipt.get("tools") == tool_inputs()
            and receipt.get("sha256") == fingerprints()
            and receipt.get("parsers") == {"capstone": capstone.__version__, "pefile": pefile.__version__},
            "stale HUD receipt")
    return compare_artifact(image.read_bytes(), map_path.read_text(), common.coff().verified_target())
