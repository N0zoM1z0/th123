"""Verify private VC8 helpers in the real design-file loader graph."""
import json
import os
from pathlib import Path
import re
import struct
import subprocess

import capstone
import pefile

import linked_pe as common
import number_render_pe as number
import texture_file_pe as bitmap
from linked_pe import require

UNIT = 'design-rectangle-vector-construct'
GAGE_UNIT = 'design-native-gage-initialize'
ASSIGN_UNIT = 'design-texture-vector-assign-count'
CONTRACT = 'design-loader-v1'
BUILD_ONCE_PER_IMAGE = True
IMAGE = Path('build/ui/DesignLoader.dll')
SOURCE = 'src/ui/DesignBaseLoad.cpp'
RECT_SOURCE = 'src/library/DesignRectangleVector.cpp'
ASSIGN_SOURCE = 'src/library/DesignTextureVectorAssign.cpp'
HANDLE_OPS = 'src/library/DesignTextureVectorOperations.cpp'
PROFILE = ['/O2', '/GL', '/GS', '/GR', '/EHsc', '/MT', '/fp:strict']
NORMAL = number.NORMAL
SPRITE = [*NORMAL, '/fp:strict']
CIL = PROFILE[:-1]
COFF = [flag for flag in CIL if flag != '/GL']
LOADER = '?load@CDesignBase@th123@@UAEXPBD@Z'
GAGE = '?initialize_design_gage@th123@@YGXPAVCGage@@HUDesignTextureHandle@1@HH@Z'
SIZE_QUERY = '?get_texture_size@TextureManager@@QAEXIPAI0@Z'
TEXTURE_MANAGER = '?g_texture_manager@@3UTextureManager@@A'
RECT = 'UDesignTextureRectangle@th123@@'
VEC = '?$vector@' + RECT + 'V?$allocator@' + RECT + '@std@@@std@@'
CTOR = '?_Construct_n@' + VEC + 'QAEXIABUDesignTextureRectangle@th123@@@Z'
CATCH = '__catch$' + CTOR + '$0'
HANDLER = '__ehhandler$' + CTOR
XLEN = '?_Xlen@' + VEC + 'KAXXZ'
TIDY = '?_Tidy@' + VEC + 'IAEXXZ'
ALLOC = '??$_Allocate@' + RECT + '@std@@YAPAUDesignTextureRectangle@th123@@IPAU12@@Z'
FILL = ('??$_Uninit_fill_n@PA' + RECT + 'IU12@V?$allocator@' + RECT + '@std@@@std@@'
        'YAXPAUDesignTextureRectangle@th123@@IABU12@AAV?$allocator@UDesignTextureRectangle@th123@@@0@'
        'U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z')
HANDLE = 'UDesignTextureHandle@th123@@'
HANDLE_VEC = '?$vector@' + HANDLE + 'V?$allocator@' + HANDLE + '@std@@@std@@'
HANDLE_ITER = '?$_Vector_iterator@' + HANDLE + 'V?$allocator@' + HANDLE + '@std@@'
ASSIGN = '?_Assign_n@' + HANDLE_VEC + 'IAEXIAB' + HANDLE + '@Z'
ERASE_HANDLES = '?erase@' + HANDLE_VEC + 'QAE?AV' + HANDLE_ITER + '@2@V32@0@Z'
INSERT_HANDLES = '?_Insert_n@' + HANDLE_VEC + 'IAEXV' + HANDLE_ITER + '@2@IAB' + HANDLE + '@Z'
HANDLE_OPS_LITERALS = {'??_C@_0P@GHFPNOJB@bad?5allocation?$AA@': 0x870F7C,
                       '??_C@_0BD@OLBABOEK@vector?$DMT?$DO?5too?5long?$AA@': 0x870F98}
EXPORTS = (*number.EXPORTS, *bitmap.EXPORTS, LOADER, ASSIGN,
           '?load_texture@TextureManager@@QAE?AUDesignTextureHandle@th123@@PBDPAI1@Z',
           SIZE_QUERY)
ADDRESS, SIZE = 0x40C920, 163
CATCH_VA, HANDLER_VA, XDATA_VA = 0x40C9C3, 0x8548C0, 0x88054C
GAGE_VA, GAGE_SIZE, GAGE_CALL = 0x41B390, 360, 0x40BA3B
ASSIGN_VA, ASSIGN_SIZE, ASSIGN_CALL = 0x40C5F0, 105, 0x40B415
ROOTS = {UNIT: (CTOR, ADDRESS, SIZE), GAGE_UNIT: (GAGE, GAGE_VA, GAGE_SIZE),
         ASSIGN_UNIT: (ASSIGN, ASSIGN_VA, ASSIGN_SIZE)}
PROVIDERS = [*number.PROVIDERS, (bitmap.SOURCE, bitmap.file.PROFILE),
             *((s, COFF) for s in bitmap.COFF_SOURCES if s not in {p for p, _ in number.PROVIDERS}),
             (SOURCE, PROFILE), ('src/assets/TextureManagerFileLoad.cpp', CIL),
             ('src/ui/GageRender.cpp', PROFILE),
             ('src/ui/CNumberRuntime.cpp', PROFILE), ('src/ui/SpriteRender.cpp', SPRITE),
             ('src/ui/SpriteTextureOptions.cpp', SPRITE), ('src/battle/SpriteRectangleRender.cpp', SPRITE),
             ('src/ui/DesignObjectColors.cpp', NORMAL), ('src/ui/DesignGageLifetime.cpp', NORMAL),
             ('src/ui/DesignBaseRender.cpp', CIL), ('src/ui/GageDesignRender.cpp', PROFILE),
             ('src/battle/EffectSpriteColors.cpp', NORMAL), ('src/ui/CNumberLifetime.cpp', NORMAL),
             (RECT_SOURCE, COFF), (ASSIGN_SOURCE, CIL), (HANDLE_OPS, COFF)]


def source_inputs():
    seen = set()
    pending = [common.local(s) for s, _ in PROVIDERS]
    while pending:
        path = pending.pop()
        rel = str(path.relative_to(common.ROOT))
        if rel in seen:
            continue
        seen.add(rel)
        for name in re.findall(r'^\s*#\s*include\s+"([^"]+)"', path.read_text(), re.M):
            inc = next((p.resolve() for p in (path.parent / name, common.ROOT / 'src' / name) if p.is_file()), None)
            require(inc is not None and inc.is_relative_to(common.ROOT / 'src'), 'unreviewed include: ' + name)
            pending.append(inc)
    return sorted((seen | set(bitmap.inputs()) | set(number.INPUTS)) - {SOURCE})


def unit_contract(name=UNIT):
    symbol, va, size = ROOTS[name]
    source, profile = (ASSIGN_SOURCE, CIL) if name == ASSIGN_UNIT else (SOURCE, PROFILE)
    inputs = sorted((set(source_inputs()) | {SOURCE}) - {source})
    return {'artifact_kind': 'linked-pe', 'linked_contract': CONTRACT, 'source': source, 'object': str(IMAGE),
            'profile': profile, 'symbol': symbol, 'target_address': va, 'size': size, 'compare_size': size,
            'provider_source_lock': bitmap.LOCK, 'inputs': inputs}


def validate(name):
    units = {n: u for n, u in common.units().items() if u['object'] == str(IMAGE)}
    require(name in ROOTS and units == {n: unit_contract(n) for n in ROOTS}, 'unreviewed design loader recipe')


def layout():
    png, zlib, cached = bitmap.sdk_plan()
    image = common.local(str(IMAGE))
    folder = image.with_suffix('.sdk')
    objs = [(common.local(s), image.with_suffix('.' + Path(s).stem + '.obj'), flags) for s, flags in PROVIDERS]
    sdk = [(s, folder / (s.stem + '.obj')) for s in [*png, *(p for p in zlib if p.suffix == '.c')]]
    require(len({obj for _, obj, _ in objs}) == len(objs), 'duplicate design provider object')
    paths = [image, image.with_suffix('.map'), *(o for _, o, _ in objs), *(o for _, o in sdk), *cached, *zlib,
             *(folder / s for s in ('pnglibconf.h', 'd3dx.def', 'd3dx.lib', 'd3dx-named.lib'))]
    repo_paths = [SOURCE, *source_inputs(), 'config/match-units.toml', 'config/target.toml', 'config/tools.lock.toml',
                  'scripts/linked_pe.py', 'scripts/design_loader_pe.py', 'scripts/number_render_pe.py',
                  'scripts/texture_manager_lifetime_pe.py', 'scripts/texture_file_pe.py', 'scripts/file_loading_pe.py',
                  'scripts/compare-coff-function.py', 'scripts/compile-unit.sh', 'scripts/run-headless-wine.sh']
    return image, folder, objs, sdk, set(paths) | set(map(common.local, repo_paths))


def fingerprints(paths):
    return {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(paths)}


def build(name):
    validate(name)
    target = common.coff().verified_target()
    require(b'1.5.2\0' in target and b'inflate 1.2.3 Copyright 1995-2005 Mark Adler' in target,
            'target PNG/zlib lineage differs')
    tools = bitmap.tool_hashes()
    image, folder, objs, sdk, paths = layout()
    folder.mkdir(parents=True, exist_ok=True)
    vc = common.ROOT / '.tools/msvc80-sp1'
    win = lambda p: 'Z:' + str(p.resolve()).replace('/', '\\')
    env = os.environ.copy()
    for k in ('CL', '_CL_', 'LINK', '_LINK_', 'INCLUDE', 'LIB', 'LIBPATH', 'TH123_EXTRA_INCLUDE_DIRS',
              'TH123_MSVC8_ROOT', 'TH123_WINEPREFIX', 'WINE'):
        env.pop(k, None)
    env['WINEPATH'] = win(vc / 'bin')
    commands = []

    def run(argv, log):
        commands.append(argv)
        with log.open('w') as stream:
            proc = subprocess.run(argv, cwd=common.ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=180)
        require(proc.returncode == 0, 'design loader build failed: ' + str(log))

    def compile(src, obj, flags):
        obj.unlink(missing_ok=True)
        run(['scripts/compile-unit.sh', str(src), str(obj), *flags], obj.with_suffix('.compile.log'))

    map_path, receipt = image.with_suffix('.map'), image.with_suffix('.link.json')
    for p in (image, map_path, receipt):
        p.unlink(missing_ok=True)
    for src, obj, flags in objs:
        compile(src, obj, flags)
    prebuilt = common.ROOT / '.tools/upstream/libpng-1.5.2/scripts/pnglibconf.h.prebuilt'
    (folder / 'pnglibconf.h').write_bytes(prebuilt.read_bytes())
    for src, obj in sdk:
        include = (common.ROOT / '.tools/upstream/zlib-1.2.5-headers' if src.name.startswith('png') else src.parent)
        compile(src, obj, ['/TC', '/O2', '/MT', '/GS-', '/I' + win(folder), '/I' + win(include)])

    definition, archive = folder / 'd3dx.def', folder / 'd3dx.lib'
    definition.write_text('LIBRARY d3dx9_33.dll\nEXPORTS\n D3DXCreateTexture@32\n')
    wine = ['scripts/run-headless-wine.sh', 'wine']
    run([*wine, str(vc / 'bin/lib.exe'), '/nologo', '/machine:x86', '/def:' + win(definition),
         '/out:' + win(archive)], folder / 'lib.log')
    named = folder / 'd3dx-named.lib'
    named.write_bytes(bitmap.import_archive(archive.read_bytes()))
    libraries = [vc / s for s in ('lib/libcmt.lib', 'lib/libcpmt.lib', 'lib/oldnames.lib',
                                 'PlatformSDK/Lib/Kernel32.Lib', 'PlatformSDK/Lib/User32.Lib')]
    run([*wine, str(vc / 'bin/link.exe'), '/nologo', '/DLL', '/LTCG', '/NODEFAULTLIB', '/OPT:REF', '/OPT:NOICF',
         '/BASE:0x10000000', '/FIXED:NO', '/MAP:' + win(map_path), '/OUT:' + win(image),
         *('/EXPORT:' + s for s in EXPORTS), *map(win, [*(o for _, o, _ in objs), *(o for _, o in sdk), named, *libraries])],
        image.with_suffix('.link.log'))
    result = {'schema': CONTRACT, 'commands': commands, 'tools': tools, 'sha256': fingerprints(paths),
              'parsers': {'capstone': capstone.__version__, 'pefile': pefile.__version__}}
    receipt.write_text(json.dumps(result, indent=2) + '\n')
    return result


def u32(data, offset=0):
    return struct.unpack_from('<I', data, offset)[0]


def owner(source):
    return IMAGE.stem + '.' + Path(source).stem + '.obj'


class Graph:
    def __init__(self, image, map_text, target):
        self.pe = pefile.PE(data=image)
        require((self.pe.FILE_HEADER.Machine, self.pe.OPTIONAL_HEADER.Magic) == (0x14c, 0x10b), 'not an i386 PE')
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.relocs = set()
        for block in self.pe.DIRECTORY_ENTRY_BASERELOC:
            for entry in block.entries:
                if entry.type:
                    require(entry.type == 3, 'unsupported design PE relocation')
                    addr = self.base + entry.rva
                    require(addr not in self.relocs, 'duplicate design PE relocation')
                    self.relocs.add(addr)
        self.syms = common.map_symbols(map_text)
        exports = {e.name.decode('ascii'): self.base + e.address for e in self.pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
        require(set(exports) == set(EXPORTS), 'design export set differs')
        require(all(exports[n] == self.syms[n]['address'] for n in EXPORTS), 'design MAP/export disagreement')
        self.target = target
        self.coff = common.coff()
        self.decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.decoder.detail = True

    def symbol(self, name, provider, function=True):
        v = self.syms[name]
        require((v['owner'], v['function']) == (provider, function), 'wrong design provider: ' + name)
        return v['address']

    def read(self, addr, size, code=True):
        if code:
            sec = self.pe.get_section_by_rva(addr - self.base)
            require(sec is not None and sec.Characteristics & 0x20000000 and not sec.Characteristics & 0x80000000
                    and sec.contains_rva(addr + size - 1 - self.base), 'invalid design code span')
        return common.pe_bytes(self.pe, addr, size, readonly=not code)

    def native(self, addr, size):
        return self.coff.target_bytes(self.target, addr, size)

    def compare(self, addr, native_addr, size, absolute=None, relative=None, *, code=True):
        actual = bytearray(self.read(addr, size, code))
        expected = self.native(native_addr, size)
        absolute, relative = absolute or {}, relative or {}
        require({r - addr for r in self.relocs if addr <= r < addr + size} == set(absolute),
                f'{native_addr:x}: design relocation set differs')
        if code:
            ins = list(self.decoder.disasm(actual, addr))
            require(sum(i.size for i in ins) == size, 'incomplete design owner disassembly')
            sites = {i.address - addr + 1 for i in ins if i.size == 5 and i.bytes[0] in (0xe8, 0xe9)}
            require(sites == set(relative), f'{native_addr:x}: unexplained direct call or jump')
        for i, (linked, native) in absolute.items():
            require(u32(actual, i) == linked and u32(expected, i) == native, f'{native_addr+i:x}: absolute binding differs')
            struct.pack_into('<I', actual, i, native)
        for i, (linked, native) in relative.items():
            require(addr+i+4+struct.unpack_from('<i', actual, i)[0] == linked
                    and native_addr+i+4+struct.unpack_from('<i', expected, i)[0] == native,
                    f'{native_addr+i:x}: relative binding differs')
            struct.pack_into('<i', actual, i, native-(native_addr+i+4))
        require(actual == expected, f'{native_addr:x}: design byte mismatch')

    def loader_call(self, callee, native_callee, site):
        loader = self.symbol(LOADER, owner(SOURCE))
        end = min(v['address'] for v in self.syms.values() if v['function'] and v['address'] > loader)
        calls = []
        # The loader is caller context. Do not mistake its switch data for code.
        for ins in self.decoder.disasm(self.read(loader, end-loader), loader):
            if ins.mnemonic == 'ret':
                require(ins.bytes == b'\xc2\x04\0', 'wrong design loader epilogue')
                break
            if ins.size == 5 and ins.bytes[0] == 0xe8 and ins.operands[0].imm == callee:
                calls.append(ins.address)
        else:
            raise ValueError('missing design loader epilogue')
        require(len(calls) == 1 and self.native(site, 5) == b'\xe8' + struct.pack('<i', native_callee-site-5)
                and self.native(0x857A40, 4) == struct.pack('<I', 0x40B310), 'design caller or vtable binding differs')
        return calls[0]

    def gage(self):
        cil = 'module'
        start = self.symbol(GAGE, cil)
        end = min(v['address'] for v in self.syms.values() if v['function'] and v['address'] > start)
        gap = end - start - GAGE_SIZE
        require(0 <= gap <= 15 and (not gap or self.read(start+GAGE_SIZE, gap) == b'\xcc'*gap)
                and self.native(GAGE_VA+GAGE_SIZE, 8) == b'\xcc'*8, 'unexpected gauge initializer extent')
        uint_to_float = self.symbol('__real@4f800000', cil, False)
        half = self.symbol('__real@3f000000', cil, False)
        for linked, native in ((uint_to_float, 0x871554), (half, 0x8677A8)):
            require(self.read(linked, 4, False) == self.native(native, 4), 'gauge initializer literal differs')
        manager = self.symbol(TEXTURE_MANAGER, owner('src/assets/TextureManagerLifetime.cpp'), False)
        absolute = {0x24: (manager, 0x89FF08), 0x134: (half, 0x8677A8)}
        absolute.update({off: (uint_to_float, 0x871554) for off in (0x56, 0x79, 0x99, 0xBC, 0xDF, 0x10C)})
        query = self.symbol(SIZE_QUERY, owner('src/assets/TextureManagerSizeQuery.cpp'))
        self.compare(start, GAGE_VA, GAGE_SIZE, absolute, {0x3A: (query, 0x405200)})
        caller = self.loader_call(start, GAGE_VA, GAGE_CALL)
        return {'result': 'exact', 'compared_size': GAGE_SIZE, 'matched_compared_bytes': GAGE_SIZE,
                'relocation_count': 9, 'same_section_relocations': 0, 'external_relocations': 9,
                'linked_caller': hex(caller), 'native_caller': hex(GAGE_CALL), 'literal_count': 2}

    def assign_texture_handles(self):
        start = self.symbol(ASSIGN, owner(ASSIGN_SOURCE))
        end = min(v['address'] for v in self.syms.values() if v['function'] and v['address'] > start)
        gap = end - start - ASSIGN_SIZE
        require(0 <= gap <= 15 and (not gap or self.read(start+ASSIGN_SIZE, gap) == b'\xcc'*gap)
                and self.native(ASSIGN_VA+ASSIGN_SIZE, 7) == b'\xcc'*7, 'unexpected texture assign extent')
        require(not any(n.startswith(('__ehhandler$'+ASSIGN, '__unwindfunclet$'+ASSIGN)) for n in self.syms),
                'unexpected texture assign unwind')
        invalid = self.symbol('__invalid_parameter_noinfo', 'libcmt:invarg.obj')
        erase = self.symbol(ERASE_HANDLES, owner('src/ui/DesignBaseCleanup.cpp'))
        fill = self.symbol(INSERT_HANDLES, owner(HANDLE_OPS))
        self.compare(erase, 0x40C580, 99, relative={0x14: (invalid, 0x81FF70)})
        rels = {off: (invalid, 0x81FF70) for off in (0x20, 0x2D, 0x4A)}
        rels.update({0x3D: (erase, 0x40C580), 0x5C: (fill, 0x40CB60)})
        self.compare(start, ASSIGN_VA, ASSIGN_SIZE, relative=rels)
        caller = self.loader_call(start, ASSIGN_VA, ASSIGN_CALL)
        return {'result': 'exact', 'compared_size': ASSIGN_SIZE, 'matched_compared_bytes': ASSIGN_SIZE,
                'relocation_count': len(rels), 'same_section_relocations': 0, 'external_relocations': len(rels),
                'linked_caller': hex(caller), 'native_caller': hex(ASSIGN_CALL)}

    def rectangle(self):
        caller_owner = owner(SOURCE)
        provider = owner(RECT_SOURCE)
        ctor = self.symbol(CTOR, caller_owner)
        catch = self.symbol(CATCH, 'module')
        handler = self.symbol(HANDLER, 'module')
        meta = u32(self.read(handler+18, 4))
        uw = u32(self.read(meta+8, 4, False))
        tr = u32(self.read(meta+16, 4, False))
        hc = u32(self.read(tr+16, 4, False))
        require((catch-ctor, tr-uw, hc-uw, meta-uw) == (SIZE, 32, 16, 52), 'design extent or EH layout differs')
        following = min(v['address'] for v in self.syms.values() if v['function'] and v['address'] > catch)
        gap = following - catch - 18
        require(0 <= gap <= 15 and (not gap or self.read(catch+18, gap) == b'\xcc'*gap),
                'unexpected code after design catch trap')
        self.compare(ctor, ADDRESS, SIZE,
                     {6: (handler, HANDLER_VA), 0x18: (self.symbol('___security_cookie', 'libcmt:gs_cookie.obj', False), 0x8943B8)},
                     {0x49: (self.symbol(XLEN, caller_owner), 0x413E90),
                      0x50: (self.symbol(ALLOC, provider), 0x40CFB0), 0x83: (self.symbol(FILL, provider), 0x40D080)})
        self.compare(catch, CATCH_VA, 18, relative={4: (self.symbol(TIDY, provider), 0x40C550),
                     13: (self.symbol('__CxxThrowException@8', 'libcmt:throw.obj'), 0x81FF80)})
        self.compare(handler, HANDLER_VA, 27, {18: (meta, 0x880580)},
                     {13: (self.symbol('@__security_check_cookie@4', 'libcmt:secchk.obj'), 0x81FB35),
                      23: (self.symbol('___CxxFrameHandler3', 'libcmt:trnsctrl.obj'), 0x81F7F7)})
        self.compare(uw, XDATA_VA, 88,
                     {28: (catch, CATCH_VA), 48: (hc, 0x88055C), 60: (uw, XDATA_VA), 68: (tr, 0x88056C)}, code=False)

        caller = self.loader_call(ctor, ADDRESS, 0x40B3F3)
        return {'result': 'exact', 'matched_compared_bytes': SIZE, 'compared_size': SIZE, 'relocation_count': 5,
                'same_section_relocations': 0, 'external_relocations': 5, 'eh_code_bytes': 45,
                'eh_data_bytes': 88, 'eh_relocations': 9, 'linked_caller': hex(caller), 'native_caller': '0x40b3f3'}


def compare_artifact(image, map_text, target, name=UNIT):
    graph = Graph(image, map_text, target)
    return {UNIT: graph.rectangle, GAGE_UNIT: graph.gage,
            ASSIGN_UNIT: graph.assign_texture_handles}[name]()


def compare_unit(name):
    validate(name)
    image, _, _, _, paths = layout()
    receipt = json.loads(image.with_suffix('.link.json').read_text())
    require(receipt['schema'] == CONTRACT and receipt['tools'] == bitmap.tool_hashes()
            and receipt['sha256'] == fingerprints(paths)
            and receipt['parsers'] == {'capstone': capstone.__version__, 'pefile': pefile.__version__},
            'stale design loader receipt')
    coff = common.coff()
    target = coff.verified_target()
    if name == ASSIGN_UNIT:
        data, sections, symbols = coff.coff_object(image.with_suffix('.' + Path(HANDLE_OPS).stem + '.obj'))
        literals = [s for s in symbols.values() if s['section'] > 0 and
                    s['name'].startswith(('??_C@', '__real@', '__xmm@'))]
        require({s['name'] for s in literals} == set(HANDLE_OPS_LITERALS), 'unexpected texture vector literals')
        for symbol in literals:
            coff.verify_literal_symbol(target, data, sections, symbol, HANDLE_OPS_LITERALS[symbol['name']], 0)
    return compare_artifact(image.read_bytes(), image.with_suffix('.map').read_text(), target, name)
