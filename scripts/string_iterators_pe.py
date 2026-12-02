"""Fixed real-SDK CIL string iterators, sharing the strict direct-call PE proof."""
from pathlib import Path
import json
import os
import struct
import subprocess
import capstone
import pefile
import linked_pe as common

ROOT = common.ROOT
require = common.require
SOURCE = 'src/assets/String28Iterators.cpp'
ERASE_SOURCE = 'src/assets/String28Erase.cpp'
INSERT_SOURCE = 'src/assets/String28Insert.cpp'
IMAGE = 'build/assets/String28Iterators.dll'
LOCK = 'config/string-iterator-inputs.json'
PROFILE = ['/O2', '/GL', '/GS-', '/GR', '/EHsc', '/MT']
END = '?end@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE?AV?$_String_iterator@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ'
ERASE_RANGE = '?erase@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE?AV?$_String_iterator@DU?$char_traits@D@std@@V?$allocator@D@2@@2@V32@0@Z'
ERASE_OFFSET = '?erase@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@II@Z'
INSERT_ITERATOR = '?insert@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE?AV?$_String_iterator@DU?$char_traits@D@std@@V?$allocator@D@2@@2@V32@D@Z'
INSERT_OFFSET = '?insert@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@IID@Z'
ITERATOR_ADVANCE = '??Y?$_String_const_iterator@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@H@Z'
CHAR_ASSIGN = '?_Chassign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEXIID@Z'
INVALID = '__invalid_parameter_noinfo'
SPEC = {'string28-end': (END, 0x40FE10, 90, {INVALID: 0x81FF70}),
        'string28-erase-range': (ERASE_RANGE, 0x40FD00, 257, {INVALID: 0x81FF70, ERASE_OFFSET: 0x4022D0}),
        'string28-insert-iterator': (INSERT_ITERATOR, 0x40FC00, 244,
                                    {INVALID: 0x81FF70, INSERT_OFFSET: 0x410250, ITERATOR_ADVANCE: 0x4105A0})}
ERASE_BINDINGS = {'?_Xran@_String_base@std@@SAXXZ': 0x7FB93A, '_memmove_s': 0x81FCC1}

PROVIDERS = {ERASE_OFFSET: (0x4022D0, 131, 2, ERASE_BINDINGS),
             INSERT_OFFSET: (0x410250, 253, 6, {'?_Xran@_String_base@std@@SAXXZ': 0x7FB93A,
                                              '?_Xlen@_String_base@std@@SAXXZ': 0x7FB8FB,
                                              '?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEXII@Z': 0x4024E0,
                                              '_memmove_s': 0x81FCC1, CHAR_ASSIGN: 0x4104B0}),
             ITERATOR_ADVANCE: (0x4105A0, 89, 2, {INVALID: 0x81FF70}),
             CHAR_ASSIGN: (0x4104B0, 88, 1, {'_memset': 0x8201B0})}


def inputs():
    return [LOCK, ERASE_SOURCE, INSERT_SOURCE, 'src/assets/String28.hpp']


def lock():
    data = json.loads(common.local(LOCK).read_text())
    require(data['schema'] == 'th123-string-iterator-inputs-v1', 'string iterator input schema')
    require(data['cpp_runtime']['path'] == 'lib/libcpmt.lib', 'unreviewed C++ runtime')
    path = ROOT / '.tools/msvc80-sp1' / data['cpp_runtime']['path']
    require(path.stat().st_size == data['cpp_runtime']['size'] and common.sha(path) == data['cpp_runtime']['sha256'],
            'C++ runtime hash differs')
    return data


def validate(unit, name=None):
    names = [n for n, (s, va, size, _) in SPEC.items()
             if (unit['symbol'], unit['target_address'], unit['size']) == (s, va, size)]
    require(len(names) == 1 and (name is None or name == names[0]), 'unreviewed string owner/extent')
    require(unit.get('artifact_kind') == 'linked-pe' and unit.get('linked_contract') == 'string-iterators-v1',
            'unreviewed string contract')
    require((unit['source'], unit['object'], unit['profile']) == (SOURCE, IMAGE, PROFILE), 'string recipe differs')
    require(unit.get('compare_size', unit['size']) == unit['size'], 'string owner cannot be shortened')
    require(unit['inputs'] == inputs() and unit['provider_source_lock'] == LOCK, 'incomplete string inputs')
    require(unit.get('symbols') == SPEC[names[0]][3] and not unit.get('relocations'), 'string callee bindings differ')
    require(unit.get('literals') == lock()['literals'], 'string literal contract differs')
    return names[0]


def artifact_paths():
    image = common.local(IMAGE)
    return {common.local(SOURCE), *map(common.local, inputs()), image, image.with_suffix('.map'),
            image.with_suffix('.ltcg.obj'), image.with_suffix('.literals.obj'), image.with_suffix('.erase.obj'), image.with_suffix('.insert.obj'),
            *[ROOT / p for p in ('config/match-units.toml', 'config/target.toml', 'config/tools.lock.toml',
                                 'scripts/string_iterators_pe.py', 'scripts/linked_pe.py', 'scripts/compile-unit.sh',
                                 'scripts/run-headless-wine.sh', 'scripts/compare-coff-function.py',
                                 'scripts/build-linked-unit.py', 'scripts/compare-linked-function.py',
                                 'scripts/replay-exact-units.py')]}


def pinned_tools():
    result = common.tool_inputs()
    path = ROOT / '.tools/msvc80-sp1/lib/libcpmt.lib'
    result[str(path.relative_to(ROOT))] = common.sha(path)
    return result


def build(name):
    units = common.units()
    validate(units[name], name)
    peers = {n: u for n, u in units.items() if u['object'] == IMAGE}
    require(set(peers) == set(SPEC), 'string graph roots differ')
    for n, u in peers.items():
        validate(u, n)
    image = common.local(IMAGE)
    image.parent.mkdir(parents=True, exist_ok=True)
    vc = ROOT / '.tools/msvc80-sp1'
    win = lambda p: 'Z:' + str(p.resolve()).replace('/', '\\')
    env = os.environ.copy()
    for key in ('CL', '_CL_', 'LINK', '_LINK_', 'INCLUDE', 'LIB', 'LIBPATH', 'TH123_EXTRA_INCLUDE_DIRS',
                'TH123_MSVC8_ROOT', 'TH123_WINEPREFIX', 'WINE'):
        env.pop(key, None)
    env['WINEPATH'] = win(vc / 'bin')
    commands = []
    recipes = [(SOURCE, image.with_suffix('.ltcg.obj'), PROFILE),
               (SOURCE, image.with_suffix('.literals.obj'), [p for p in PROFILE if p != '/GL']),
               (ERASE_SOURCE, image.with_suffix('.erase.obj'), [p for p in PROFILE if p != '/GL']),
               (INSERT_SOURCE, image.with_suffix('.insert.obj'), [p for p in PROFILE if p != '/GL'])]
    for source, output, flags in recipes:
        output.unlink(missing_ok=True)
        cmd = ['scripts/compile-unit.sh', source, str(output), *flags]
        commands.append(cmd)
        with output.with_suffix('.compile.log').open('w') as stream:
            done = subprocess.run(cmd, cwd=ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=180)
        require(done.returncode == 0, 'string compile failed: ' + source)
    for p in (image, image.with_suffix('.map'), image.with_suffix('.link.json')):
        p.unlink(missing_ok=True)
    libraries = [vc / n for n in ('lib/libcmt.lib', 'lib/libcpmt.lib', 'lib/oldnames.lib', 'PlatformSDK/Lib/Kernel32.Lib')]
    cmd = ['scripts/run-headless-wine.sh', 'wine', str(vc / 'bin/link.exe'), '/nologo', '/DLL', '/LTCG',
           '/NODEFAULTLIB', '/OPT:REF', '/OPT:NOICF', '/BASE:0x10000000', '/FIXED:NO',
           '/MAP:' + win(image.with_suffix('.map')), '/OUT:' + win(image)]
    cmd += ['/EXPORT:' + s for s, _, _, _ in SPEC.values()]
    cmd += [win(p) for p in [image.with_suffix('.ltcg.obj'), image.with_suffix('.erase.obj'), image.with_suffix('.insert.obj'), *libraries]]
    commands.append(cmd)
    with image.with_suffix('.link.log').open('w') as stream:
        done = subprocess.run(cmd, cwd=ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=180)
    require(done.returncode == 0, 'string link failed')
    receipt = {'schema': 'th123-string-iterators-pe-v1', 'units': sorted(peers), 'commands': commands,
               'sha256': {str(p.relative_to(ROOT)): common.sha(p) for p in sorted(artifact_paths())},
               'tools': pinned_tools(), 'parsers': {'capstone': capstone.__version__, 'pefile': pefile.__version__}}
    image.with_suffix('.link.json').write_text(json.dumps(receipt, indent=2) + '\n')
    return receipt


def verify_provider(obj, target, symbol=ERASE_OFFSET):
    native, size, expected_relocations, bindings = PROVIDERS[symbol]
    code, relocs, _, _, _ = common.coff().object_function(obj, symbol)
    require(len(code) == size and len(relocs) == expected_relocations, 'complete SDK provider extent/relocations differ')
    raw = bytearray(code)
    names = set()
    for r in relocs:
        require(not r['same_section'] and r['type'] == 'REL32' and r['symbol'] in bindings,
                'unqualified SDK provider relocation')
        offset = r['offset']
        require(struct.unpack_from('<I', code, offset)[0] == 0, 'unreviewed SDK provider addend')
        struct.pack_into('<I', raw, offset, (bindings[r['symbol']] - native - offset - 4) & 0xffffffff)
        names.add(r['symbol'])
    require(names == set(bindings), 'SDK provider bindings differ')
    common.closed_body(bytes(raw), native)
    require(raw == common.coff().target_bytes(target, native, size), 'complete SDK provider differs')
    return code, relocs


def verify_linked_provider(pe, syms, obj, symbol, code, relocs):
    entry = syms[symbol]
    require(entry['function'] and entry['owner'] == obj.name, 'SDK provider is not the real normal object')
    start = entry['address']
    following = [s['address'] for s in syms.values() if s['function'] and s['address'] > start]
    require(following, 'missing SDK provider boundary')
    span = common.pe_bytes(pe, start, min(following) - start)
    raw = span.rstrip(b'\xcc')
    require(len(raw) == len(code) and 0 <= len(span) - len(raw) < 16, 'whole linked SDK provider extent differs')
    expected = bytearray(code)
    for r in relocs:
        callee = syms[r['symbol']]
        require(callee['function'], 'SDK provider callee is not code')
        struct.pack_into('<I', expected, r['offset'], (callee['address'] - start - r['offset'] - 4) & 0xffffffff)
    require(raw == expected, 'actual linked SDK provider differs from its exact COFF definition')
    for block in getattr(pe, 'DIRECTORY_ENTRY_BASERELOC', []):
        require(not any(e.type and start - 3 <= pe.OPTIONAL_HEADER.ImageBase + e.rva < start + len(raw)
                        for e in block.entries), 'unexpected SDK provider PE relocation')


def verify_literals(target):
    image = common.local(IMAGE)
    contract = lock()['literals']
    seen = set()
    for obj in (image.with_suffix('.literals.obj'), image.with_suffix('.erase.obj'), image.with_suffix('.insert.obj')):
        data, sections, syms = common.coff().coff_object(obj)
        for s in syms.values():
            name = s['name']
            if s['section'] <= 0 or not name.startswith(('??_C@', '__real@', '__xmm@')):
                continue
            require(name in contract, 'undefined string literal contract')
            lit = common.coff().coff_defined_data_bytes(data, sections, s)
            require(len(lit) == contract[name]['size'], 'complete string literal extent differs')
            common.coff().verify_literal_symbol(target, data, sections, s, contract[name]['address'], 0)
            seen.add(name)
    require(seen == set(contract), 'unused string literal contract')


def compare_artifact(unit, image, map_text, target):
    name = validate(unit)
    pe = pefile.PE(data=image)
    exports = {e.name.decode(): pe.OPTIONAL_HEADER.ImageBase + e.address
               for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
    require(set(exports) == {s for s, _, _, _ in SPEC.values()}, 'string exports differ')
    verify_literals(target)
    syms = common.map_symbols(map_text)
    for symbol in PROVIDERS:
        obj = common.local(IMAGE).with_suffix('.erase.obj' if symbol == ERASE_OFFSET else '.insert.obj')
        code, relocs = verify_provider(obj, target, symbol)
        verify_linked_provider(pe, syms, obj, symbol, code, relocs)
    result = common.compare_body(unit, image, map_text, target)
    result.update(unit=name, exact_erase_provider_bytes=131, exact_insert_provider_bytes=430)
    return result


def verify_receipt(name, receipt):
    validate(common.units()[name], name)
    require(receipt['schema'] == 'th123-string-iterators-pe-v1' and set(receipt['units']) == set(SPEC), 'string receipt differs')
    require(receipt['tools'] == pinned_tools(), 'string tool/header provenance differs')
    require(receipt['parsers'] == {'capstone': capstone.__version__, 'pefile': pefile.__version__}, 'string parser versions differ')
    require(set(receipt['sha256']) == {str(p.relative_to(ROOT)) for p in artifact_paths()}, 'incomplete string receipt')
    for path, digest in receipt['sha256'].items():
        require(common.sha(common.local(path)) == digest, 'stale string input/artifact: ' + path)


def compare_unit(name):
    image = common.local(IMAGE)
    verify_receipt(name, json.loads(image.with_suffix('.link.json').read_text()))
    return compare_artifact(common.units()[name], image.read_bytes(), image.with_suffix('.map').read_text(),
                            common.coff().verified_target())
