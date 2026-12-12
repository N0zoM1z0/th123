"""Bounded real-source VC8 file-loading CIL graph; no stubs or code synthesis."""
from pathlib import Path
import hashlib
import importlib.util
import json
import os
import struct
import subprocess
import capstone
import pefile
import linked_pe as common

ROOT = common.ROOT
require = common.require
BUILD_ONCE_PER_IMAGE = True
PROFILE = ["/O2", "/GL", "/GS", "/GR", "/EHsc", "/MT"]
SOURCE = "src/assets/FileLoadingContext.cpp"
LIST_GROWTH_SOURCE = "src/library/ResourceHandleListGrowth.cpp"
SCRIPT_SOURCE = "src/battle/ScriptFileLoading.cpp"
SCRIPT_LIFE_SOURCE = "src/battle/ScriptLifecycle.cpp"
SCRIPT_COMPARE_SOURCE = "src/library/ScriptStringCompare.cpp"
SCRIPT_TREE_SOURCE = "src/library/ScriptCommandTree.cpp"
SCRIPT_LOAD = "?load@CScript@@QAE_NPBDH@Z"
SCRIPT_CLEAR = "?clear_pending_commands@CScript@@QAEXXZ"
SCRIPT_TEXT = "?load_text@th123@@YA_NAAVFileBuffer@1@PBD@Z"
SCRIPT_PARSE = "?parse_script_line@th123@@YGXPAVCScript@@PAD@Z"
STRING = "V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@"
FACTORY = "PAVCCommandFactoryBase@CScript@@"
SCRIPT_TRAITS = ("V?$_Tmap_traits@" + STRING + FACTORY + "U?$less@" + STRING + "@2@V?$allocator@U?$pair@$$CB"
                 + STRING + FACTORY + "@std@@@2@$0A@@std@@")
SCRIPT_TREE = "?$_Tree@" + SCRIPT_TRAITS + "@std@@"
SCRIPT_KEY_PARAM = "AB" + STRING.removesuffix("std@@") + "2@@Z"
SCRIPT_FIND = "?find@" + SCRIPT_TREE + "QAE?AViterator@12@" + SCRIPT_KEY_PARAM
SCRIPT_BOUND = ("?_Lbound@" + SCRIPT_TREE + "IBEPAU_Node@?$_Tree_nod@" + SCRIPT_TRAITS
                + "@2@" + SCRIPT_KEY_PARAM)
SCRIPT_DTOR = "??1CScript@@QAE@XZ"
SCRIPT_CLEAR_ALL = "?clear_commands@CScript@@QAEXXZ"
SCRIPT_TREE_INC = "?_Inc@const_iterator@" + SCRIPT_TREE + "QAEXXZ"
SCRIPT_TREE_TIDY = "?_Tidy@" + SCRIPT_TREE + "IAEXXZ"
SCRIPT_TREE_ERASE = "?_Erase@" + SCRIPT_TREE + "IAEXPAU_Node@?$_Tree_nod@" + SCRIPT_TRAITS + "@2@@Z"
SCRIPT_RANGE_ERASE = "?erase@" + SCRIPT_TREE + "QAE?AViterator@12@V312@0@Z"
SCRIPT_ERASE_ONE = "?erase@" + SCRIPT_TREE + "QAE?AViterator@12@V312@@Z"
SCRIPT_MAP_DTOR = "??1?$map@" + SCRIPT_TRAITS.removeprefix("V?$_Tmap_traits@").removesuffix("@$0A@@std@@") + "@@std@@QAE@XZ"
SCRIPT_DEQUE = "?$deque@PAVCCommandBase@@V?$allocator@PAVCCommandBase@@@std@@@std@@"
SCRIPT_DEQUE_DTOR = "??1" + SCRIPT_DEQUE + "QAE@XZ"
SCRIPT_DEQUE_TIDY = "?_Tidy@" + SCRIPT_DEQUE + "IAEXXZ"
CHAR_COMPARE = "?compare@?$char_traits@D@std@@SAHPBD0I@Z"
SCRIPT_DELIMITER = "??_C@_02PCIJFNDE@?$AN?6?$AA@"
SCRIPT_LITERALS = {SCRIPT_DELIMITER: {"address": 0x871010, "size": 3}}
IMAGE = "build/assets/FileLoadingContext.dll"
LOCK = "config/file-loading-inputs.json"
PLAIN = "?load_plain@FileBuffer@th123@@QAE_NPBD@Z"
ENCODED = "?load_encoded@FileBuffer@th123@@QAE_NPBD@Z"
CSV = "?load_csv@FileBuffer@th123@@QAE_NPBD@Z"
OPEN = "?open@FileReaderOwner@th123@@QAE_NPBD@Z"
RESET = "?reset@CsvReader@th123@@QAEXXZ"
LOAD = "?load@CsvReader@th123@@QAE_NPBD@Z"
OWNER_DTOR = "??1FileReaderOwner@th123@@QAE@XZ"
BUFFER_DTOR = "??1FileBuffer@th123@@QAE@XZ"
PACKAGE = "?open_package_file_entry@th123@@YGPAXPBDPAK1@Z"
PALETTE_MODE = "?g_bootstrap_mode@th123@@3UPaletteDecodeMode@1@A"
PALETTE_DISPATCH = "?load_palette@PaletteDecodeMode@th123@@QAE_NPBDPAVPaletteDataView@2@E@Z"
PALETTE_RAW = "?load_raw_palette@PaletteDataView@th123@@QAE_NPBD@Z"
PALETTE_BMP = "?load_bmp_palette@PaletteDataView@th123@@QAE_NPBDE@Z"
PALETTE_UNITS = {
    "palette-load-dispatch": (PALETTE_DISPATCH, 0x408BE0, 163, True),
    "palette-load-raw": (PALETTE_RAW, 0x419F90, 243, False),
}
LOGIC_STRING = "??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z"
LOGIC_COPY = "??0logic_error@std@@QAE@ABV01@@Z"
LENGTH_COPY = "??0length_error@std@@QAE@ABV01@@Z"
STRING_DTOR = "??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ"
THROW = "__CxxThrowException@8"
ROW_XLEN = ("?_Xlen@?$deque@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@"
            "V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@KAXXZ")
LIST_GROWTH = "?_Incsize@?$list@IV?$allocator@I@std@@@std@@IAEXI@Z"
EXCEPTION_UNITS = {
    "resource-handle-list-incsize": (LIST_GROWTH, 0x4029D0, 165, True),
    "logic-error-string-ctor": (LOGIC_STRING, 0x401670, 107, False),
    "logic-error-copy-ctor": (LOGIC_COPY, 0x4017A0, 113, False),
    "string-row-length-error": (ROW_XLEN, 0x410430, 124, False),
}
SCRIPT_UNITS = {
    "script-load-file": (SCRIPT_LOAD, 0x405810, 282, True),
    "script-clear-pending-commands": (SCRIPT_CLEAR, 0x405770, 147, False),
    "filebuffer-load-script-text": (SCRIPT_TEXT, 0x408A20, 140, False),
    "script-factory-map-lower-bound": (SCRIPT_BOUND, 0x405FF0, 138, False),
}
SCRIPT_LIFE_UNITS = {
    "script-destructor": (SCRIPT_DTOR, 0x405660, 95, True),
    "script-factory-map-destructor": (SCRIPT_MAP_DTOR, 0x405650, 5, False),
    "script-factory-tree-tidy": (SCRIPT_TREE_TIDY, 0x405D40, 56, False),
    "script-factory-tree-erase-subtree": (SCRIPT_TREE_ERASE, 0x405CE0, 86, False),
    "script-factory-tree-erase-range": (SCRIPT_RANGE_ERASE, 0x405F20, 199, False),
    "script-factory-tree-increment": (SCRIPT_TREE_INC, 0x406420, 97, False),
}
SPEC = {
    "filebuffer-load-plain": (PLAIN, 0x419970, 234, True),
    "filebuffer-load-encoded": (ENCODED, 0x419A60, 267, False),
    "filebuffer-load-csv": (CSV, 0x408AB0, 140, False),
    "filereader-owner-open": (OPEN, 0x40D1E0, 213, True),
    "csvreader-reset": (RESET, 0x40F950, 151, False),
    "filebuffer-destructor": (BUFFER_DTOR, 0x4055F0, 14, False),
    "csvreader-load": (LOAD, 0x40F370, 170, True),
    **EXCEPTION_UNITS,
    **PALETTE_UNITS,
    **SCRIPT_UNITS,
    **SCRIPT_LIFE_UNITS,
}
# Export the independently callable BMP path to retain its normal ECX/stack
# ABI. The raw reader must stay private so LTCG places its receiver in EDI.
EXPORTS = [LOAD, PLAIN, OPEN, OWNER_DTOR, PACKAGE, LIST_GROWTH, PALETTE_DISPATCH, PALETTE_BMP, SCRIPT_LOAD,
           SCRIPT_DTOR, SCRIPT_CLEAR_ALL]
CODE = {
    PLAIN: 0x419970, ENCODED: 0x419A60, CSV: 0x408AB0, OPEN: 0x40D1E0,
    RESET: 0x40F950, LOAD: 0x40F370, BUFFER_DTOR: 0x4055F0,
    OWNER_DTOR: 0x40D1C0, PACKAGE: 0x41C080,
    PALETTE_DISPATCH: 0x408BE0, PALETTE_RAW: 0x419F90, PALETTE_BMP: 0x419B70,
    "?parse@CsvReader@th123@@QAEXPBD@Z": 0x40F420,
    "??_U@YAPAXI@Z": 0x7FB991, "??_V@YAXPAX@Z": 0x820846,
    "??2@YAPAXI@Z": 0x81FBDC, "??3@YAXPAX@Z": 0x81F6FA,
    "_strcpy_s": 0x820C26, "@__security_check_cookie@4": 0x81FB35,
    "___CxxFrameHandler3": 0x81F7F7, "__invalid_parameter_noinfo": 0x81FF70,
    **{s: va for s, va, _, _ in SCRIPT_UNITS.values()}, SCRIPT_PARSE: 0x405930, "_strtok_s": 0x82107F,
    CHAR_COMPARE: 0x405560,
    **{s: va for s, va, _, _ in SCRIPT_LIFE_UNITS.values()},
    SCRIPT_CLEAR_ALL: 0x4056C0, SCRIPT_ERASE_ONE: 0x4060E0,
    SCRIPT_DEQUE_DTOR: 0x4021C0, SCRIPT_DEQUE_TIDY: 0x402470,
}
DATA = {
    "___security_cookie": (0x8943B8, 4), SCRIPT_DELIMITER: (0x871010, 3),
    PALETTE_MODE: (0x8A0048, 1),
    "?g_package_archive_store@th123@@3UPackageArchiveStore@1@A": (0x8A004C, 60),
    "??_7CFileReader@@6B@": (0x85823C, 20),
    "??_7CPackageFileReader@@6B@": (0x87148C, 20),
}
SOURCES = [
    "src/assets/CaseInsensitivePathHash.cpp", "src/assets/PackageFileEntry.cpp",
    "src/assets/FileReader.cpp", "src/assets/FileBufferLoading.cpp", "src/assets/CsvFileLoading.cpp",
    "src/assets/PackageArchiveStore.cpp", "src/platform/BootstrapMode.cpp",
    "src/assets/PackageFileIndexNode.cpp", "src/engine/CriticalSectionWrapper.cpp",
    "src/assets/CsvStringOperations.cpp", LIST_GROWTH_SOURCE, "src/assets/PaletteDataRuntime.cpp",
]
HEADERS = [
    "src/assets/FileBuffer.hpp", "src/assets/CsvReader.hpp", "src/assets/String28.hpp",
    "src/assets/FileReader.hpp", "src/assets/FileReaderInline.hpp",
    "src/assets/PackageArchiveStore.hpp", "src/assets/PackageFileIndexNode.hpp",
    "src/engine/CriticalSectionWrapper.hpp", "src/assets/CsvStringOperations.hpp",
    "src/assets/PaletteDataRuntime.hpp", "src/platform/BootstrapMode.hpp",
]


def lock():
    data = json.loads(common.local(LOCK).read_text())
    require(data["schema"] == "th123-file-loading-inputs-v1", "file input lock schema")
    require(data["cpp_runtime"]["path"] == "lib/libcpmt.lib", "unreviewed C++ runtime")
    path = ROOT / ".tools/msvc80-sp1" / data["cpp_runtime"]["path"]
    require(path.stat().st_size == data["cpp_runtime"]["size"] and
            common.sha(path) == data["cpp_runtime"]["sha256"], "C++ runtime hash differs")
    upstream = json.loads(common.local("config/zlib-source-lock.json").read_text())
    require(upstream["commit"] == "abf180a067223611620dd97dd5681df7c7fa7c9b", "CRC provider identity")
    records = {r["path"]: r for r in upstream["files"]}
    for name in ("crc32.c", "crc32.h", "zconf.h", "zlib.h"):
        r = records[name]
        path = common.local("third_party/zlib-1.2.3/" + name)
        require(path.stat().st_size == r["size"] and common.sha(path) == r["sha256"], "CRC provider differs")
    return data


def inputs():
    return sorted([*SOURCES, *HEADERS, LOCK, "config/zlib-source-lock.json",
                   *["third_party/zlib-1.2.3/" + n for n in ("crc32.c", "crc32.h", "zconf.h", "zlib.h")]])


def graph_inputs():
    # The standalone bitmap graph shares the base files, not the script owners.
    return sorted([*inputs(), SCRIPT_SOURCE, SCRIPT_LIFE_SOURCE, SCRIPT_COMPARE_SOURCE, SCRIPT_TREE_SOURCE,
                   "src/battle/ScriptCommandRegistry.hpp", "src/battle/ScriptCommandRuntime.hpp"])


def unit_source(symbol):
    if symbol == SCRIPT_TREE_INC:
        return SCRIPT_TREE_SOURCE
    if any(symbol == s for s, _, _, _ in SCRIPT_LIFE_UNITS.values()) or symbol == SCRIPT_CLEAR:
        return SCRIPT_LIFE_SOURCE
    return {LIST_GROWTH: LIST_GROWTH_SOURCE, SCRIPT_LOAD: SCRIPT_SOURCE, SCRIPT_TEXT: SCRIPT_SOURCE,
            SCRIPT_BOUND: SCRIPT_SOURCE}.get(symbol, SOURCE)


def owner_suffix(symbol):
    if symbol in (SCRIPT_PARSE, SCRIPT_FIND, CHAR_COMPARE) or unit_source(symbol) == SCRIPT_SOURCE:
        return ".script.ltcg.obj"
    if symbol in (SCRIPT_CLEAR_ALL, SCRIPT_DEQUE_DTOR, SCRIPT_DEQUE_TIDY) or unit_source(symbol) == SCRIPT_LIFE_SOURCE:
        return ".script-life.ltcg.obj"
    if unit_source(symbol) == SCRIPT_TREE_SOURCE:
        return ".script-tree.ltcg.obj"
    return ".list-growth.ltcg.obj" if symbol == LIST_GROWTH else ".ltcg.obj"


def validate(unit, name=None):
    matches = [n for n, (s, va, size, _) in SPEC.items()
               if (unit["symbol"], unit["target_address"], unit["size"]) == (s, va, size)]
    require(len(matches) == 1 and (name is None or name == matches[0]), "unreviewed file owner/extent")
    require(unit.get("artifact_kind") == "linked-pe" and unit.get("linked_contract") == "file-loading-v1",
            "unreviewed linked contract")
    require(unit["source"] == unit_source(unit["symbol"]) and unit["object"] == IMAGE and unit["profile"] == PROFILE,
            "file graph recipe differs")
    require(unit.get("compare_size", unit["size"]) == unit["size"], "file owner cannot be shortened")
    require(not any(unit.get(k) for k in ("symbols", "relocations", "literals")),
            "file bindings are fixed by the reviewed contract")
    require(unit.get("provider_source_lock") == LOCK and unit["inputs"] == graph_inputs(), "incomplete file graph inputs")
    lock()
    return matches[0]


def artifact_paths():
    image = common.local(IMAGE)
    folder = image.with_suffix(".sdk")
    return {common.local(SOURCE), *map(common.local, graph_inputs()), image, image.with_suffix(".map"),
            *(image.with_suffix(prefix + suffix) for prefix in ("", ".list-growth", ".script", ".script-life", ".script-tree")
              for suffix in (".ltcg.obj", ".literals.obj")),
            *[folder / n for n in ("store.obj", "mode.obj", "node.obj", "critical.obj", "crc32.obj", "csv-operations.obj", "script-compare.obj")],
            *[ROOT / p for p in ("config/match-units.toml", "config/target.toml", "config/tools.lock.toml",
                                 "scripts/file_loading_pe.py", "scripts/linked_pe.py", "scripts/compile-unit.sh",
                                 "scripts/run-headless-wine.sh", "scripts/build-linked-unit.py",
                                 "scripts/compare-linked-function.py", "scripts/compare-coff-function.py",
                                 "scripts/replay-exact-units.py")]}


def pinned_tools():
    values = common.tool_inputs()
    path = ROOT / ".tools/msvc80-sp1/lib/libcpmt.lib"
    values[str(path.relative_to(ROOT))] = common.sha(path)
    return values


def build(name):
    units = common.units()
    validate(units[name], name)
    peers = {n: u for n, u in units.items() if u["object"] == IMAGE}
    require(set(peers) == set(SPEC), "file graph roots differ")
    for n, u in peers.items():
        validate(u, n)
    image = common.local(IMAGE)
    image.parent.mkdir(parents=True, exist_ok=True)
    folder = image.with_suffix(".sdk")
    folder.mkdir(exist_ok=True)
    vc = ROOT / ".tools/msvc80-sp1"
    win = lambda p: "Z:" + str(p.resolve()).replace("/", "\\")
    env = os.environ.copy()
    for key in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH", "TH123_EXTRA_INCLUDE_DIRS",
                "TH123_MSVC8_ROOT", "TH123_WINEPREFIX", "WINE"):
        env.pop(key, None)
    env["WINEPATH"] = win(vc / "bin")
    commands = []
    objects = []
    ordinary = [p for p in PROFILE if p != "/GL"]
    recipes = [(SOURCE, image.with_suffix(".ltcg.obj"), PROFILE),
               (SOURCE, image.with_suffix(".literals.obj"), ordinary),
               (SOURCES[5], folder / "store.obj", ordinary),
               (SOURCES[6], folder / "mode.obj", ["/O2", "/GS", "/GR", "/EHsc", "/MT"]),
               (SOURCES[7], folder / "node.obj", ["/O2", "/GS", "/GR", "/EHsc", "/MT"]),
               (SOURCES[8], folder / "critical.obj", ["/O2", "/GS-", "/GR", "/EHsc", "/MT"]),
               ("third_party/zlib-1.2.3/crc32.c", folder / "crc32.obj", ["/TC", "/O2", "/MT", "/GS-"]),
               (SOURCES[9], folder / "csv-operations.obj", ["/O2", "/GS", "/GR", "/EHsc", "/MT"]),
               (LIST_GROWTH_SOURCE, image.with_suffix(".list-growth.ltcg.obj"), PROFILE),
               (LIST_GROWTH_SOURCE, image.with_suffix(".list-growth.literals.obj"), ordinary),
               (SCRIPT_SOURCE, image.with_suffix(".script.ltcg.obj"), PROFILE),
               (SCRIPT_SOURCE, image.with_suffix(".script.literals.obj"), ordinary),
               (SCRIPT_LIFE_SOURCE, image.with_suffix(".script-life.ltcg.obj"), PROFILE),
               (SCRIPT_LIFE_SOURCE, image.with_suffix(".script-life.literals.obj"), ordinary),
               (SCRIPT_COMPARE_SOURCE, folder / "script-compare.obj", ordinary),
               (SCRIPT_TREE_SOURCE, image.with_suffix(".script-tree.ltcg.obj"), [*PROFILE, "/Ob0"]),
               (SCRIPT_TREE_SOURCE, image.with_suffix(".script-tree.literals.obj"), ordinary)]
    for source, output, profile in recipes:
        output.unlink(missing_ok=True)
        cmd = ["scripts/compile-unit.sh", source, str(output), *profile]
        commands.append(cmd)
        with output.with_suffix(".compile.log").open("w") as stream:
            done = subprocess.run(cmd, cwd=ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=180)
        require(done.returncode == 0, "file graph compile failed: " + source)
        if not output.name.endswith(".literals.obj"):
            objects.append(output)
    for path in (image, image.with_suffix(".map"), image.with_suffix(".link.json")):
        path.unlink(missing_ok=True)
    libraries = [vc / n for n in ("lib/libcmt.lib", "lib/libcpmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib")]
    cmd = ["scripts/run-headless-wine.sh", "wine", str(vc / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
           "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/BASE:0x10000000", "/FIXED:NO",
           "/MAP:" + win(image.with_suffix(".map")), "/OUT:" + win(image)]
    cmd += ["/EXPORT:" + n for n in EXPORTS] + [win(p) for p in [*objects, *libraries]]
    commands.append(cmd)
    with image.with_suffix(".link.log").open("w") as stream:
        done = subprocess.run(cmd, cwd=ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=180)
    require(done.returncode == 0, "file graph link failed")
    receipt = {"schema": "th123-file-loading-pe-v1", "units": sorted(peers), "commands": commands,
               "sha256": {str(p.relative_to(ROOT)): common.sha(p) for p in sorted(artifact_paths())},
               "tools": pinned_tools(), "parsers": {"capstone": capstone.__version__, "pefile": pefile.__version__}}
    image.with_suffix(".link.json").write_text(json.dumps(receipt, indent=2) + "\n")
    return receipt


class Graph:
    def __init__(self, image, map_text, target):
        self.image = image
        self.pe = pefile.PE(data=image)
        require(self.pe.FILE_HEADER.Machine == 0x14C and self.pe.OPTIONAL_HEADER.Magic == 0x10B, "not i386")
        self.syms = common.map_symbols(map_text)
        self.target = target
        self.decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.decoder.detail = True
        self.highlow = set()
        for block in self.pe.DIRECTORY_ENTRY_BASERELOC:
            for r in block.entries:
                if r.type:
                    require(r.type == 3 and self.pe.OPTIONAL_HEADER.ImageBase + r.rva not in self.highlow,
                            "unsupported/duplicate PE relocation")
                    self.highlow.add(self.pe.OPTIONAL_HEADER.ImageBase + r.rva)
        self.code = dict(CODE)
        self.roles = []
        for n, (native, size) in DATA.items():
            entry = self.syms[n]
            require(not entry["function"], "data symbol is code")
            self.roles.append((n, entry["address"], native, size))
        for n, native in (("__ehhandler$" + PLAIN, 0x8546F8), ("__ehhandler$" + ENCODED, 0x8546F8),
                          ("__ehhandler$" + LOAD, 0x854E18),
                          ("__ehhandler$" + PALETTE_RAW, 0x854698),
                          ("__ehhandler$" + SCRIPT_LOAD, 0x854978),
                          ("__ehhandler$" + SCRIPT_DTOR, 0x854EB3)):
            require(self.syms[n]["function"], "handler is not code")
            self.roles.append((n, self.syms[n]["address"], native, 1))
        self.exports = {e.name.decode(): self.pe.OPTIONAL_HEADER.ImageBase + e.address
                        for e in self.pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
        require(set(self.exports) == set(EXPORTS), "unreviewed file exports")
        native_imports = {}
        native_pe = pefile.PE(data=target)
        for imp in native_pe.DIRECTORY_ENTRY_IMPORT:
            for item in imp.imports:
                if item.name:
                    native_imports[(imp.dll.lower(), item.name)] = item.address
        self.iats = {}
        for imp in self.pe.DIRECTORY_ENTRY_IMPORT:
            for item in imp.imports:
                require(item.name and (imp.dll.lower(), item.name) in native_imports, "unqualified imported API")
                self.iats[item.address] = native_imports[(imp.dll.lower(), item.name)]
        self.eh = {}

    def read(self, va, size, readonly=False):
        return common.pe_bytes(self.pe, va, size, readonly)

    def native(self, va, size):
        return common.coff().target_bytes(self.target, va, size)

    def body(self, name, size, exported=False, cil=True, closed=True, terminal_trap=False):
        entry = self.syms[name]
        suffix = owner_suffix(name)
        require(entry["function"] and (not cil or entry["owner"] == Path(IMAGE).with_suffix(suffix).name),
                "owner is not actual authored CIL")
        start = entry["address"]
        if exported:
            require(self.exports.get(name) == start, "export/entry disagreement")
        following = sorted({s["address"] for s in self.syms.values() if s["function"] and s["address"] > start})
        require(following, "missing next MAP function")
        span = self.read(start, following[0] - start)
        raw = span.rstrip(b"\xcc")
        if terminal_trap:
            require(name == ROW_XLEN and not closed and span[len(raw):len(raw) + 1] == b"\xcc",
                    "missing reviewed terminal throw trap")
            raw = span[:len(raw) + 1]  # First CC terminates the owner; the rest is alignment.
        require(0 <= len(span) - len(raw) < 16 and len(raw) == size, "complete file function extent differs")
        return start, raw, common.closed_body(raw, start) if closed else [], len(span) - len(raw)

    def code_name(self, va):
        names = [n for n, s in self.syms.items() if s["function"] and s["address"] == va and n in self.code]
        require(names and len({self.code[n] for n in names}) == 1, "unqualified/ambiguous named code provider")
        return names[0]

    def normalize(self, raw, start, native_start):
        return self.normalize_instructions(raw, start, native_start, common.closed_body(raw, start))

    def normalize_instructions(self, raw, start, native_start, ins):
        code = bytearray(raw)
        relocations = []
        used = set()
        for i in ins:
            off = i.address - start
            if i.group(capstone.CS_GRP_CALL) or i.mnemonic == "jmp":
                if i.operands[0].type == capstone.x86.X86_OP_IMM:
                    dest = i.operands[0].imm
                    if not start <= dest < start + len(raw):
                        require(i.bytes[0] in (0xE8, 0xE9) and i.size == 5, "unsupported direct edge")
                        name = self.code_name(dest)
                        native = self.code[name]
                        struct.pack_into("<I", code, off + 1, (native - (native_start + off + 5)) & 0xFFFFFFFF)
                        relocations.append({"offset": off + 1, "type": "REL32", "symbol": name, "target": native})
                else:
                    require(i.group(capstone.CS_GRP_CALL) and i.bytes[0] == 0xFF, "indirect branch unsupported")
            for op in i.operands:
                if op.type == capstone.x86.X86_OP_MEM and not op.mem.base and not op.mem.index:
                    if op.mem.segment == capstone.x86.X86_REG_FS:
                        require(op.mem.disp == 0 and op.size == 4, "unreviewed FS operand")
                    else:
                        require(i.disp_size == 4 and i.address + i.disp_offset in self.highlow,
                                "absolute memory operand lacks PE relocation")
                if op.type == capstone.x86.X86_OP_IMM and self.pe.OPTIONAL_HEADER.ImageBase <= op.imm < self.pe.OPTIONAL_HEADER.ImageBase + self.pe.OPTIONAL_HEADER.SizeOfImage:
                    if not i.group(capstone.CS_GRP_CALL) and not i.group(capstone.CS_GRP_JUMP):
                        require(i.imm_size == 4 and i.address + i.imm_offset in self.highlow, "unqualified image pointer")
            for addr in self.highlow:
                if not i.address <= addr < i.address + i.size:
                    continue
                require(addr + 4 <= i.address + i.size, "partial instruction PE relocation")
                field = addr - start
                value = struct.unpack_from("<I", raw, field)[0]
                candidates = [(n, target + value - base) for n, base, target, size in self.roles if base <= value < base + size]
                if value in self.iats:
                    candidates.append(("PE-import", self.iats[value]))
                require(candidates and len({v for _, v in candidates}) == 1, "unqualified PE pointer")
                native = candidates[0][1]
                struct.pack_into("<I", code, field, native)
                relocations.append({"offset": field, "type": "DIR32", "symbol": candidates[0][0], "target": native})
                used.add(addr)
        relevant = {a for a in self.highlow if start - 3 <= a < start + len(raw)}
        require(used == relevant, "extra/missing/partial PE relocation")
        return bytes(code), relocations

    def compare(self, name, va, size, exported=False):
        if name == ROW_XLEN:
            require((va, size, exported) == (0x410430, 124, False), "unreviewed throw owner")
            start, raw, _, gap = self.body(name, size, closed=False, terminal_trap=True)
            native = self.native(va, size)
            ins = self.throw_body(raw, start, self.syms[THROW]["address"])
            self.throw_body(native, va, self.code[THROW])
            normalized, relocs = self.normalize_instructions(raw, start, va, ins)
        elif name in (SCRIPT_MAP_DTOR, SCRIPT_DEQUE_DTOR, SCRIPT_RANGE_ERASE, SCRIPT_TREE_INC):
            require(size == {SCRIPT_MAP_DTOR: 5, SCRIPT_DEQUE_DTOR: 5,
                             SCRIPT_RANGE_ERASE: 199, SCRIPT_TREE_INC: 97}[name], "wrong script SDK extent")
            start, raw, _, gap = self.body(name, size, exported, closed=False)
            native = self.native(va, size)
            ins = self.script_sdk_body(name, raw, start, linked=True)
            self.script_sdk_body(name, native, va, linked=False)
            normalized, relocs = self.normalize_instructions(raw, start, va, ins)
        else:
            start, raw, _, gap = self.body(name, size, exported)
            normalized, relocs = self.normalize(raw, start, va)
            native = self.native(va, size)
            common.closed_body(native, va)
        differences = [{"offset": i, "compiled": a, "target": b} for i, (a, b) in enumerate(zip(normalized, native)) if a != b]
        return {"result": "different" if differences else "exact", "size": size, "compared_size": size,
                "matched_compared_bytes": size - len(differences), "relocation_count": len(relocs),
                "same_section_relocations": 0, "external_relocations": len(relocs),
                "first_differences": differences[:16], "relocations": relocs, "linked_address": start,
                "following_CC": gap}

    def script_sdk_body(self, name, raw, start, *, linked):
        # These exact owners have a known tail edge or VC8's skipped loop alignment.
        tails = {SCRIPT_MAP_DTOR: {0: SCRIPT_TREE_TIDY}, SCRIPT_DEQUE_DTOR: {0: SCRIPT_DEQUE_TIDY},
                 SCRIPT_TREE_INC: {0x13: "__invalid_parameter_noinfo"}, SCRIPT_RANGE_ERASE: {}}[name]
        padding = {0x7B: b"\xeb\x03", 0x7D: b"\x8d\x49\x00"} if name == SCRIPT_RANGE_ERASE else {}
        instructions = list(self.decoder.disasm(raw, start))
        require(sum(i.size for i in instructions) == len(raw), "incomplete script SDK owner")
        by_va = {i.address: i for i in instructions}
        pending, visited, seen_tails = [start], set(), set()
        while pending:
            va = pending.pop()
            if va in visited:
                continue
            require(va in by_va, "script SDK CFG leaves owner")
            i = by_va[va]
            visited.add(va)
            if i.group(capstone.CS_GRP_RET):
                continue
            require(not i.group(capstone.CS_GRP_INT) and i.mnemonic not in {"hlt", "ud2"},
                    "unexpected script SDK trap")
            if i.group(capstone.CS_GRP_JUMP):
                require(i.operands[0].type == capstone.x86.X86_OP_IMM, "indirect script SDK jump")
                dest = i.operands[0].imm
                if dest not in by_va:
                    off = va - start
                    require(i.bytes[0] == 0xE9 and i.size == 5 and off in tails, "unexpected script SDK tail")
                    target = self.syms[tails[off]]["address"] if linked else self.code[tails[off]]
                    require(dest == target, "wrong script SDK tail binding")
                    seen_tails.add(off)
                else:
                    pending.append(dest)
                if i.mnemonic == "jmp":
                    continue
            pending.append(va + i.size)
        require(seen_tails == set(tails) and {a - start: i.bytes for a, i in by_va.items() if a not in visited} == padding,
                "script SDK tail or alignment differs")
        return instructions

    def throw_body(self, raw, start, throw_address):
        ins = list(self.decoder.disasm(raw, start))
        require(len(ins) >= 2 and sum(i.size for i in ins) == len(raw) and ins[-1].bytes == b"\xcc" and
                ins[-2].bytes[0] == 0xE8 and ins[-2].operands[0].imm == throw_address,
                "owner does not end in CxxThrowException and its terminal trap")
        require(all(not i.group(capstone.CS_GRP_JUMP) and not i.group(capstone.CS_GRP_RET) and
                    not i.group(capstone.CS_GRP_INT) and i.mnemonic not in {"hlt", "ud2"} and
                    (not i.group(capstone.CS_GRP_CALL) or i.bytes[0] == 0xE8) for i in ins[:-1]),
                "throw owner does not have the reviewed linear control flow")
        return ins

    def eh_record(self, suffix, native_handler, cleanup_provider=None):
        handler_name = "__ehhandler$" + suffix
        require(self.syms[handler_name]["owner"] == "module", "not a real linker EH handler")
        handler, raw, _, _ = self.body(handler_name, 27, cil=False, closed=False)
        require(raw[:4] == b"\x8b\x54\x24\x08" and raw[12] == 0xE8 and raw[17] == 0xB8 and raw[22] == 0xE9,
                "unreviewed GS handler shape")
        info = struct.unpack_from("<I", raw, 18)[0]
        fields = struct.unpack("<9I", self.read(info, 36, True))
        require(fields[0:2] == (0x19930522, 1) and fields[3:] == (0, 0, 0, 0, 0, 1), "not one-state cleanup-only EH")
        require(fields[2] == info - 8, "unreviewed unwind layout")
        unwind = self.read(info - 8, 8, True)
        state, action = struct.unpack("<2I", unwind)
        exception_ctor = suffix in (LOGIC_STRING, LOGIC_COPY)
        require(state == 0xFFFFFFFF and self.read(action, 3)[0] == (0x8B if exception_ctor else 0x8D) and
                self.read(action + 3, 1) == b"\xe9", "unreviewed cleanup")
        native_raw = self.native(native_handler, 27)
        require(native_raw[17] == 0xB8, "native EH handler role differs")
        native_info = struct.unpack_from("<I", native_raw, 18)[0]
        native_fields = struct.unpack("<9I", self.native(native_info, 36))
        native_action = struct.unpack_from("<I", self.native(native_fields[2], 8), 4)[0]
        require({a for a in self.highlow if info - 11 <= a < info + 36} == {info - 4, info + 8}, "unaccounted EH data pointers")
        require({a for a in self.highlow if handler - 3 <= a < handler + 27} == {handler + 18}, "handler pointer coverage differs")
        data = bytearray(self.read(info - 8, 44, True))
        struct.pack_into("<I", data, 4, native_action)
        struct.pack_into("<I", data, 16, native_fields[2])
        require(data == self.native(native_info - 8, 44), "complete FuncInfo/unwind differs")
        cleanup_name = "__unwindfunclet$" + suffix + "$0"
        require(self.syms[cleanup_name]["owner"] == "module" and self.syms[cleanup_name]["address"] == action,
                "not the real linker cleanup funclet")
        _, cleanup_raw, _, _ = self.body(cleanup_name, 8, cil=False, closed=False)
        require(not {a for a in self.highlow if action - 3 <= a < action + 8}, "unaccounted cleanup pointer")
        cleanup = bytearray(cleanup_raw)
        dest = action + 8 + struct.unpack_from("<i", cleanup, 4)[0]
        name = self.code_name(dest)
        expected = cleanup_provider or (BUFFER_DTOR if suffix == LOAD else OWNER_DTOR)
        require(name == expected, "wrong native cleanup provider")
        native_dest = self.code[name]
        struct.pack_into("<I", cleanup, 4, (native_dest - native_action - 8) & 0xFFFFFFFF)
        require(cleanup == self.native(native_action, 8), "whole cleanup funclet differs")
        out = bytearray(raw)
        require(self.code_name(handler + 17 + struct.unpack_from("<i", raw, 13)[0]) == "@__security_check_cookie@4", "wrong cookie check")
        require(self.code_name(handler + 27 + struct.unpack_from("<i", raw, 23)[0]) == "___CxxFrameHandler3", "wrong EH dispatcher")
        struct.pack_into("<I", out, 13, (0x81FB35 - native_handler - 17) & 0xFFFFFFFF)
        struct.pack_into("<I", out, 18, native_info)
        struct.pack_into("<I", out, 23, (0x81F7F7 - native_handler - 27) & 0xFFFFFFFF)
        require(out == native_raw, "complete GS handler differs")
        self.eh[suffix] = {"handler": native_handler, "size": 79, "relocations": 6,
                           "handler_exact": True, "handler_source_sha256": hashlib.sha256(out).hexdigest(),
                           "table_and_cleanup_exact": True}
        return bytes(out)

    def exception_graph(self):
        """Qualify the actual SDK throw types, slots and cleanup of the three new roots."""
        logic_vtable = "??_7logic_error@std@@6B@"
        length_vtable = "??_7length_error@std@@6B@"
        logic_delete = "??_Glogic_error@std@@UAEPAXI@Z"
        length_delete = "??_Glength_error@std@@UAEPAXI@Z"
        length_dtor = "??1length_error@std@@UAE@XZ"
        what = "?what@logic_error@std@@UBEPBDXZ"
        exception_copy = "??0exception@std@@QAE@ABV01@@Z"
        exception_dtor = "??1exception@std@@UAE@XZ"
        self.code.update({LOGIC_STRING: 0x401670, LOGIC_COPY: 0x4017A0,
                          LENGTH_COPY: 0x402620, STRING_DTOR: 0x401E00, THROW: 0x81FF80,
                          logic_delete: 0x4016F0, length_delete: 0x4016F0, length_dtor: 0x401740,
                          what: 0x4016E0, exception_copy: 0x81FD93, exception_dtor: 0x81FDEB,
                          "??0exception@std@@QAE@XZ": 0x81FD1C,
                          "?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z": 0x4020D0,
                          "?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z": 0x402200})
        literal = "??_C@_0BC@KBDMBKEH@deque?$DMT?$DO?5too?5long?$AA@"
        list_literal = "??_C@_0BB@MOGOBHAF@list?$DMT?$DO?5too?5long?$AA@"
        ti = "__TI3?AVlength_error@std@@"
        array = "__CTA3?AVlength_error@std@@"
        tables = {logic_vtable: 0x857604, length_vtable: 0x857A00, ti: 0x87FC00,
                  "??_7type_info@@6B@": 0x867894, array: 0x87FBF0}
        for symbol, native, size in ((logic_vtable, 0x857604, 8), (length_vtable, 0x857A00, 8),
                                     (ti, 0x87FC00, 16), (literal, 0x870FDC, 18), (list_literal, 0x870FC8, 17)):
            require(not self.syms[symbol]["function"], "exception data is code")
            self.roles.append((symbol, self.syms[symbol]["address"], native, size))
        for symbol, native, cleanup in ((LOGIC_STRING, 0x854358, exception_dtor),
                                        (LOGIC_COPY, 0x854328, exception_dtor),
                                        (ROW_XLEN, 0x8548E8, STRING_DTOR),
                                        (LIST_GROWTH, 0x8548E8, STRING_DTOR)):
            handler = "__ehhandler$" + symbol
            self.roles.append((handler, self.syms[handler]["address"], native, 1))
            self.eh_record(symbol, native, cleanup_provider=cleanup)

        # Include each vtable's complete-object locator, hierarchy, base array and
        # descriptors; shared bases have one identity and one native address.
        types = ("length_error", "logic_error", "exception")
        td = lambda t: "??_R0?AV" + t + "@std@@@8"
        base = lambda t: "??_R1A@?0A@EA@" + t + "@std@@8"
        bases = lambda t: "??_R2" + t + "@std@@8"
        hierarchy = lambda t: "??_R3" + t + "@std@@8"
        locator = lambda t: "??_R4" + t + "@std@@6B@"
        records = []
        for t, type_va, base_va, array_va, hierarchy_va in zip(
                types, (0x896C98, 0x896C78, 0x896C3C), (0x877EE0, 0x877F2C, 0x877F78),
                (0x877ED0, 0x877F20, 0x877FA4), (0x877EC0, 0x877F10, 0x877F94)):
            tables.update({td(t): type_va, base(t): base_va, bases(t): array_va, hierarchy(t): hierarchy_va})
            inherited = types[types.index(t):]
            records.extend([(td(t), 0, 9 + len(".?AV" + t + "@std@@"), {0: "??_7type_info@@6B@"}, False),
                            (base(t), 0, 28, {0: td(t), 24: hierarchy(t)}, True),
                            (bases(t), 0, 4 * len(inherited),
                             {4 * i: base(b) for i, b in enumerate(inherited)}, True),
                            (hierarchy(t), 0, 16, {12: bases(t)}, True)])
        for t, vtable, delete, loc in (("length_error", length_vtable, length_delete, 0x877EAC),
                                        ("logic_error", logic_vtable, logic_delete, 0x877EFC)):
            tables[locator(t)] = loc
            records.extend([(vtable, -4, 12, {0: locator(t), 4: delete, 8: what}, True),
                            (locator(t), 0, 20, {12: td(t), 16: hierarchy(t)}, True)])

        catches = []
        for t, copy, va in zip(types, (LENGTH_COPY, LOGIC_COPY, exception_copy), (0x87FBD4, 0x87FB98, 0x87FB60)):
            n = "__CT" + td(t) + copy + ("12" if t == "exception" else "40")
            tables[n] = va
            catches.append(n)
            records.append((n, 0, 28, {4: td(t), 24: copy}, True))
        records.extend([(array, 0, 16, {4 * (i + 1): n for i, n in enumerate(catches)}, True),
                        (ti, 0, 16, {4: length_dtor, 12: array}, True)])
        for symbol, addend, size, fields, readonly in records:
            start = self.syms[symbol]["address"] + addend
            resolved = bytearray(self.read(start, size, readonly))
            require({a for a in self.highlow if start - 3 <= a < start + size} ==
                    {start + off for off in fields}, "exception metadata relocation coverage differs")
            for off, name in fields.items():
                require(struct.unpack_from("<I", resolved, off)[0] == self.syms[name]["address"],
                        "wrong exception metadata target: " + name)
                struct.pack_into("<I", resolved, off, (tables | self.code)[name])
            require(resolved == self.native(tables[symbol] + addend, size),
                    "exception metadata differs: " + symbol)
        for name, size in ((STRING_DTOR, 38), (LENGTH_COPY, 25), (logic_delete, 71),
                           (length_delete, 71), (what, 14)):
            require(self.compare(name, self.code[name], size)["result"] == "exact",
                    "exception provider differs: " + name)
        start, raw, _, _ = self.body(length_dtor, 50, closed=False)
        ins = list(self.decoder.disasm(raw, start))
        require(sum(i.size for i in ins) == 50 and ins[-1].bytes[0] == 0xE9 and
                self.code_name(ins[-1].operands[0].imm) == exception_dtor, "wrong catchable cleanup tail")
        normalized, _ = self.normalize_instructions(raw, start, self.code[length_dtor], ins)
        require(normalized == self.native(self.code[length_dtor], 50), "catchable cleanup differs")
        return {"bytes": sum(size for _, _, size, _, _ in records),
                "relocations": sum(len(fields) for _, _, _, fields, _ in records)}

    def data_and_vtables(self):
        for n, (native, size) in DATA.items():
            src = self.syms[n]["address"]
            if n in SCRIPT_LITERALS:
                require(self.read(src, size, True) == self.native(native, size), "script delimiter differs")
            elif not n.startswith("??_7"):
                section = self.pe.get_section_by_rva(src - self.pe.OPTIONAL_HEADER.ImageBase)
                require(section is not None and section.Characteristics & 0x80000000 and
                        not section.Characteristics & 0x20000000, "mutable role is not writable data")
                require(common.coff().target_bytes(self.image, src, size, allow_virtual_zero=True) == common.coff().target_bytes(self.target, native, size, allow_virtual_zero=True),
                        "mutable data's initial bytes differ")
        getter = self.syms["_get_crc_table"]["address"]
        crc_getter = self.read(getter, 6)
        native_getter = self.native(0x7FD3D0, 6)
        require(crc_getter[0] == native_getter[0] == 0xB8 and crc_getter[-1] == native_getter[-1] == 0xC3,
                "CRC getter contract differs")
        crc_table = struct.unpack_from("<I", crc_getter, 1)[0]
        native_table = struct.unpack_from("<I", native_getter, 1)[0]
        require({a for a in self.highlow if getter - 3 <= a < getter + 6} == {getter + 1},
                "CRC getter relocation coverage differs")
        require(self.read(crc_table, 8192, True) == self.native(native_table, 8192), "complete CRC tables differ")
        families = [
            ("CFileReader", ["??_GCFileReader@@UAEPAXI@Z", "?read@CFileReader@@UAE_NPAXK@Z", "?last_read_size@CFileReader@@UBEKXZ", "?seek@CFileReader@@UAEJJH@Z", "?size@CFileReader@@UBEKXZ"], [0x40D190, 0x40D140, 0x40D170, 0x407820, 0x40D180], [45, 35, 4, 25, 13]),
            ("CPackageFileReader", ["??_GCPackageFileReader@@UAEPAXI@Z", "?read@CPackageFileReader@@UAE_NPAXK@Z", "?last_read_size@CFileReader@@UBEKXZ", "?seek@CPackageFileReader@@UAEJJH@Z", "?size@CPackageFileReader@@UBEKXZ"], [0x40D190, 0x41C1F0, 0x40D170, 0x41C260, 0x41B990], [45, 104, 4, 124, 4]),
        ]
        for cls, names, targets, sizes in families:
            table = "??_7" + cls + "@@6B@"
            values = struct.unpack("<5I", self.read(self.syms[table]["address"], 20, True))
            start = self.syms[table]["address"]
            require({a for a in self.highlow if start - 3 <= a < start + 20} ==
                    set(range(start, start + 20, 4)), "vtable relocation coverage differs")
            require(values == tuple(self.syms[n]["address"] for n in names), "wrong virtual provider identity")
            require(struct.pack("<5I", *targets) == self.native(DATA[table][0], 20), "native vtable slots differ")
            for name, va, size in zip(names, targets, sizes):
                self.code[name] = va
                require(self.compare(name, va, size)["result"] == "exact", "complete virtual provider differs")

    def verify_callers(self):
        self.eh_record(PLAIN, 0x8546F8)
        self.eh_record(ENCODED, 0x8546F8)
        self.eh_record(LOAD, 0x854E18)
        require(self.compare(LOAD, 0x40F370, 170, True)["result"] == "exact", "complete load caller differs")
        _, _, ins, _ = self.body(LOAD, 170, True)
        native_ins = common.closed_body(self.native(0x40F370, 170), 0x40F370)
        for name, address in ((CSV, 0x408AB0), (RESET, 0x40F950)):
            src_calls = [i for i in ins if i.bytes[0] == 0xE8 and i.operands[0].imm == self.syms[name]["address"]]
            native_calls = [i for i in native_ins if i.bytes[0] == 0xE8 and i.operands[0].imm == address]
            require(len(src_calls) == len(native_calls) == 1, "private entry lacks unique real caller edge")
        require(self.compare(CSV, 0x408AB0, 140)["result"] == "exact", "private dispatch not exact")
        _, _, dispatch, _ = self.body(CSV, 140)
        require(sum(i.bytes[0] == 0xE8 and i.operands[0].imm == self.syms[ENCODED]["address"] for i in dispatch) == 1,
                "encoded entry lacks exact caller edge")
        require(self.compare(OWNER_DTOR, 0x40D1C0, 15, True)["result"] == "exact", "reader-owner destructor differs")
        require(self.compare(BUFFER_DTOR, 0x4055F0, 14)["result"] == "exact", "actual private buffer destructor differs")


    def verify_script_bound_callers(self):
        for caller, size, callee, native_site, native_target in (
            (SCRIPT_PARSE, 399, SCRIPT_FIND, 0x4059E9, 0x405B30),
            (SCRIPT_FIND, 120, SCRIPT_BOUND, 0x405B42, 0x405FF0),
        ):
            _, _, instructions, _ = self.body(caller, size)
            linked_target = self.syms[callee]["address"]
            calls = [i for i in instructions if i.bytes[0] == 0xE8 and i.operands[0].imm == linked_target]
            require(len(calls) == 1 and self.native(native_site, 5) == b"\xe8" +
                    struct.pack("<i", native_target - native_site - 5), "wrong factory-map caller")
        require(self.compare(CHAR_COMPARE, 0x405560, 142)["result"] == "exact", "factory-map comparator differs")

    def verify_script_lifecycle(self):
        _, _, instructions, _ = self.body(SCRIPT_CLEAR_ALL, 170, True)
        inc = self.syms[SCRIPT_TREE_INC]["address"]
        require(sum(i.bytes[0] == 0xE8 and i.operands[0].imm == inc for i in instructions) == 1,
                "clear_commands does not call the actual checked increment")
        # These two deque owners fold to already credited texture-deque entries.
        for name, va, size in ((SCRIPT_DEQUE_DTOR, 0x4021C0, 5), (SCRIPT_DEQUE_TIDY, 0x402470, 102)):
            require(self.compare(name, va, size)["result"] == "exact", "folded script deque provider differs")
        handler_name = "__ehhandler$" + SCRIPT_DTOR
        funclets = tuple("__unwindfunclet$" + SCRIPT_DTOR + f"${i}" for i in range(2))
        require(all(self.syms[s]["owner"] == "module" for s in (handler_name, *funclets)),
                "wrong script destructor EH owner")
        handler, raw, _, _ = self.body(handler_name, 27, cil=False, closed=False)
        info = struct.unpack_from("<I", raw, 18)[0]
        self.roles.append(("script destructor FuncInfo", info, 0x880CE8, 36))
        regions = [(handler, raw, 0x854EB3, {13: 0x81FB35, 18: 0x880CE8, 23: 0x81F7F7})]
        for s, size, va, target in zip(funclets, (8, 11), (0x854EA0, 0x854EA8),
                                       (SCRIPT_MAP_DTOR, SCRIPT_DEQUE_DTOR), strict=True):
            a, r, _, _ = self.body(s, size, cil=False, closed=False)
            regions.append((a, r, va, {size - 4: self.code[target]}))
        for a, r, va, edges in regions:
            normalized, relocs = self.normalize_instructions(r, a, va, list(self.decoder.disasm(r, a)))
            require({x["offset"]: x["target"] for x in relocs} == edges
                    and normalized == self.native(va, len(r)), "script destructor EH code differs")
        table = info - 16
        data = bytearray(self.read(table, 52, True))
        native = self.native(0x880CD8, 52)
        refs = {4: (self.syms[funclets[0]]["address"], 0x854EA0),
                12: (self.syms[funclets[1]]["address"], 0x854EA8), 24: (table, 0x880CD8)}
        require({a - table for a in self.highlow if table - 3 <= a < table + 52} == set(refs),
                "script destructor metadata relocations differ")
        for off, (src, dst) in refs.items():
            require(struct.unpack_from("<I", data, off)[0] == src and struct.unpack_from("<I", native, off)[0] == dst,
                    "wrong script destructor unwind binding")
            struct.pack_into("<I", data, off, dst)
        require(data == native, "script destructor metadata differs")
        self.eh[SCRIPT_DTOR] = {"handler": 0x854EB3, "size": 98, "relocations": 8,
                                "handler_exact": True, "table_and_cleanup_exact": True}

    def verify_palette(self):
        require(PALETTE_RAW not in self.exports, "raw palette entry must stay private")
        self.eh_record(PALETTE_RAW, 0x854698)
        require(self.compare(PALETTE_DISPATCH, 0x408BE0, 163, True)["result"] == "exact",
                "complete palette dispatch differs")
        _, _, ins, _ = self.body(PALETTE_DISPATCH, 163, True)
        for name in (PALETTE_RAW, PALETTE_BMP):
            require(sum(i.bytes[0] == 0xE8 and i.operands[0].imm == self.syms[name]["address"] for i in ins) == 1,
                    "palette entry lacks its unique native dispatch edge")


def verify_literals(graph, contract):
    contract = {**contract, **SCRIPT_LITERALS}
    image = common.local(IMAGE)
    objects = [*(image.with_suffix(p + ".literals.obj") for p in ("", ".list-growth", ".script", ".script-life", ".script-tree")),
               *[image.with_suffix(".sdk") / n for n in ("store.obj", "mode.obj", "node.obj", "critical.obj", "crc32.obj", "csv-operations.obj", "script-compare.obj")]]
    seen = set()
    for obj in objects:
        data, sections, syms = common.coff().coff_object(obj)
        for symbol in syms.values():
            name = symbol["name"]
            if symbol["section"] <= 0 or not name.startswith(("??_C@", "__real@", "__xmm@")):
                continue
            require(name in contract, "source literal inventory differs")
            seen.add(name)
            raw = common.coff().coff_defined_data_bytes(data, sections, symbol)
            require(len(raw) == contract[name]["size"], "source literal extent differs")
            common.coff().verify_literal_symbol(graph.target, data, sections, symbol, contract[name]["address"], 0)
            if name in graph.syms:
                require(graph.read(graph.syms[name]["address"], len(raw), True) == raw, "actual CIL literal differs")
    require(seen == set(contract), "unused literal contract")
    cil_owners = {image.with_suffix(owner_suffix(s)).name for s in (PLAIN, LIST_GROWTH, SCRIPT_LOAD, SCRIPT_CLEAR, SCRIPT_TREE_INC)}
    authored = {n for n, s in graph.syms.items() if s["owner"] in cil_owners and
                n.startswith(("??_C@", "__real@", "__xmm@"))}
    require(authored <= set(contract), "unqualified authored CIL literal")


def compare_artifact(unit, image, map_text, target):
    name = validate(unit)
    graph = Graph(image, map_text, target)
    contract = lock()
    verify_literals(graph, contract["literals"])
    graph.data_and_vtables()
    graph.verify_callers()
    if name in PALETTE_UNITS:
        graph.verify_palette()
    metadata = graph.exception_graph() if name in EXCEPTION_UNITS else None
    if name in SCRIPT_UNITS:
        parser = graph.syms[SCRIPT_PARSE]
        require(parser["function"] and parser["owner"] == Path(IMAGE).with_suffix(owner_suffix(SCRIPT_PARSE)).name,
                "missing real command parser")
        graph.eh_record(SCRIPT_LOAD, 0x854978, BUFFER_DTOR)
        graph.verify_script_bound_callers()
        # The text-loader and deque-clear entries use private receiver ABIs.
        script_graph = {n: graph.compare(*sig) for n, sig in SCRIPT_UNITS.items()}
        require(all(r["result"] == "exact" for n, r in script_graph.items() if n != name),
                "script caller or private provider differs")
        result = script_graph[name]
    elif name in SCRIPT_LIFE_UNITS:
        graph.verify_script_lifecycle()
        lifecycle = {n: graph.compare(*sig) for n, sig in SCRIPT_LIFE_UNITS.items()}
        require(all(r["result"] == "exact" for n, r in lifecycle.items() if n != name), "script lifecycle peer differs")
        result = lifecycle[name]
    else:
        result = graph.compare(*SPEC[name])
    if metadata:
        result["verified_exception_metadata"] = metadata
    result.update({"artifact_kind": "linked-pe", "unit": name, "associated_eh": graph.eh,
                   "caller_and_handler_exact": True, "verified_literals": contract["literals"] | SCRIPT_LITERALS})
    return result


def verify_receipt(name, receipt):
    unit = common.units()[name]
    validate(unit, name)
    require(receipt["schema"] == "th123-file-loading-pe-v1" and set(receipt["units"]) == set(SPEC), "wrong file receipt")
    require(receipt["tools"] == pinned_tools(), "file tool/header provenance differs")
    require(receipt["parsers"] == {"capstone": capstone.__version__, "pefile": pefile.__version__}, "file parser versions differ")
    require(set(receipt["sha256"]) == {str(p.relative_to(ROOT)) for p in artifact_paths()}, "incomplete file receipt")
    for path, digest in receipt["sha256"].items():
        require(common.sha(common.local(path)) == digest, "stale file input/artifact: " + path)


def compare_unit(name):
    unit = common.units()[name]
    image = common.local(IMAGE)
    verify_receipt(name, json.loads(image.with_suffix(".link.json").read_text()))
    return compare_artifact(unit, image.read_bytes(), image.with_suffix(".map").read_text(), common.coff().verified_target())
