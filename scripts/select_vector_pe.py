"""Two complete VC8 checked scalar-vector wrappers used by CSelect."""
import json
import os
from pathlib import Path
import subprocess

import capstone
import pefile

import linked_pe as common
from linked_pe import require

SOURCE = "src/ui/SelectScalarVector.cpp"
IMAGE = "build/ui/SelectScalarVector.dll"
PROFILE = ["/O2", "/GL", "/GS", "/GR", "/EHsc", "/MT"]
PUSH = "?push_back@?$vector@IV?$allocator@I@std@@@std@@QAEXABI@Z"
INSERT = "?insert@?$vector@IV?$allocator@I@std@@@std@@QAE?AV?$_Vector_iterator@IV?$allocator@I@std@@@2@V32@ABI@Z"
FILL = "?_Insert_n@?$vector@IV?$allocator@I@std@@@std@@IAEXV?$_Vector_iterator@IV?$allocator@I@std@@@2@IABI@Z"
INVALID = "__invalid_parameter_noinfo"
SYMBOLS = {PUSH: 0x40DFC0, INSERT: 0x40E1B0, FILL: 0x40E330, INVALID: 0x81FF70}
LITERALS = {"??_C@_0P@GHFPNOJB@bad?5allocation?$AA@": {"address": 0x870F7C, "size": 15},
            "??_C@_0BD@OLBABOEK@vector?$DMT?$DO?5too?5long?$AA@": {"address": 0x870F98, "size": 19}}
SPEC = {"select-scalar-vector-push-back": (PUSH, 110, 4, 2, INSERT),
        "select-scalar-vector-insert-one": (INSERT, 143, 16, 5, FILL)}


def unit_contract(name):
    symbol, size, _, _, provider = SPEC[name]
    return {"artifact_kind": "linked-pe", "linked_contract": "select-vector-v1", "source": SOURCE,
            "object": IMAGE, "profile": PROFILE, "inputs": [], "symbol": symbol, "target_address": SYMBOLS[symbol],
            "size": size, "compare_size": size, "symbols": {k: SYMBOLS[k] for k in (INVALID, provider)},
            "literals": LITERALS}


def verify_units():
    owners = {k: u for k, u in common.units().items() if u["object"] == IMAGE}
    require(owners == {k: unit_contract(k) for k in SPEC}, "select scalar vector recipe differs")


def artifacts():
    image = common.local(IMAGE)
    return image, image.with_suffix(".map"), image.with_suffix(".ltcg.obj")


def receipt_paths():
    return {*artifacts(), *(common.local(p) for p in (SOURCE, "config/match-units.toml", "config/target.toml",
        "config/tools.lock.toml", "scripts/linked_pe.py", "scripts/select_vector_pe.py",
        "scripts/compare-coff-function.py", "scripts/compile-unit.sh", "scripts/run-headless-wine.sh"))}


def build(name):
    require(name in SPEC, "unreviewed select scalar owner")
    verify_units()
    tools = common.tool_inputs()
    image, map_path, obj = artifacts()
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
    commands = [["scripts/compile-unit.sh", SOURCE, str(obj), *PROFILE],
                ["scripts/run-headless-wine.sh", "wine", str(vc / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
                 "/NODEFAULTLIB", "/OPT:REF", "/OPT:NOICF", "/BASE:0x10000000", "/FIXED:NO",
                 "/MAP:" + win(map_path), "/OUT:" + win(image), *("/EXPORT:" + s for s in (PUSH, INSERT, FILL)),
                 *map(win, [obj, *libs])]]
    for cmd, suffix in zip(commands, (".compile.log", ".link.log")):
        path = image.with_suffix(suffix)
        with path.open("w") as log:
            rc = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=120)
        require(rc.returncode == 0, "select scalar vector build failed: " + str(path))
    metadata = {"schema": "th123-select-vector-v1", "commands": commands, "tools": tools,
                "sha256": {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(receipt_paths())},
                "parsers": {"capstone": capstone.__version__, "pefile": pefile.__version__}}
    receipt_path.write_text(json.dumps(metadata, indent=2) + "\n")
    return metadata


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
    c = common.coff()
    for symbol, size, pop, _, _ in SPEC.values():
        require(not any(k.startswith(("__ehhandler$" + symbol, "__unwindfunclet$" + symbol)) for k in syms),
                "unexpected select wrapper EH")
        a = SYMBOLS[symbol]
        require(all(i.bytes == bytes((0xc2, pop, 0)) for i in
                    common.closed_body(c.target_bytes(target, a, size), a) if i.mnemonic == "ret"),
                "native select wrapper stack ABI differs")
    # The fill insertion is context only: verify its public ABI and ownership,
    # never compare a shortened version of it or credit its unmatched body.
    start = exports[FILL]
    end = min((v["address"] for v in syms.values() if v["function"] and v["address"] > start), default=start)
    body = common.pe_bytes(pe, start, end - start).rstrip(b"\xcc")
    require(len(body) == 582 and 0 <= end - start - len(body) < 16, "select insertion context end differs")
    for ins in (common.closed_body(body, start), common.closed_body(c.target_bytes(target, SYMBOLS[FILL], 475), SYMBOLS[FILL])):
        returns = [i.bytes for i in ins if i.mnemonic == "ret"]
        require(returns == [b"\xc2\x10\0"] * 3, "select insertion context stack ABI differs")
    result = None
    for n in SPEC:
        unit = unit_contract(n)
        candidate = common.compare_body(unit, image, map_text, target)
        require(candidate["relocation_count"] == SPEC[n][3], "select wrapper relocation count differs")
        if n == name:
            result = candidate
        else:
            require(candidate["result"] == "exact", "select wrapper dependency differs")
    require(result is not None, "unreviewed select wrapper")
    return result


def compare_unit(name):
    verify_units()
    image, map_path, _ = artifacts()
    receipt = json.loads(image.with_suffix(".link.json").read_text())
    require(receipt["schema"] == "th123-select-vector-v1" and receipt["tools"] == common.tool_inputs()
            and receipt["parsers"] == {"capstone": capstone.__version__, "pefile": pefile.__version__},
            "select vector tool provenance differs")
    expected = {str(p.relative_to(common.ROOT)): common.sha(p) for p in receipt_paths()}
    require(receipt["sha256"] == expected, "stale/incomplete select vector receipt")
    unit = unit_contract(name)
    result = compare_artifact(name, image.read_bytes(), map_path.read_text(), common.coff().verified_target())
    result.update(unit=name, symbol=unit["symbol"], target_address=f"0x{unit['target_address']:08X}", object=IMAGE)
    return result
