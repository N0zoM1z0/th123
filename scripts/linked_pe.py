"""Bounded VC8 linked-PE oracle for complete, direct-call memory-codec owners.

Providers are real upstream COFF sources. No stubs, absolute function symbols,
instruction masks, synthesized COFF, or linked library coverage are used.
Unsupported control flow, address operands and payloads fail closed.
"""
from pathlib import Path
import hashlib
import importlib.util
import json
import os
import re
import struct
import subprocess
import tomllib

import capstone
import pefile

ROOT = Path(__file__).resolve().parents[1]
PROFILE = ["/O2", "/GL", "/GS-", "/GR", "/EHsc", "/MT"]


def require(condition, message):
    if not condition:
        raise ValueError(message)


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def local(name):
    path = ROOT / name
    require(not Path(name).is_absolute() and path.resolve().is_relative_to(ROOT), "nonlocal input")
    return path


def coff():
    spec = importlib.util.spec_from_file_location("coff", ROOT / "scripts/compare-coff-function.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def units():
    return tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]


def backend(name):
    """Select an explicitly reviewed linked contract; never relax codec rules."""
    unit = units()[name]
    if unit.get("linked_contract") == "file-loading-v1":
        import file_loading_pe
        return file_loading_pe
    if unit.get("linked_contract") == "string-iterators-v1":
        import string_iterators_pe
        return string_iterators_pe
    if unit.get("linked_contract") == "texture-query-v1":
        import texture_query_pe
        return texture_query_pe
    if unit.get("linked_contract") == "texture-file-v1":
        import texture_file_pe
        return texture_file_pe
    if unit.get("linked_contract") == "design-render-v1":
        import design_render_pe
        return design_render_pe
    if unit.get("linked_contract") == "design-loader-v1":
        import design_loader_pe
        return design_loader_pe
    if unit.get("linked_contract") == "script-command-v1":
        import script_command_pe
        return script_command_pe
    if unit.get("linked_contract") == "texture-manager-lifetime-v1":
        import texture_manager_lifetime_pe
        return texture_manager_lifetime_pe
    if unit.get("linked_contract") == "font-owner-v1":
        import font_owner_pe
        return font_owner_pe
    if unit.get("linked_contract") == "font-markup-v1":
        import font_markup_pe
        return font_markup_pe
    if unit.get("linked_contract") == "number-render-v1":
        import number_render_pe
        return number_render_pe
    if unit.get("linked_contract") == "select-vector-v1":
        import select_vector_pe
        return select_vector_pe
    if unit.get("linked_contract") == "hud-update-v1":
        import hud_update_pe
        return hud_update_pe
    require("linked_contract" not in unit, "unsupported linked contract")
    from types import SimpleNamespace
    return SimpleNamespace(build=build, compare_unit=compare_unit)


def validate(unit):
    require(unit["artifact_kind"] == "linked-pe", "not a linked-PE unit")
    require(unit["profile"] == PROFILE, "unsupported linked compiler profile")
    require(unit.get("compare_size", unit["size"]) == unit["size"], "linked switch payload unsupported")
    require(unit["provider_source_lock"] == "config/zlib-source-lock.json", "unsupported provider graph")
    require(unit["object"].startswith("build/") and Path(unit["object"]).suffix == ".dll", "invalid linked output")
    require(unit["source"] == "src/assets/ReplayCodec.cpp", "unreviewed linked source contract")
    for path in [unit["source"], *unit["inputs"], unit["object"]]:
        local(path)


def providers(unit):
    validate(unit)
    lock = json.loads(local(unit["provider_source_lock"]).read_text())
    require((lock["repository"], lock["commit"], lock["tag"]) ==
            ("https://github.com/madler/zlib", "abf180a067223611620dd97dd5681df7c7fa7c9b", "v1.2.3"),
            "provider identity differs")
    require(len({r["path"] for r in lock["files"]}) == len(lock["files"]), "duplicate provider input")
    paths = []
    for record in lock["files"]:
        path = local("third_party/zlib-1.2.3/" + record["path"])
        require(path.relative_to(ROOT).as_posix() in unit["inputs"], "provider absent from unit inputs")
        data = path.read_bytes()
        require(len(data) == record["size"] and hashlib.sha256(data).hexdigest() == record["sha256"] and
                hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest() == record["git_blob_sha1"],
                "upstream provider bytes differ: " + str(path))
        paths.append(path)
    require({p.name for p in paths if p.suffix == ".c"} ==
            {"adler32.c", "compress.c", "crc32.c", "deflate.c", "inffast.c", "inflate.c", "inftrees.c", "trees.c", "zutil.c"},
            "memory-codec provider closure differs")
    require(set(unit["inputs"]) == {"src/assets/ReplayCodec.hpp", unit["provider_source_lock"],
                                     *[str(p.relative_to(ROOT)) for p in paths]}, "linked dependency closure differs")
    return paths


def tool_inputs():
    tools = ROOT / ".tools/msvc80-sp1"
    lock = tomllib.loads((ROOT / "config/tools.lock.toml").read_text())["msvc8_sp1"]
    records = [*lock["components"].values(), *lock["linked_inputs"].values()]
    result = {}
    for record in records:
        path = tools / record["path"]
        require(sha(path) == record["sha256"], "linked tool/library hash differs")
        result[str(path.relative_to(ROOT))] = sha(path)
    # System headers participate in preprocessing, including the CIL input.
    for folder in (tools / "include", tools / "PlatformSDK/Include"):
        for path in sorted(folder.rglob("*")):
            if path.is_file():
                result[str(path.relative_to(ROOT))] = sha(path)
    return result


def build(name):
    all_units = units()
    unit = all_units[name]
    source_paths = providers(unit)
    peers = {n: u for n, u in all_units.items() if u["object"] == unit["object"]}
    for peer in peers.values():
        validate(peer)
        require(all(peer[k] == unit[k] for k in ("source", "inputs", "profile", "provider_source_lock")),
                "inconsistent linked build group")
    tools = ROOT / ".tools/msvc80-sp1"
    pinned = tool_inputs()
    image = local(unit["object"])
    image.parent.mkdir(parents=True, exist_ok=True)
    folder = image.with_suffix(".sdk")
    folder.mkdir(exist_ok=True)
    obj = image.with_suffix(".ltcg.obj")
    map_path = image.with_suffix(".map")
    for path in (image, map_path, image.with_suffix(".link.json")):
        path.unlink(missing_ok=True)
    environment = os.environ.copy()
    for key in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH", "TH123_EXTRA_INCLUDE_DIRS",
                "TH123_MSVC8_ROOT", "TH123_WINEPREFIX", "WINE"):
        environment.pop(key, None)
    environment["TH123_EXTRA_INCLUDE_DIRS"] = str(ROOT / "third_party/zlib-1.2.3")
    win = lambda p: "Z:" + str(p.resolve()).replace("/", "\\")
    environment["WINEPATH"] = win(tools / "bin")
    commands = []
    objects = []
    for source in source_paths:
        if source.suffix != ".c":
            continue
        output = folder / (source.stem + ".obj")
        output.unlink(missing_ok=True)
        commands.append((["scripts/compile-unit.sh", str(source), str(output), "/TC", "/O2", "/MT", "/GS-"],
                         output.with_suffix(".compile.log")))
        objects.append(output)
    obj.unlink(missing_ok=True)
    commands.append((["scripts/compile-unit.sh", unit["source"], str(obj), *PROFILE],
                     image.with_suffix(".compile.log")))
    libraries = [tools / p for p in ("lib/libcmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib")]
    command = ["scripts/run-headless-wine.sh", "wine", str(tools / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
               "/NODEFAULTLIB", "/OPT:NOICF", "/OPT:REF", "/BASE:0x10000000", "/FIXED:NO",
               "/MAP:" + win(map_path), "/OUT:" + win(image)]
    command += ["/EXPORT:" + p["symbol"] for p in peers.values()]
    command += [win(p) for p in [obj, *objects, *libraries]]
    commands.append((command, image.with_suffix(".link.log")))
    for command, log_path in commands:
        with log_path.open("w") as log:
            result = subprocess.run(command, cwd=ROOT, env=environment, stdout=log, stderr=subprocess.STDOUT, timeout=180)
        require(result.returncode == 0, "linked build failed: " + str(log_path))
    paths = receipt_paths(unit, source_paths)
    metadata = {"schema": "th123-linked-pe-v1", "units": list(peers), "commands": [c for c, _ in commands],
                "sha256": {str(p.relative_to(ROOT)): sha(p) for p in sorted(paths)}, "tools": pinned,
                "parsers": {"capstone": capstone.__version__, "pefile": pefile.__version__}}
    image.with_suffix(".link.json").write_text(json.dumps(metadata, indent=2) + "\n")
    return metadata


def receipt_paths(unit, source_paths):
    image = local(unit["object"])
    return {local(unit["source"]), *map(local, unit["inputs"]), image, image.with_suffix(".map"),
            image.with_suffix(".ltcg.obj"),
            *[image.with_suffix(".sdk") / (p.stem + ".obj") for p in source_paths if p.suffix == ".c"],
            *[ROOT / p for p in ("config/match-units.toml", "config/target.toml", "config/tools.lock.toml",
                                "scripts/linked_pe.py", "scripts/compile-unit.sh", "scripts/run-headless-wine.sh",
                                "scripts/build-linked-unit.py", "scripts/compare-linked-function.py") ]}


def verify_receipt(name, unit, metadata):
    source_paths = providers(unit)
    peers = {n for n, u in units().items() if u["object"] == unit["object"]}
    require(metadata["schema"] == "th123-linked-pe-v1" and set(metadata["units"]) == peers and name in peers,
            "linked build receipt differs")
    require(metadata["parsers"] == {"capstone": capstone.__version__, "pefile": pefile.__version__}, "parser versions differ")
    require(set(metadata["sha256"]) == {str(p.relative_to(ROOT)) for p in receipt_paths(unit, source_paths)},
            "incomplete linked input/artifact receipt")
    require(metadata["tools"] == tool_inputs(), "linked tool/header provenance differs")
    for path, digest in metadata["sha256"].items():
        require(sha(local(path)) == digest, "stale linked input/artifact: " + path)


def map_symbols(text):
    symbols = {}
    for line in text.splitlines():
        parts = line.split()
        if len(parts) < 4 or not re.fullmatch(r"[0-9a-fA-F]{4}:[0-9a-fA-F]{8}", parts[0]):
            continue
        if not re.fullmatch(r"[0-9a-fA-F]{8}", parts[2]):
            continue
        function = parts[3] == "f"
        require(parts[1] not in symbols, "ambiguous MAP symbol: " + parts[1])
        symbols[parts[1]] = {"address": int(parts[2], 16), "function": function, "owner": parts[-1]}
    return symbols


def pe_bytes(pe, va, size, readonly=False):
    rva = va - pe.OPTIONAL_HEADER.ImageBase
    matches = [s for s in pe.sections if s.VirtualAddress <= rva and rva + size <= s.VirtualAddress + s.SizeOfRawData]
    require(len(matches) == 1 and size > 0, "linked extent leaves raw PE section")
    section = matches[0]
    if readonly:
        require(not section.Characteristics & 0x80000000, "literal in writable section")
    data = pe.get_data(rva, size)
    require(len(data) == size, "short linked PE read")
    return data


def closed_body(raw, start):
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    instructions = list(decoder.disasm(raw, start))
    require(instructions and sum(i.size for i in instructions) == len(raw) and instructions[-1].mnemonic == "ret",
            "owner does not close through complete RET")
    by_address = {i.address: i for i in instructions}
    pending, reached = [start], set()
    while pending:
        va = pending.pop()
        if va in reached:
            continue
        require(va in by_address, "CFG escapes owner or enters an instruction")
        instruction = by_address[va]
        reached.add(va)
        if instruction.group(capstone.CS_GRP_RET):
            continue
        require(not instruction.group(capstone.CS_GRP_INT) and instruction.mnemonic not in {"hlt", "ud2"}, "trap in owner")
        require(not instruction.group(capstone.x86.X86_GRP_BRANCH_RELATIVE) or
                instruction.group(capstone.CS_GRP_JUMP) or instruction.group(capstone.CS_GRP_CALL),
                "unsupported relative control flow")
        if instruction.group(capstone.CS_GRP_JUMP):
            require(len(instruction.operands) == 1 and instruction.operands[0].type == capstone.x86.X86_OP_IMM,
                    "indirect jumps/switch payload unsupported")
            pending.append(instruction.operands[0].imm)
            if instruction.mnemonic == "jmp":
                continue
        pending.append(va + instruction.size)
    require(reached == set(by_address), "unaccounted bytes in linked owner")
    return instructions


def compare_artifact(unit, image_data, map_text, target):
    """Compare actual linked bytes; also used by destructive negative tests on copies."""
    validate(unit)
    return compare_body(unit, image_data, map_text, target)


def compare_body(unit, image_data, map_text, target):
    """Shared strict byte/CFG/literal proof after a backend's recipe validation."""
    pe = pefile.PE(data=image_data)
    require(pe.FILE_HEADER.Machine == 0x14c and pe.OPTIONAL_HEADER.Magic == 0x10b, "non-i386 linked image")
    symbols = map_symbols(map_text)
    require(unit["symbol"] in symbols, "missing linked function")
    owner = symbols[unit["symbol"]]
    require(owner["function"] and owner["owner"] == Path(unit["object"]).with_suffix(".ltcg.obj").name,
            "root is not defined by the authored CIL input")
    start = owner["address"]
    exports = {e.name.decode("ascii"): pe.OPTIONAL_HEADER.ImageBase + e.address
               for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
    require(exports.get(unit["symbol"]) == start, "export/MAP owner disagreement")
    following = sorted({s["address"] for s in symbols.values() if s["function"] and s["address"] > start})
    require(following, "no independently delimited next linked function")
    span = pe_bytes(pe, start, following[0] - start)
    raw = span.rstrip(b"\xcc")
    require(0 < len(span) - len(raw) < 16 and len(raw) == unit["size"], "whole linked owner extent differs")
    code = bytearray(raw)
    instructions = closed_body(raw, start)
    target_va = unit["target_address"]
    original = coff().target_bytes(target, target_va, unit["size"])
    closed_body(original, target_va)
    # Every authored literal defined by the linked CIL object is checked, even
    # if it happens not to be referenced by this particular root.
    authored = {n: s for n, s in symbols.items() if s["owner"] == owner["owner"] and
                n.startswith(("??_C@", "__real@", "__xmm@"))}
    require(set(authored) == set(unit.get("literals", {})), "undeclared/unused authored literal contract")
    literal_by_va = {}
    for name, entry in unit.get("literals", {}).items():
        source_va = authored[name]["address"]
        literal = pe_bytes(pe, source_va, entry["size"], readonly=True)
        require(name.startswith("??_C@_0") and literal.endswith(b"\0") and b"\0" not in literal[:-1],
                "unsupported/incomplete authored string literal")
        require(literal == coff().target_bytes(target, entry["address"], entry["size"]), "linked literal differs")
        literal_by_va[source_va] = entry
    highlow = []
    for block in getattr(pe, "DIRECTORY_ENTRY_BASERELOC", []):
        for entry in block.entries:
            address = pe.OPTIONAL_HEADER.ImageBase + entry.rva
            if start - 3 <= address < start + len(code) and entry.type:
                require(entry.type == 3 and start <= address and address + 4 <= start + len(code), "unsupported/partial PE relocation")
                highlow.append(address)
    require(len(highlow) == len(set(highlow)), "duplicate PE relocation")
    relocations = []
    seen_calls = set()
    seen_highlow = set()
    image_start = pe.OPTIONAL_HEADER.ImageBase
    image_end = image_start + pe.OPTIONAL_HEADER.SizeOfImage
    for instruction in instructions:
        offset = instruction.address - start
        if instruction.group(capstone.CS_GRP_CALL):
            require(instruction.bytes[0] == 0xe8 and instruction.size == 5 and
                    instruction.operands[0].type == capstone.x86.X86_OP_IMM, "unsupported linked call")
            dest = instruction.operands[0].imm
            names = [n for n in unit.get("symbols", {}) if n in symbols and symbols[n]["function"] and symbols[n]["address"] == dest]
            require(len(names) == 1, "unbound/ambiguous linked callee")
            native = unit["symbols"][names[0]]
            seen_calls.add(names[0])
            struct.pack_into("<I", code, offset + 1, (native - (target_va + offset + 5)) & 0xffffffff)
            relocations.append({"offset": offset + 1, "type": "REL32", "symbol": names[0], "target": native})
        elif instruction.group(capstone.CS_GRP_JUMP):
            continue
        for operand in instruction.operands:
            if operand.type == capstone.x86.X86_OP_MEM:
                require(operand.mem.base or operand.mem.index, "unqualified absolute memory operand")
            if operand.type == capstone.x86.X86_OP_IMM and image_start <= operand.imm < image_end:
                if instruction.group(capstone.CS_GRP_CALL):
                    continue
                require(instruction.bytes[0] == 0x68 and instruction.size == 5 and
                        instruction.address + 1 in highlow and operand.imm in literal_by_va,
                        "address operand lacks a complete literal/PE relocation proof")
                entry = literal_by_va[operand.imm]
                struct.pack_into("<I", code, offset + 1, entry["address"])
                seen_highlow.add(instruction.address + 1)
                relocations.append({"offset": offset + 1, "type": "DIR32", "target": entry["address"], "literal_size": entry["size"]})
    require(seen_highlow == set(highlow), "unaccounted PE relocation")
    require(seen_calls == set(unit.get("symbols", {})), "unused linked callee binding")
    differences = [{"offset": i, "compiled": a, "target": b} for i, (a, b) in enumerate(zip(code, original)) if a != b]
    return {"artifact_kind": "linked-pe", "result": "different" if differences else "exact", "size": len(code),
            "compared_size": len(code), "matched_compared_bytes": len(code) - len(differences),
            "relocation_count": len(relocations), "same_section_relocations": 0, "external_relocations": len(relocations),
            "first_differences": differences[:16], "linked_address": start, "relocations": relocations,
            "verified_literals": unit.get("literals", {}), "following_CC": len(span) - len(raw)}


def compare_unit(name):
    unit = units()[name]
    image = local(unit["object"])
    metadata = json.loads(image.with_suffix(".link.json").read_text())
    verify_receipt(name, unit, metadata)
    result = compare_artifact(unit, image.read_bytes(), image.with_suffix(".map").read_text(), coff().verified_target())
    result.update(unit=name, symbol=unit["symbol"], target_address=f"0x{unit['target_address']:08X}", object=unit["object"])
    return result
