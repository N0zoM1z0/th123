"""Exact CDesignBase list traversal and checked map lookup in a closed VC8 graph."""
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

SOURCE = "src/ui/DesignBaseRender.cpp"
PROVIDER = "src/library/UiDesignObjectTree.cpp"
INSERT_SOURCE = "src/library/UiDesignObjectInsertion.cpp"
IMAGE = "build/ui/DesignBaseRender.dll"
PROFILE = common.PROFILE
INVALID = "__invalid_parameter_noinfo"
LITERALS = {"??_C@_0P@GHFPNOJB@bad?5allocation?$AA@": (0x870F7C, b"bad allocation\0"),
            "??_C@_0BE@JONHPENG@map?1set?$DMT?$DO?5too?5long?$AA@": (0x871084, b"map/set<T> too long\0")}
FIND = "?find_object@CDesignBase@th123@@QAEXPAPAUUiDesignObject@2@H@Z"
TREE = ("?find@?$_Tree@V?$_Tmap_traits@IPAUUiDesignObject@th123@@U?$less@I@std@@"
        "V?$allocator@U?$pair@$$CBIPAUUiDesignObject@th123@@@std@@@4@$0A@@std@@@std@@QAE?AViterator@12@ABI@Z")
TRAITS = ("V?$_Tmap_traits@IPAUUiDesignObject@th123@@U?$less@I@std@@"
          "V?$allocator@U?$pair@$$CBIPAUUiDesignObject@th123@@@std@@@4@$0A@@std@@")
INSERT = ("?insert@?$_Tree@" + TRAITS + "@std@@QAE?AU?$pair@Viterator@?$_Tree@" + TRAITS
          + "@std@@_N@2@ABU?$pair@$$CBIPAUUiDesignObject@th123@@@2@@Z")
PLACE = ("?_Insert@?$_Tree@" + TRAITS + "@std@@IAE?AViterator@12@_NPAU_Node@?$_Tree_nod@"
         + TRAITS + "@2@ABU?$pair@$$CBIPAUUiDesignObject@th123@@@2@@Z")
DEC = "?_Dec@const_iterator@?$_Tree@" + TRAITS + "@std@@QAEXXZ"
BUY = ("?_Buynode@?$_Tree@" + TRAITS + "@std@@IAEPAU_Node@?$_Tree_nod@" + TRAITS
       + "@2@PAU342@00ABU?$pair@$$CBIPAUUiDesignObject@th123@@@2@D@Z")
NEW = "??2@YAPAXI@Z"
IR_SYMBOLS = {DEC, BUY}

# Address, complete callable extent, RET pop, direct relocations, virtual
# slot (None for nonvirtual owners). The seven slots are in one native vtable.
SPEC = {
    "design-base-set-color": ("?set_color@CDesignBase@th123@@UAEXI@Z", 0x40C2F0, 81, 4, 3, 1),
    "design-base-set-vertex-colors": ("?set_vertex_colors@CDesignBase@th123@@UAEXPBI@Z", 0x40C350, 81, 4, 3, 2),
    "design-base-multiply-color": ("?multiply_color@CDesignBase@th123@@UAEXI@Z", 0x40C3B0, 81, 4, 3, 3),
    "design-base-render": ("?render@CDesignBase@th123@@UAEXXZ", 0x40BF90, 135, 0, 5, 9),
    "design-base-render-offset": ("?render_offset@CDesignBase@th123@@UAEXMM@Z", 0x40C130, 153, 8, 5, 7),
    "design-base-render-through": ("?render_through@CDesignBase@th123@@UAEXI@Z", 0x40C020, 258, 4, 11, 8),
    "design-base-render-offset-through": ("?render_offset_through@CDesignBase@th123@@UAEXMMI@Z", 0x40C1D0, 274, 12, 11, 6),
    "design-base-find-object": (FIND, 0x40CEC0, 121, 8, 4, None),
    "design-base-object-tree-find": (TREE, 0x40D010, 105, 8, 0, None),
    "design-base-tree-allocate-value": (BUY, 0x40CA90, 56, 12, 1, None),
    "design-base-tree-iterator-decrement": (DEC, 0x40CDE0, 119, 0, 3, None),
}
EXPORTS = {s[0] for s in SPEC.values()} - {TREE, *IR_SYMBOLS} | {INSERT}


def source_inputs(source=SOURCE):
    pending = [common.local(p) for p in (SOURCE, PROVIDER, INSERT_SOURCE)]
    seen = set()
    while pending:
        path = pending.pop().resolve()
        if path in seen:
            continue
        require(path.is_relative_to(common.ROOT / "src"), "off-tree design include")
        seen.add(path)
        for name in re.findall(r'^\s*#\s*include\s+"([^"]+)"', path.read_text(), re.M):
            candidates = [path.parent / name, common.ROOT / "src" / name]
            chosen = next((p for p in candidates if p.is_file()), None)
            require(chosen is not None, "missing design source dependency: " + name)
            pending.append(chosen)
    return sorted(str(p.relative_to(common.ROOT)) for p in seen if p != common.local(source))


def unit_contract(name):
    symbol, address, size, _, _, _ = SPEC[name]
    source = INSERT_SOURCE if symbol in IR_SYMBOLS else SOURCE
    return {"artifact_kind": "linked-pe", "linked_contract": "design-render-v1",
            "source": source, "object": IMAGE, "profile": PROFILE, "symbol": symbol,
            "target_address": address, "size": size, "compare_size": size, "inputs": source_inputs(source)}


def verify_units():
    units = {n: u for n, u in common.units().items() if u["object"] == IMAGE}
    require(set(units) == set(SPEC) and all(u == unit_contract(n) for n, u in units.items()),
            "design owner or build recipe differs")


def artifacts():
    image = common.local(IMAGE)
    return (image, image.with_suffix(".map"), image.with_suffix(".ltcg.obj"),
            image.with_suffix(".tree.obj"), image.with_suffix(".insert.ltcg.obj"))


def receipt_paths():
    return set(artifacts()) | {common.local(p) for p in [SOURCE, *source_inputs(),
        "config/match-units.toml", "config/target.toml", "config/tools.lock.toml",
        "scripts/linked_pe.py", "scripts/design_render_pe.py", "scripts/compare-coff-function.py",
        "scripts/compile-unit.sh", "scripts/run-headless-wine.sh"]}


def build(name):
    require(name in SPEC, "unreviewed design owner")
    verify_units()
    tools = common.tool_inputs()
    image, map_path, obj, provider, insert_obj = artifacts()
    image.parent.mkdir(parents=True, exist_ok=True)
    receipt = image.with_suffix(".link.json")
    for p in (*artifacts(), receipt):
        p.unlink(missing_ok=True)
    vc = common.ROOT / ".tools/msvc80-sp1"
    win = lambda path: "Z:" + str(path.resolve()).replace("/", "\\")
    env = os.environ.copy()
    for key in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH", "TH123_EXTRA_INCLUDE_DIRS",
                "TH123_MSVC8_ROOT", "TH123_WINEPREFIX", "WINE"):
        env.pop(key, None)
    env["WINEPATH"] = win(vc / "bin")
    libs = [vc / p for p in ("lib/libcmt.lib", "lib/libcpmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib")]
    commands = [["scripts/compile-unit.sh", SOURCE, str(obj), *PROFILE],
                ["scripts/compile-unit.sh", PROVIDER, str(provider), *(v for v in PROFILE if v != "/GL")],
                ["scripts/compile-unit.sh", INSERT_SOURCE, str(insert_obj), *PROFILE],
                ["scripts/run-headless-wine.sh", "wine", str(vc / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
                 "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/BASE:0x10000000", "/FIXED:NO",
                 "/MAP:" + win(map_path), "/OUT:" + win(image),
                 *("/EXPORT:" + s for s in sorted(EXPORTS)), *map(win, [obj, provider, insert_obj, *libs])]]
    for cmd, suffix in zip(commands, (".compile.log", ".tree.compile.log", ".insert.compile.log", ".link.log"), strict=True):
        path = image.with_suffix(suffix)
        with path.open("w") as log:
            process = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=120)
        require(process.returncode == 0, "design build failed: " + str(path))
    metadata = {"schema": "th123-design-render-v2", "commands": commands, "tools": tools,
                "sha256": {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(receipt_paths())},
                "parsers": {"capstone": capstone.__version__, "pefile": pefile.__version__}}
    receipt.write_text(json.dumps(metadata, indent=2) + "\n")
    return metadata


class Graph:
    def __init__(self, image, map_text, target):
        self.pe = pefile.PE(data=image)
        require((self.pe.FILE_HEADER.Machine, self.pe.OPTIONAL_HEADER.Magic) == (0x14c, 0x10b), "non-i386 design image")
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.syms = common.map_symbols(map_text)
        self.exports = {e.name.decode("ascii"): self.base + e.address for e in self.pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
        require(set(self.exports) == EXPORTS, "unreviewed design exports")
        self.relocs = [self.base + r.rva for b in self.pe.DIRECTORY_ENTRY_BASERELOC for r in b.entries if r.type]
        self.target = target
        self.coff = common.coff()
        owner = artifacts()[2].name
        insert_owner = artifacts()[4].name
        generated = {n for n, v in self.syms.items() if n.startswith(("??_C@", "__real@", "__xmm@"))
                     and v["owner"] in {owner, insert_owner, artifacts()[3].name}}
        require(generated == set(LITERALS), "unreviewed design literals")
        for name, (address, literal) in LITERALS.items():
            require(common.pe_bytes(self.pe, self.syms[name]["address"], len(literal), readonly=True)
                    == literal == self.native(address, len(literal)), "design literal differs")
        require(self.syms[INVALID]["function"] and self.syms[INVALID]["owner"] == "libcmt:invarg.obj",
                "checked iterators do not bind the VC8 CRT invalid-parameter provider")
        require(_dwords(self.native(0x857A2C, 16)) == (0x871BF4, 0x422C60, 0x40C2F0, 0x40C350)
                and self.native(0x882490, 18) == b".?AVCDesignBase@@\0"
                and _dwords(self.native(0x871BF4, 20)) == (0, 0, 0, 0x882488, 0x871C08),
                "native CDesignBase primary vtable/RTTI differs")
        for symbol, address, _, _, _, slot in SPEC.values():
            item = self.syms[symbol]
            require(item["function"] and item["owner"] == (insert_owner if symbol in IR_SYMBOLS else owner),
                    "not a design CIL owner")
            if symbol in EXPORTS:
                require(self.exports[symbol] == item["address"], "design MAP/export disagreement")
            if slot is not None:
                require(_dwords(self.native(0x857A30 + 4 * slot, 4)) == (address,), "native design slot differs")
        for symbol in (INSERT, PLACE):
            require(self.syms[symbol]["function"] and self.syms[symbol]["owner"] == insert_owner,
                    "not the actual SDK tree insertion provider")
        require(self.exports[INSERT] == self.syms[INSERT]["address"], "design insertion MAP/export disagreement")
        require(self.syms[NEW]["function"] and self.syms[NEW]["owner"] == "libcmt:new.obj",
                "design allocation is not the real CRT provider")

    def native(self, va, size):
        return self.coff.target_bytes(self.target, va, size)

    def check_insertion_edge(self, caller, address, size, callee, native_callee):
        start = self.syms[caller]["address"]
        end = min(v["address"] for v in self.syms.values() if v["function"] and v["address"] > start)
        decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        decoder.detail = True
        for code, base, dest in ((common.pe_bytes(self.pe, start, end - start).rstrip(b"\xcc"), start,
                                  self.syms[callee]["address"]), (self.native(address, size), address, native_callee)):
            ins = list(decoder.disasm(code, base))
            edges = [i for i in range(len(ins)) if ins[i].bytes[0] == 0xE8 and ins[i].operands[0].imm == dest]
            require(sum(i.size for i in ins) == len(code) and len(edges) == 1, "wrong design insertion edge")
            if callee == DEC:
                require(edges[0] > 0 and ins[edges[0] - 1].mnemonic == "lea" and
                        ins[edges[0] - 1].op_str.startswith("esi, [esp"), "design iterator receiver is not ESI")

    def compare(self, name):
        symbol, target_va, size, pop, count, slot = SPEC[name]
        start = self.syms[symbol]["address"]
        end = min((s["address"] for s in self.syms.values() if s["function"] and s["address"] > start), default=start)
        gap = end - start - size
        require(0 <= gap < 16 and (gap > 0 or symbol == TREE), "complete design extent differs")
        span = common.pe_bytes(self.pe, start, end - start)
        require(span[size:] == b"\xcc" * gap and not any(start - 3 <= r < end for r in self.relocs),
                "design gap or unexpected PE relocation")
        require(not any(n.startswith(("__ehhandler$" + symbol, "__unwindfunclet$" + symbol)) for n in self.syms),
                "unexpected design EH")
        boundary = (-target_va - size) % 16
        require(self.native(target_va + size, boundary) == b"\xcc" * boundary, "native design end differs")
        original = self.native(target_va, size)
        body = bytearray(span[:size])
        if symbol == DEC:
            self.check_insertion_edge(INSERT, 0x40C470, 224, DEC, target_va)
            native_ins = decrement_body(original, target_va, 0x81FF70)
            ins = decrement_body(bytes(body), start, self.syms[INVALID]["address"])
        else:
            if symbol == BUY:
                self.check_insertion_edge(PLACE, 0x40C6E0, 562, BUY, target_va)
            native_ins = common.closed_body(original, target_va)
            ins = common.closed_body(bytes(body), start)
        ret = bytes([0xc2, pop, 0]) if pop else b"\xc3"
        require(all(i.bytes == ret for stream in (ins, native_ins) for i in stream if i.mnemonic == "ret"),
                "native design return ABI differs")
        names = {} if symbol == TREE else {INVALID: 0x81FF70}
        if symbol == BUY:
            names = {NEW: 0x81FBDC}
        if symbol == FIND:
            names[TREE] = 0x40D010
        if name.endswith("-through"):
            names[FIND] = 0x40CEC0
        indirect = 0
        relocs = []
        for i in ins:
            if i.group(capstone.CS_GRP_CALL) or symbol == DEC and i.bytes[0] == 0xE9:
                if i.bytes in (b"\xff\xd0", b"\xff\xd2"):
                    indirect += 1
                    continue
                require(i.size == 5 and i.bytes[0] in (0xE8, 0xE9), "unreviewed design call or checked tail")
                targets = [n for n in names if self.syms[n]["address"] == i.operands[0].imm]
                require(len(targets) == 1, "unqualified design callee")
                binding = targets[0]
                offset = i.address - start + 1
                native = names[binding]
                struct.pack_into("<i", body, offset, native - (target_va + offset + 4))
                relocs.append({"offset": offset, "type": "REL32", "symbol": binding, "target": native})
            elif not i.group(capstone.CS_GRP_JUMP):
                for op in i.operands:
                    if op.type == capstone.x86.X86_OP_MEM:
                        require(op.mem.base or op.mem.index, "unexpected absolute design operand")
                    elif op.type == capstone.x86.X86_OP_IMM:
                        require(not self.base <= op.imm < self.base + self.pe.OPTIONAL_HEADER.SizeOfImage,
                                "unqualified design pointer")
        require(indirect == int(slot is not None) and len(relocs) == count and set(names) == {r["symbol"] for r in relocs},
                "incomplete design call coverage")
        diff = [{"offset": i, "compiled": a, "target": b} for i, (a, b) in enumerate(zip(body, original)) if a != b]
        return {"artifact_kind": "linked-pe", "unit": name, "symbol": symbol, "object": IMAGE,
                "size": size, "compared_size": size, "matched_compared_bytes": size - len(diff),
                "result": "different" if diff else "exact", "target_address": f"0x{target_va:08X}",
                "linked_address": start, "following_CC": gap, "relocations": relocs, "relocation_count": count,
                "same_section_relocations": 0, "external_relocations": count, "first_differences": diff[:16]}


def decrement_body(raw, start, invalid):
    """The two terminal checked-iterator tail jumps are part of this owner."""
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    ins = list(decoder.disasm(raw, start))
    require(len(raw) == 119 and sum(i.size for i in ins) == 119 and ins[-1].bytes == b"\xc3",
            "incomplete design iterator decrement extent")
    tails = {i.address for i in ins if i.bytes[0] == 0xE9 and i.operands[0].imm == invalid}
    require(tails == {start + 0x1F, start + 0x6E}, "wrong checked-iterator invalid tail target")
    indexed = {i.address: i for i in ins}
    pending, seen = [start], set()
    while pending:
        va = pending.pop()
        if va in seen:
            continue
        require(va in indexed, "design iterator CFG escapes its owner")
        seen.add(va)
        i = indexed[va]
        if va in tails or i.mnemonic == "ret":
            continue
        require(not i.group(capstone.CS_GRP_INT) and i.mnemonic not in {"hlt", "ud2"}, "trap in design iterator")
        if i.group(capstone.CS_GRP_JUMP):
            require(i.operands[0].type == capstone.x86.X86_OP_IMM, "unqualified design iterator jump")
            pending.append(i.operands[0].imm)
            if i.mnemonic == "jmp":
                continue
        pending.append(va + i.size)
    require(seen == set(indexed), "unaccounted bytes in design iterator")
    return ins


def _dwords(buf):
    return struct.unpack("<" + "I" * (len(buf) // 4), buf)


def compare_artifact(name, image, map_text, target):
    graph = Graph(image, map_text, target)
    for provider in ("design-base-object-tree-find", "design-base-find-object"):
        if name != provider:
            require(graph.compare(provider)["result"] == "exact", "design lookup provider differs")
    return graph.compare(name)


def compare_unit(name):
    verify_units()
    image, map_path, *_ = artifacts()
    receipt = json.loads(image.with_suffix(".link.json").read_text())
    require(receipt["schema"] == "th123-design-render-v2"
            and receipt["parsers"] == {"capstone": capstone.__version__, "pefile": pefile.__version__}
            and receipt["tools"] == common.tool_inputs(), "design build provenance differs")
    expected = {str(p.relative_to(common.ROOT)): common.sha(p) for p in receipt_paths()}
    require(receipt["sha256"] == expected, "stale or incomplete design build receipt")
    return compare_artifact(name, image.read_bytes(), map_path.read_text(), common.coff().verified_target())
