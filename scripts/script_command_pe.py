"""VC8 script cursor and private checked deque dereference replay."""
import json
import os
from pathlib import Path
import struct
import subprocess

import capstone
import pefile

import linked_pe as common
from linked_pe import require

CONTRACT = 'script-command-v1'
BUILD_ONCE_PER_IMAGE = True
SOURCE = 'src/battle/ScriptNextCommand.cpp'
DEQUE_SOURCE = 'src/library/ScriptCommandDeque.cpp'
HEADERS = ['src/battle/ScriptCommandRegistry.hpp', 'src/battle/ScriptCommandRuntime.hpp']
IMAGE = Path('build/battle/ScriptNextCommand.dll')
PROFILE = common.PROFILE
NEXT = '?next_command@CScript@@QAEPAVCCommandBase@@XZ'
DEREF = ('??D?$_Deque_const_iterator@PAVCCommandBase@@V?$allocator@PAVCCommandBase@@@std@@$00@std@@'
         'QBEABQAVCCommandBase@@XZ')
INVALID = '__invalid_parameter_noinfo'
SPEC = {
    'script-next-command': (NEXT, SOURCE, 0x405AC0, 104, {0x15: INVALID, 0x28: INVALID, 0x3A: DEREF,
                                                         0x47: INVALID, 0x5A: INVALID}),
    'script-command-deque-dereference': (DEREF, DEQUE_SOURCE, 0x405C20, 73, {0x19: INVALID, 0x2C: INVALID}),
}
TARGETS = {s: a for s, _, a, _, _ in SPEC.values()} | {INVALID: 0x81FF70}


def unit_contract(name):
    sym, src, va, size, _ = SPEC[name]
    return {'artifact_kind': 'linked-pe', 'linked_contract': CONTRACT, 'source': src, 'object': str(IMAGE),
            'profile': PROFILE, 'symbol': sym, 'target_address': va, 'size': size, 'compare_size': size,
            'inputs': sorted([*HEADERS, DEQUE_SOURCE if src == SOURCE else SOURCE])}


def validate(name):
    units = {n: u for n, u in common.units().items() if u['object'] == str(IMAGE)}
    require(name in SPEC and units == {n: unit_contract(n) for n in SPEC}, 'script cursor recipe differs')


def artifacts():
    image = common.local(str(IMAGE))
    return image, image.with_suffix('.map'), image.with_suffix('.ltcg.obj'), image.with_suffix('.deque.ltcg.obj')


def fingerprints():
    paths = {*artifacts(), *[common.local(p) for p in [SOURCE, DEQUE_SOURCE, *HEADERS, 'config/match-units.toml',
            'config/target.toml', 'config/tools.lock.toml', 'scripts/linked_pe.py', 'scripts/script_command_pe.py',
            'scripts/compare-coff-function.py', 'scripts/compile-unit.sh', 'scripts/run-headless-wine.sh']]}
    return {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(paths)}


def build(name):
    validate(name)
    tools = common.tool_inputs()
    image, map_path, obj, deque = artifacts()
    image.parent.mkdir(parents=True, exist_ok=True)
    receipt = image.with_suffix('.link.json')
    for p in (*artifacts(), receipt):
        p.unlink(missing_ok=True)
    vc = common.ROOT / '.tools/msvc80-sp1'
    win = lambda p: 'Z:' + str(p.resolve()).replace('/', '\\')
    env = os.environ.copy()
    for k in ('CL', '_CL_', 'LINK', '_LINK_', 'INCLUDE', 'LIB', 'LIBPATH', 'TH123_EXTRA_INCLUDE_DIRS',
              'TH123_MSVC8_ROOT', 'TH123_WINEPREFIX', 'WINE'):
        env.pop(k, None)
    env['WINEPATH'] = win(vc / 'bin')
    libs = [vc / p for p in ('lib/libcmt.lib', 'lib/libcpmt.lib', 'lib/oldnames.lib', 'PlatformSDK/Lib/Kernel32.Lib')]
    commands = [
        ['scripts/compile-unit.sh', SOURCE, str(obj), *PROFILE],
        ['scripts/compile-unit.sh', DEQUE_SOURCE, str(deque), *PROFILE, '/Ob0'],
        ['scripts/run-headless-wine.sh', 'wine', str(vc / 'bin/link.exe'), '/nologo', '/DLL', '/LTCG',
         '/NODEFAULTLIB', '/OPT:REF', '/OPT:NOICF', '/BASE:0x10000000', '/FIXED:NO', '/MAP:' + win(map_path),
         '/OUT:' + win(image), '/EXPORT:' + NEXT, *map(win, [obj, deque, *libs])],
    ]
    for cmd, out in zip(commands, (obj, deque, image), strict=True):
        log = out.with_suffix('.build.log')
        with log.open('w') as stream:
            proc = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=120)
        require(proc.returncode == 0, 'script cursor build failed: ' + str(log))
    result = {'schema': CONTRACT, 'commands': commands, 'tools': tools, 'sha256': fingerprints(),
              'parsers': {'capstone': capstone.__version__, 'pefile': pefile.__version__}}
    receipt.write_text(json.dumps(result, indent=2) + '\n')
    return result


def compare_artifact(name, image, map_text, target):
    pe = pefile.PE(data=image)
    require((pe.FILE_HEADER.Machine, pe.OPTIONAL_HEADER.Magic) == (0x14c, 0x10b), 'not an i386 PE')
    base = pe.OPTIONAL_HEADER.ImageBase
    symbols = common.map_symbols(map_text)
    exports = {e.name.decode('ascii'): base + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
    require(exports == {NEXT: symbols[NEXT]['address']}, 'wrong script cursor export')
    obj, deque = artifacts()[2:]
    for s, owner in ((NEXT, obj.name), (DEREF, deque.name), (INVALID, 'libcmt:invarg.obj')):
        require(symbols[s]['function'] and symbols[s]['owner'] == owner, 'wrong provider: ' + s)
    require(not any(s.startswith(('__ehhandler$', '__catch$')) and (NEXT in s or DEREF in s) for s in symbols),
            'unexpected script cursor EH owner')
    relocs = {base + r.rva for block in pe.DIRECTORY_ENTRY_BASERELOC for r in block.entries if r.type}
    c = common.coff()
    results = {}
    # Always check both owners; the private iterator receives its ABI from the real caller.
    for unit, (sym, _, va, size, bindings) in SPEC.items():
        start = symbols[sym]['address']
        end = min(v['address'] for v in symbols.values() if v['function'] and v['address'] > start)
        require(end - start - size in range(16), 'unexpected script cursor owner extent')
        section = pe.get_section_by_rva(start-base)
        require(section is not None and section.Characteristics & 0x20000000
                and not section.Characteristics & 0x80000000 and section.contains_rva(end-1-base),
                'invalid script cursor code section')
        extent = common.pe_bytes(pe, start, end-start)
        body = bytearray(extent[:size])
        require(extent[size:] == b'\xcc'*(end-start-size), 'non-alignment bytes after script cursor')
        require(not any(start <= r < start + size for r in relocs), 'unexpected script cursor PE relocation')
        native = c.target_bytes(target, va, size)
        calls = set()
        for i in common.closed_body(body, start):
            for op in i.operands:
                if op.type == capstone.x86.X86_OP_MEM:
                    require(op.mem.base and not op.mem.segment, 'unexpected absolute script cursor memory operand')
            if i.group(capstone.CS_GRP_RET):
                require(i.bytes == b'\xc3', 'wrong script cursor RET')
            if i.group(capstone.CS_GRP_CALL):
                require(i.bytes[0] == 0xe8 and i.size == 5, 'unreviewed script cursor call')
                off = i.address-start+1
                require(off in bindings and i.operands[0].imm == symbols[bindings[off]]['address'], 'wrong script cursor callee')
                dest = TARGETS[bindings[off]]
                require(va+off+4+struct.unpack_from('<i', native, off)[0] == dest, 'wrong native script cursor callee')
                struct.pack_into('<i', body, off, dest-va-off-4)
                calls.add(off)
        require(calls == set(bindings) and body == native, 'script cursor bound bytes differ')
        results[unit] = {'result': 'exact', 'matched_compared_bytes': size, 'compared_size': size,
                         'relocation_count': len(calls), 'same_section_relocations': 0, 'external_relocations': len(calls)}
    return results[name]


def compare_unit(name):
    validate(name)
    image, map_path, *_ = artifacts()
    receipt = json.loads(image.with_suffix('.link.json').read_text())
    require(receipt.get('schema') == CONTRACT and receipt.get('tools') == common.tool_inputs()
            and receipt.get('sha256') == fingerprints()
            and receipt.get('parsers') == {'capstone': capstone.__version__, 'pefile': pefile.__version__},
            'stale script cursor receipt')
    return compare_artifact(name, image.read_bytes(), map_path.read_text(), common.coff().verified_target())
