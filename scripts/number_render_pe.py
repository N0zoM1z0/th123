"""Complete VC8 number draw dispatch and the real orientation/PRNG startup."""
import json
import os
from pathlib import Path
import struct
import subprocess

import capstone
import pefile

import file_loading_pe as file
import linked_pe as common
import texture_manager_lifetime_pe as texture
from linked_pe import require

SOURCE = 'src/ui/DesignNumberRender.cpp'
ANGLE = 'src/engine/AngleLookup.cpp'
FLOAT_ANGLE = 'src/engine/FloatAngleLookup.cpp'
TILE_SOURCE = 'src/ui/UiTileRender.cpp'
INTEGER_SOURCE = 'src/ui/CNumberIntegerRender.cpp'
BATTLE_SOURCE = 'src/battle/BattleObjectRenderTail.cpp'
PRIMITIVE_SOURCE = 'src/engine/PrimitiveSubmission.cpp'
SIZE_QUERY_SOURCE = 'src/assets/TextureManagerSizeQuery.cpp'
MT = 'src/engine/Mt19937.cpp'
IMAGE = 'build/ui/DesignNumberRender.dll'
STRICT = ['/O2', '/GL', '/GS-', '/GR', '/EHsc', '/MT', '/fp:strict']
NORMAL = ['/O2', '/GS-', '/GR', '/EHsc', '/MT']
FLOAT_ANGLE_PROFILE = [*NORMAL, '/fp:strict', '/fp:except-']
BUILD_ONCE_PER_IMAGE = True
LEGACY = [p for p in texture.PROFILE if p != '/GL']
PROVIDERS = [(s, texture.PROFILE if cil else LEGACY) for s, _, cil in texture.PROVIDERS] + [
    ('src/engine/RenderModeManager.cpp', texture.PROFILE), ('src/engine/RenderModeSamplers.cpp', texture.PROFILE),
    ('src/engine/RenderPairState.cpp', texture.PROFILE), ('src/engine/RenderStatePolicy.cpp', texture.PROFILE),
    (ANGLE, STRICT), (FLOAT_ANGLE, FLOAT_ANGLE_PROFILE), (TILE_SOURCE, STRICT),
    (SOURCE, STRICT), (INTEGER_SOURCE, NORMAL), (MT, texture.PROFILE),
    # The inlined tile stage no longer calls the public binder. Keep the real
    # battle effect's stage-0 and stage-1 calls in the LTCG context instead.
    (BATTLE_SOURCE, texture.PROFILE), (PRIMITIVE_SOURCE, texture.PROFILE),
    (SIZE_QUERY_SOURCE, texture.PROFILE),
]
BATTLE_INPUTS = {
    'src/audio/DirectSound.hpp', 'src/battle/BackgroundBase.hpp',
    'src/battle/BattleObjectManagerRuntime.hpp', 'src/battle/BattleRenderHelpers.hpp',
    'src/battle/Collision.hpp', 'src/battle/CollisionList.hpp', 'src/battle/D3DXEffectInterface.hpp',
    'src/battle/EffectSprite.hpp', 'src/battle/EventSubobject130.hpp',
    'src/battle/FighterInputSnapshot.hpp', 'src/battle/GameMode.hpp', 'src/battle/PatResourceContracts.hpp',
    'src/platform/BattleThreadHandle.hpp',
}
INPUTS = sorted(({s for s, _ in PROVIDERS} | set(texture.INPUTS) | BATTLE_INPUTS |
                 {'src/engine/RenderModeManager.hpp'}) - {SOURCE})
RENDER = '?render@CDesignNumber@@UAEXXZ'
OFFSET = '?render_offset@CDesignNumber@@UAEXMM@Z'
BOUND = '?render_bound@th123@@YGXPAVCNumber@1@MM@Z'
FLOAT = '?render_floating@th123@@YGXPAVCNumber@1@MMMHHD@Z'
INTEGER = '?render@CNumber@th123@@QAEXHMMHD@Z'
TILE = '?render@CTile@@QAEXMMHH@Z'
BIND = '?bind@TextureManager@@QAEXUDesignTextureHandle@th123@@H@Z'
RENDER_MODE = '?g_render_mode_manager@th123@@3URenderModeManager@1@A'
BATTLE_RENDER = '?render_tail_4666a0@BattleObjectManager@th123@@QAEXXZ'
MATH_CTOR = '??0MathStartup@th123@@QAE@XZ'
MATH_INIT = '??__Eg_math_startup@th123@@YAXXZ'
MATH_OBJECT = '?g_math_startup@th123@@3UMathStartup@1@A'
TABLE = '?g_orientation_cosine_table@th123@@3PAMA'
MT_STATE = '?g_mt19937_state@th123@@3PAIA'
MT_INDEX = '?g_mt19937_index@th123@@3HA'
SINE = '?lookup_orientation_sine_quantized_abs@th123@@YAMM@Z'
COSINE = '?lookup_orientation_cosine_quantized_abs@th123@@YAMM@Z'
ANGLE_BODIES = {SINE: (0x409580, 100, 6), COSINE: (0x4095F0, 94, 5)}
SPEC = {
    'design-number-render': (RENDER, 0x40B280, 55, 1),
    'design-number-render-offset': (OFFSET, 0x40B2C0, 63, 1),
    'number-render-bound-value': (BOUND, 0x4148E0, 95, 2),
    'number-render-fractional': (FLOAT, 0x414A80, 581, 9),
    'tile-render': (TILE, 0x409DF0, 756, 12),
    'orientation-math-startup-ctor': (MATH_CTOR, 0x4097D0, 177, 15),
    'orientation-math-static-init': (MATH_INIT, 0x8551F0, 5, 1),
    'texture-manager-bind': (BIND, 0x405190, 107, 4),
}
CODE = {s: a for s, a, _, _ in SPEC.values()} | {
    INTEGER: 0x414940, texture.LOOKUP: 0x405400,
    **{name: a for name, (a, _, _) in ANGLE_BODIES.items()},
    '_cos': 0x821BA0, '_fabs': 0x821ABD, '_fmod': 0x8214D0, '__ftol2_sse': 0x820230,
}
EXPORTS = (RENDER, OFFSET, TILE, BIND, texture.RELEASE, texture.CLEANUP, BATTLE_RENDER)
LITERALS = texture.LITERALS | {s: {'address': a, 'size': size} for s, a, size in (
    ('__real@3f000000', 0x8677A8, 4), ('__real@41200000', 0x86782C, 4), ('__real@44610000', 0x87154C, 4),
    ('__real@bf800000', 0x87150C, 4), ('__real@4066800000000000', 0x871510, 8),
    ('__real@400921fb54411744', 0x871518, 8), ('__real@4024000000000000', 0x871520, 8),
    ('__real@3ea8f5c3', 0x871558, 4), ('__real@3ff0000000000000', 0x8677C8, 8),
    ('??_C@_06EELLHCJD@v4Arg0?$AA@', 0x85AAE0, 7),
    ('??_C@_06FNKAEDNC@v4Arg1?$AA@', 0x85AAD8, 7),
    ('__real@407e000000000000', 0x8581C0, 8), ('__real@4084000000000000', 0x8579A0, 8),
    ('__real@4f800000', 0x871554, 4),
)}


def unit_contract(name):
    sym, va, size, _ = SPEC[name]
    source = TILE_SOURCE if sym == TILE else SOURCE
    inputs = sorted((set(INPUTS) | {SOURCE}) - {source})
    return {'artifact_kind': 'linked-pe', 'linked_contract': 'number-render-v1', 'source': source,
            'object': IMAGE, 'profile': STRICT, 'inputs': inputs, 'symbol': sym, 'target_address': va,
            'size': size, 'compare_size': size, 'literals': LITERALS}


def verify_units():
    require({n: u for n, u in common.units().items() if u['object'] == IMAGE} ==
            {n: unit_contract(n) for n in SPEC}, 'number render recipe differs')


def object_for(source):
    return Path(IMAGE).with_suffix('.' + Path(source).stem + '.obj')


def artifacts():
    image = common.local(IMAGE)
    return image, image.with_suffix('.map'), *(common.local(str(object_for(s))) for s, _ in PROVIDERS)


def fingerprints():
    paths = {*artifacts(), *(common.local(p) for p in [SOURCE, *INPUTS, 'config/match-units.toml', 'config/target.toml',
             'config/tools.lock.toml', 'scripts/linked_pe.py', 'scripts/compare-coff-function.py', 'scripts/compile-unit.sh',
             'scripts/run-headless-wine.sh', 'scripts/number_render_pe.py', 'scripts/file_loading_pe.py',
             'scripts/texture_manager_lifetime_pe.py'])}
    return {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(paths)}


def build(name):
    require(name in SPEC, 'unreviewed number render owner')
    verify_units()
    tools = texture.tooling()
    image, map_path, *objs = artifacts()
    image.parent.mkdir(parents=True, exist_ok=True)
    receipt = image.with_suffix('.link.json')
    for p in (*artifacts(), receipt):
        p.unlink(missing_ok=True)
    vc = common.ROOT / '.tools/msvc80-sp1'
    win = lambda p: 'Z:' + str(p.resolve()).replace('/', '\\')
    env = os.environ.copy()
    for key in ('CL', '_CL_', 'LINK', '_LINK_', 'INCLUDE', 'LIB', 'LIBPATH', 'TH123_EXTRA_INCLUDE_DIRS',
                'TH123_MSVC8_ROOT', 'TH123_WINEPREFIX', 'WINE'):
        env.pop(key, None)
    env['WINEPATH'] = win(vc / 'bin')
    libs = [vc / p for p in ('lib/libcmt.lib', 'lib/libcpmt.lib', 'lib/oldnames.lib', 'PlatformSDK/Lib/Kernel32.Lib')]
    commands = [['scripts/compile-unit.sh', src, str(obj), *flags]
                for (src, flags), obj in zip(PROVIDERS, objs, strict=True)]
    commands.append(['scripts/run-headless-wine.sh', 'wine', str(vc / 'bin/link.exe'), '/nologo', '/DLL', '/LTCG',
                     '/NODEFAULTLIB', '/OPT:REF', '/OPT:NOICF', '/BASE:0x10000000', '/FIXED:NO',
                     '/MAP:' + win(map_path), '/OUT:' + win(image), *map(win, [*objs[:4], *libs]),
                     '/INCLUDE:' + texture.STORAGE, *map(win, objs[4:]), *('/EXPORT:' + s for s in EXPORTS)])
    logs = [p.with_suffix('.compile.log') for p in objs] + [image.with_suffix('.link.log')]
    for cmd, path in zip(commands, logs, strict=True):
        with path.open('w') as log:
            result = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=120)
        require(result.returncode == 0, 'number render build failed: ' + str(path))
    result = {'schema': 'th123-number-render-v1', 'commands': commands, 'tools': tools, 'sha256': fingerprints(),
              'parsers': {'capstone': capstone.__version__, 'pefile': pefile.__version__}}
    receipt.write_text(json.dumps(result, indent=2) + '\n')
    return result


class Graph(file.Graph):
    def __init__(self, image, map_text, target):
        self.image, self.target = image, target
        self.pe, self.native_pe = pefile.PE(data=image), pefile.PE(data=target)
        require((self.pe.FILE_HEADER.Machine, self.pe.OPTIONAL_HEADER.Magic) == (0x14c, 0x10b), 'not an i386 number image')
        base = self.pe.OPTIONAL_HEADER.ImageBase
        self.syms = common.map_symbols(map_text)
        self.decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.decoder.detail = True
        self.highlow, self.iats = set(), {}
        for block in self.pe.DIRECTORY_ENTRY_BASERELOC:
            for r in block.entries:
                va = base + r.rva
                if r.type:
                    require(r.type == 3 and va not in self.highlow, 'invalid number render PE relocation')
                    self.highlow.add(va)
        exports = {e.name.decode('ascii'): base + e.address for e in self.pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
        require(exports == {n: self.va(n) for n in EXPORTS}, 'wrong number render export set')
        for s in (RENDER, OFFSET, BOUND, FLOAT):
            self.owner(s, SOURCE)
        for s, src in ((INTEGER, INTEGER_SOURCE), (TILE, TILE_SOURCE), (BIND, texture.RELEASE_SOURCE),
                       (texture.LOOKUP, texture.RELEASE_SOURCE), (MATH_CTOR, ANGLE),
                       (BATTLE_RENDER, BATTLE_SOURCE)):
            self.owner(s, src)
        for s in ANGLE_BODIES:
            self.owner(s, FLOAT_ANGLE)
        self.owner(texture.BACKEND, texture.PROVIDERS[0][0], function=False)
        self.owner(texture.STORAGE, texture.SOURCE, function=False)
        self.owner(RENDER_MODE, 'src/engine/RenderModeManager.cpp', function=False)
        for n, lib in (('_cos', 'cos.obj'), ('_fabs', 'fabs.obj'), ('_fmod', '87fmod.obj'),
                       ('__ftol2_sse', 'ftol2.obj')):
            require(self.syms[n]['function'] and self.syms[n]['owner'] == 'libcmt:' + lib, 'wrong number render CRT provider')
        require(self.syms[MATH_INIT]['function'] and self.syms[MATH_INIT]['owner'] == 'module', 'not a compiler initializer')
        self.code, self.roles = CODE, [(texture.BACKEND, self.va(texture.BACKEND), 0x8A0E10, 0x1AC),
            (texture.STORAGE, self.va(texture.STORAGE), 0x89FF08, 1),  # handle manager receiver
            (texture.STORAGE, self.va(texture.STORAGE) + 0x64, 0x89FF6C, 4),  # stage 0 cache
            (RENDER_MODE, self.va(RENDER_MODE) + 4, 0x896B50, 4)]  # real draw device
        self.verify_storage()
        objects = {object_for(s).name for s, _ in PROVIDERS}
        authored = {n for n, v in self.syms.items() if v['owner'] in objects | {'module'} and
                    n.startswith(('??_C@', '__real@', '__xmm@'))}
        require(authored == set(LITERALS), 'unexpected number render literal set')
        for n, entry in LITERALS.items():
            addr, size = entry['address'], entry['size']
            require(self.read(self.va(n), size, True) == self.native(addr, size), 'number render linked literal differs')
            self.roles.append((n, self.va(n), addr, size))
        slots = self.native(0x871124 + 16, 8)
        require(slots == struct.pack('<2I', CODE[OFFSET], CODE[RENDER]), 'native number render virtual slots differ')

    def va(self, symbol):
        return self.syms[symbol]['address']

    def owner(self, name, source, function=True):
        require(self.syms[name]['owner'] == object_for(source).name and self.syms[name]['function'] == function,
                'wrong number render owner: ' + name)

    def verify_storage(self):
        for s, src, native, size in ((TABLE, ANGLE, 0x89C020, 3600 * 4), (MT_STATE, MT, 0x89B660, 624 * 4),
                                     (MATH_OBJECT, ANGLE, 0x8A0049, 1), (MT_INDEX, MT, 0x896B20, 4)):
            self.owner(s, src, function=False)
            linked = self.va(s)
            expected = struct.pack('<I', 625) if s == MT_INDEX else bytes(size)
            for pe, addr in ((self.pe, linked), (self.native_pe, native)):
                rva = addr - pe.OPTIONAL_HEADER.ImageBase
                sec = pe.get_section_by_rva(rva)
                require(sec and sec.Characteristics & 0x80000000 and
                        0 <= rva - sec.VirtualAddress <= sec.Misc_VirtualSize - size, 'math startup storage extent differs')
                offset = rva - sec.VirtualAddress
                data = sec.get_data()[offset:offset + size]
                require(data.ljust(size, b'\0') == expected, 'math startup initial contents differ')
            require(not any(linked - 3 <= a < linked + size for a in self.highlow), 'unexpected math storage relocation')
            self.roles.append((s, linked, native, size))
        lo, hi = (self.va(n) for n in ('___xc_a', '___xc_z'))
        values = (0, self.va(texture.BACKEND_INIT), self.va(texture.START), self.va(MATH_INIT), 0)
        require(hi - lo == 16 and self.read(lo, 20, True) == struct.pack('<5I', *values) and
                {a for a in self.highlow if lo - 3 <= a < hi + 4} == {lo + 4, lo + 8, lo + 12},
                'math startup not registered in the CRT initializer range')
        require(self.native(0x8573A0, 4) == struct.pack('<I', CODE[MATH_INIT]), 'native math initializer pointer differs')

    def verify_body(self, symbol, native, size):
        stub = symbol == MATH_INIT
        start, raw, ins, _ = self.body(symbol, size, cil=False, closed=not stub)
        require(not any(n.startswith(('__ehhandler$' + symbol, '__unwindfunclet$' + symbol)) for n in self.syms),
                'unexpected number body EH')
        target = self.native(native, size)
        if stub:
            ins = list(self.decoder.disasm(raw, start))
            require(len(ins) == 1 and ins[0].bytes[0] == 0xe9 and ins[0].operands[0].imm == self.va(MATH_CTOR),
                    'wrong math initializer tail')
        else:
            common.closed_body(target, native)
        code, sites = self.normalize_instructions(raw, start, native, ins)
        diff = [{'offset': i, 'compiled': a, 'target': b} for i, (a, b) in enumerate(zip(code, target)) if a != b]
        return {'artifact_kind': 'linked-pe', 'result': 'different' if diff else 'exact', 'size': size,
                'compared_size': size, 'matched_compared_bytes': size - len(diff), 'linked_address': start,
                'first_differences': diff[:16], 'relocation_count': len(sites), 'relocations': sites,
                'same_section_relocations': 0, 'external_relocations': len(sites)}


def compare_artifact(name, image, map_text, target):
    graph = Graph(image, map_text, target)
    context = graph.verify_body(INTEGER, CODE[INTEGER], 312)
    require(context['result'] == 'exact' and context['relocation_count'] == 3, 'linked integer render provider differs')
    for symbol, (address, size, count) in ANGLE_BODIES.items():
        checked = graph.verify_body(symbol, address, size)
        require(checked['result'] == 'exact' and checked['relocation_count'] == count,
                'linked float angle provider differs: ' + symbol)
    result = None
    for n, (s, a, size, count) in SPEC.items():
        checked = graph.verify_body(s, a, size)
        require(checked['relocation_count'] == count, 'number render relocation count differs')
        if n == name:
            result = checked
        else:
            require(checked['result'] == 'exact', 'number renderer dependency differs: ' + n)
    require(result is not None, 'unreviewed number render unit')
    return result


def compare_unit(name):
    verify_units()
    image, map_path, *objects = artifacts()
    receipt = json.loads(image.with_suffix('.link.json').read_text())
    require(receipt['schema'] == 'th123-number-render-v1' and receipt['tools'] == texture.tooling()
            and receipt['parsers'] == {'capstone': capstone.__version__, 'pefile': pefile.__version__}
            and receipt['sha256'] == fingerprints(), 'stale/incomplete number render witness')
    coff = common.coff()
    target = coff.verified_target()
    for (_, flags), obj in zip(PROVIDERS, objects, strict=True):
        if '/GL' in flags:
            continue
        data, sections, symbols = coff.coff_object(obj)
        for sym in symbols.values():
            if sym['section'] > 0 and sym['name'].startswith(('??_C@', '__real@', '__xmm@')):
                require(sym['name'] in LITERALS, 'unreviewed number render object literal')
                coff.verify_literal_symbol(target, data, sections, sym, LITERALS[sym['name']]['address'], 0)
    unit = unit_contract(name)
    result = compare_artifact(name, image.read_bytes(), map_path.read_text(), target)
    result.update(unit=name, symbol=unit['symbol'], target_address=f"0x{unit['target_address']:08X}", object=IMAGE)
    return result
