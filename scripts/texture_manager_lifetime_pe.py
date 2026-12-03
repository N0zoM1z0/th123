"""Static VC8 witness for construction and destruction of the texture manager."""
import json
import os
from pathlib import Path
import struct
import subprocess

import capstone
import pefile

import file_loading_pe as file
import linked_pe as common
from linked_pe import require

SOURCE = 'src/assets/TextureManagerLifetime.cpp'
DESTRUCTOR = 'src/assets/TextureManagerDestructor.cpp'
RELEASE_SOURCE = 'src/assets/TextureManagerRelease.cpp'
CLEANUP_SOURCE = 'src/ui/DesignBaseCleanup.cpp'
LOCK = 'config/texture-query-inputs.json'
PROVIDERS = [
    ('src/engine/D3DBackendLifetime.cpp', '.backend.ltcg.obj', True),
    ('src/engine/CriticalSectionWrapper.cpp', '.lock.ltcg.obj', True),
    ('src/engine/D3DBackendShutdown.cpp', '.shutdown.obj', False),
    ('src/library/TextureHandleList.cpp', '.list-grow.obj', False),
    ('src/library/TextureGenerationVector.cpp', '.vector.obj', False),
    ('src/library/ResourceHandleList.cpp', '.list.obj', False),
    (SOURCE, '.ltcg.obj', True),
    (DESTRUCTOR, '.destructor.ltcg.obj', True),
    (RELEASE_SOURCE, '.release.ltcg.obj', True),
    (CLEANUP_SOURCE, '.cleanup.ltcg.obj', True),
    ('src/assets/TextureHandleLock.cpp', '.guard.ltcg.obj', True),
]
INPUTS = sorted([LOCK, *(s for s, _, _ in PROVIDERS if s != SOURCE),
                 'src/assets/TextureHandleLock.hpp', 'src/assets/TextureManagerLifetime.hpp', 'src/assets/ResourceHandleManager.hpp',
                 'src/engine/CriticalSectionWrapper.hpp', 'src/engine/D3DBackend.hpp',
                 'src/engine/D3DTextureQuery.hpp', 'src/engine/TextureHandleValue.hpp',
                 'src/engine/Sprite.hpp', 'src/engine/ColorInterface.hpp', 'src/ui/DesignBaseLifetime.hpp',
                 'src/ui/DesignObjects.hpp', 'src/ui/Gage.hpp', 'src/ui/CNumberRuntime.hpp',
                 'src/ui/UiPrimitives.hpp', 'src/ui/Tile.hpp'])
IMAGE = 'build/assets/TextureManagerLifetime.dll'
PROFILE = ['/O2', '/GL', '/GS', '/GR', '/EHsc', '/MT']
HANDLE = '?$CHandleManager@PAUIDirect3DTexture9@@@@'
CTOR = '??0' + HANDLE + 'QAE@XZ'
DTOR = '??1' + HANDLE + 'UAE@XZ'
DELETE = '??_G' + HANDLE + 'UAEPAXI@Z'
STORAGE = '?g_texture_manager@@3UTextureManager@@A'
START = '??__Eg_texture_manager@@YAXXZ'
EXIT = '??__Fg_texture_manager@@YAXXZ'
DEQUE = '?$deque@PAUIDirect3DTexture9@@V?$allocator@PAUIDirect3DTexture9@@@std@@@std@@'
DEQUE_DTOR = '??1' + DEQUE + 'QAE@XZ'
DEQUE_TIDY = '?_Tidy@' + DEQUE + 'IAEXXZ'
SLOTS_DTOR = '??1?$vector@PAPAUIDirect3DTexture9@@V?$allocator@PAPAUIDirect3DTexture9@@@std@@@std@@QAE@XZ'
GEN_DTOR = '??1?$vector@IV?$allocator@I@std@@@std@@QAE@XZ'
BUY_NODE = '?_Buynode@?$list@IV?$allocator@I@std@@@std@@IAEPAU_Node@?$_List_nod@IV?$allocator@I@std@@@2@XZ'
LIST_TIDY = '?_Tidy@?$list@IV?$allocator@I@std@@@std@@IAEXXZ'
LOCK_DELETE = '??_GCCriticalSection@@UAEPAXI@Z'
ALLOCATE = '??2@YAPAXI@Z'
DEALLOCATE = '??3@YAXPAX@Z'
COOKIE_CHECK = '@__security_check_cookie@4'
FRAME_HANDLER = '___CxxFrameHandler3'
INFO_HANDLER = '__ehhandler$' + CTOR
RELEASE = '?release@TextureManager@@QAEEUDesignTextureHandle@th123@@@Z'
CLEANUP = '?virtual_cleanup@CDesignBase@th123@@UAEXXZ'
LOOKUP = '?lookup@' + HANDLE + 'QAEPAPAUIDirect3DTexture9@@I@Z'
RECYCLE = '?recycle@' + HANDLE + 'QAEXUResourceHandleToken@th123@@@Z'
LIST_NODE = '?_Buynode@?$list@IV?$allocator@I@std@@@std@@IAEPAU_Node@?$_List_nod@IV?$allocator@I@std@@@2@PAU342@0ABI@Z'
LIST_GROW = '?_Incsize@?$list@IV?$allocator@I@std@@@std@@IAEXI@Z'
XRAN = '?_Xran@?$vector@UDesignTextureHandle@th123@@V?$allocator@UDesignTextureHandle@th123@@@std@@@std@@KAXXZ'
BACKEND = '?g_d3d_backend@th123@@3UD3DBackend@1@A'
BACKEND_INIT = '??__Eg_d3d_backend@th123@@YAXXZ'
INVALID = '__invalid_parameter_noinfo'
LITERAL = '??_C@_0P@GHFPNOJB@bad?5allocation?$AA@'
LITERALS = {LITERAL: {'address': 0x870F7C, 'size': 15},
            '??_C@_0BM@NMJKDPPO@invalid?5vector?$DMT?$DO?5subscript?$AA@': {'address': 0x870FAC, 'size': 28},
            '??_C@_0BB@MOGOBHAF@list?$DMT?$DO?5too?5long?$AA@': {'address': 0x870FC8, 'size': 17}}
SPEC = {
    'texture-handle-manager-ctor': (CTOR, 0x4052A0, 193),
    'texture-handle-manager-dtor': (DTOR, 0x405370, 98),
    'texture-handle-manager-deleting-dtor': (DELETE, 0x4053E0, 30),
    'texture-manager-static-init': (START, 0x855180, 59),
    'texture-manager-static-exit': (EXIT, 0x8559A0, 10),
    'texture-resource-deque-dtor': (DEQUE_DTOR, 0x4021C0, 5),
    'texture-resource-deque-tidy': (DEQUE_TIDY, 0x402470, 102),
    'texture-slot-vector-dtor': (SLOTS_DTOR, 0x4021D0, 38),
    'texture-manager-release': (RELEASE, 0x405110, 115),
    'design-base-virtual-cleanup': (CLEANUP, 0x40BE50, 310),
}
# Rechecked as part of this graph, but already credited or folded elsewhere.
CONTEXT = {GEN_DTOR: (0x40C550, 42), BUY_NODE: (0x412C80, 26), LIST_TIDY: (0x402420, 72),
           LOCK_DELETE: (0x40AEE0, 41), RECYCLE: (0x402810, 167), LIST_NODE: (0x415530, 51)}
CODE = {s: a for s, a, _ in SPEC.values()} | {s: a for s, (a, _) in CONTEXT.items()} | {
    '_atexit': 0x820DAF, ALLOCATE: 0x81FBDC, DEALLOCATE: 0x81F6FA,
    COOKIE_CHECK: 0x81FB35, FRAME_HANDLER: 0x81F7F7, INVALID: 0x81FF70,
    LOOKUP: 0x405400, XRAN: 0x40C660, LIST_GROW: 0x4029D0,
}
CRT_OWNERS = {'_atexit': 'onexit.obj', ALLOCATE: 'new.obj', DEALLOCATE: 'delete.obj', INVALID: 'invarg.obj',
              COOKIE_CHECK: 'secchk.obj', FRAME_HANDLER: 'trnsctrl.obj', '___security_cookie': 'gs_cookie.obj'}
IMPORTS = {b'InitializeCriticalSection': 0x857114, b'DeleteCriticalSection': 0x857120,
           b'EnterCriticalSection': 0x85711C, b'LeaveCriticalSection': 0x857118}
TABLES = ((HANDLE, '.?AV' + HANDLE, 0x87100C, 0x878010, 0x896D04, DELETE),
          ('CCriticalSection@@', '.?AVCCriticalSection@@', 0x871078, 0x8780E8, 0x896D88, LOCK_DELETE))


def unit_contract(name):
    sym, va, size = SPEC[name]
    return {'artifact_kind': 'linked-pe', 'linked_contract': 'texture-manager-lifetime-v1',
            'source': SOURCE, 'object': IMAGE, 'profile': PROFILE, 'inputs': INPUTS,
            'symbol': sym, 'target_address': va, 'size': size, 'compare_size': size, 'literals': LITERALS}


def verify_units():
    require({n: u for n, u in common.units().items() if u['object'] == IMAGE} ==
            {n: unit_contract(n) for n in SPEC}, 'texture manager lifetime recipe differs')


def artifacts():
    image = common.local(IMAGE)
    return (image, image.with_suffix('.map'), *(image.with_suffix(ext) for _, ext, _ in PROVIDERS))


def tooling():
    contract = json.loads(common.local(LOCK).read_text())
    runtime = contract['cpp_runtime']
    path = common.ROOT / '.tools/msvc80-sp1/lib/libcpmt.lib'
    require(contract['schema'] == 'th123-texture-query-inputs-v1' and runtime['path'] == 'lib/libcpmt.lib' and
            path.stat().st_size == runtime['size'] and common.sha(path) == runtime['sha256'],
            'texture manager C++ runtime provenance differs')
    return {**common.tool_inputs(), str(path.relative_to(common.ROOT)): common.sha(path)}


def fingerprints():
    paths = {*artifacts(), *(common.local(p) for p in [SOURCE, *INPUTS,
             'scripts/texture_manager_lifetime_pe.py', 'scripts/linked_pe.py', 'scripts/file_loading_pe.py',
             'scripts/compile-unit.sh', 'scripts/run-headless-wine.sh', 'scripts/compare-coff-function.py',
             'config/target.toml', 'config/tools.lock.toml', 'config/match-units.toml'])}
    return {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(paths)}


def build(name):
    require(name in SPEC, 'unreviewed texture manager owner')
    verify_units()
    tools = tooling()
    image, map_path, *objects = artifacts()
    receipt = image.with_suffix('.link.json')
    image.parent.mkdir(parents=True, exist_ok=True)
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
    ordinary = [p for p in PROFILE if p != '/GL']
    commands = [['scripts/compile-unit.sh', src, str(obj), *(PROFILE if cil else ordinary)]
                for (src, _, cil), obj in zip(PROVIDERS, objects, strict=True)]
    commands.append(['scripts/run-headless-wine.sh', 'wine', str(vc / 'bin/link.exe'), '/nologo', '/DLL', '/LTCG',
                     '/NODEFAULTLIB', '/OPT:REF', '/OPT:NOICF', '/BASE:0x10000000', '/FIXED:NO',
                     '/MAP:' + win(map_path), '/OUT:' + win(image), *map(win, [*objects[:4], *libs]),
                     '/INCLUDE:' + STORAGE, *map(win, objects[4:]), '/EXPORT:' + CLEANUP, '/EXPORT:' + RELEASE])
    logs = [p.with_suffix('.compile.log') for p in objects] + [image.with_suffix('.link.log')]
    for cmd, path in zip(commands, logs, strict=True):
        with path.open('w') as log:
            result = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=120)
        require(result.returncode == 0, 'texture manager lifetime build failed: ' + str(path))
    result = {'schema': 'th123-texture-manager-lifetime-v2', 'commands': commands, 'tools': tools,
              'parsers': {'capstone': capstone.__version__, 'pefile': pefile.__version__}, 'sha256': fingerprints()}
    receipt.write_text(json.dumps(result, indent=2) + '\n')
    return result


class Graph(file.Graph):
    def __init__(self, image, map_text, target):
        self.image, self.target = image, target
        self.pe, self.native_pe = pefile.PE(data=image), pefile.PE(data=target)
        require((self.pe.FILE_HEADER.Machine, self.pe.OPTIONAL_HEADER.Magic) == (0x14c, 0x10b),
                'not an i386 lifetime witness')
        base = self.pe.OPTIONAL_HEADER.ImageBase
        self.syms = common.map_symbols(map_text)
        exports = {e.name.decode('ascii'): base + e.address for e in self.pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
        require(exports == {n: self.va(n) for n in (RELEASE, CLEANUP)}, 'wrong release/cleanup export bindings')
        self.decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.decoder.detail = True
        self.highlow = set()
        for block in self.pe.DIRECTORY_ENTRY_BASERELOC:
            for entry in block.entries:
                va = base + entry.rva
                if entry.type:
                    require(entry.type == 3 and va not in self.highlow, 'invalid lifetime PE relocation')
                    self.highlow.add(va)
        self.code = CODE
        self.eh = {}
        self.iats = {v: IMPORTS[k] for k, v in self.imports(self.pe).items()}
        require(len(self.iats) == len(IMPORTS) and self.imports(self.native_pe) == IMPORTS,
                'missing or wrong native critical-section imports')
        objects = {ext: Path(IMAGE).with_suffix(ext).name for _, ext, _ in PROVIDERS}
        main, dtor, release, cleanup = (objects[s] for s in ('.ltcg.obj', '.destructor.ltcg.obj',
                                                            '.release.ltcg.obj', '.cleanup.ltcg.obj'))
        self.owners = {s: main for s, _, _ in SPEC.values()} | {s: main for s in CONTEXT} | {
            START: 'module', EXIT: 'module', DTOR: dtor, GEN_DTOR: dtor, INFO_HANDLER: 'module',
            RELEASE: release, LOOKUP: release, RECYCLE: release, LIST_NODE: release, LIST_GROW: release,
            CLEANUP: cleanup, XRAN: cleanup,
        }
        for n, owner in CRT_OWNERS.items():
            require(self.syms[n]['owner'] == 'libcmt:' + owner, 'unexpected lifetime CRT owner: ' + n)
        require(self.syms[STORAGE]['owner'] == main and not self.syms[STORAGE]['function'], 'no authored texture storage')
        require(self.syms[BACKEND]['owner'] == objects['.backend.ltcg.obj'] and not self.syms[BACKEND]['function'],
                'no authored Direct3D backend storage')
        for n in (LOOKUP, XRAN, LIST_GROW):
            require(self.syms[n]['function'] and self.syms[n]['owner'] == self.owners[n],
                    'unexpected native provider identity: ' + n)
        self.roles = [(n, self.va(n), a, size) for n, a, size in [
            (STORAGE, 0x89FF08, 0x84), (BACKEND, 0x8A0E10, 0x1AC), ('___security_cookie', 0x8943B8, 4),
            (INFO_HANDLER, 0x8549F1, 1), (EXIT, 0x8559A0, 1),
            *(('??_7' + c + '6B@', v, 4) for c, _, v, _, _, _ in TABLES)]]
        authored = {n for n, v in self.syms.items() if v['owner'] in objects.values()
                    and n.startswith(('??_C@', '__real@', '__xmm@'))}
        require(authored == set(LITERALS), 'unexpected lifetime literal set')
        for n, literal in LITERALS.items():
            a, size = literal['address'], literal['size']
            require(self.read(self.va(n), size, True) == self.native(a, size), 'lifetime linked literal differs')
        self.verify_storage()
        self.verify_tables()
        require(self.native(0x857A44, 4) == struct.pack('<I', CODE[CLEANUP]), 'native design cleanup vtable slot differs')
        self.verify_eh()

    @staticmethod
    def imports(pe):
        hits = [(entry.name, entry.address) for desc in pe.DIRECTORY_ENTRY_IMPORT if desc.dll.lower() == b'kernel32.dll'
                for entry in desc.imports if entry.name in IMPORTS]
        require(len({n for n, _ in hits}) == len(hits), 'duplicate critical-section import')
        return dict(hits)

    def va(self, symbol):
        return self.syms[symbol]['address']

    def relocs(self, va, size):
        return {a for a in self.highlow if va - 3 <= a < va + size}

    def verify_storage(self):
        a = self.va(STORAGE)
        for pe, va in ((self.pe, a), (self.native_pe, 0x89FF08)):
            rva = va - pe.OPTIONAL_HEADER.ImageBase
            sec = pe.get_section_by_rva(rva)
            offset = rva - sec.VirtualAddress
            require(sec.Characteristics & 0x80000000 and 0 <= offset <= sec.Misc_VirtualSize - 0x84,
                    'texture manager storage leaves writable section')
            require(not any(sec.get_data()[offset:offset + 0x84]), 'texture manager has nonzero pre-initialization data')
        require(not self.relocs(a, 0x84), 'texture manager storage contains a static relocation')
        first, last = self.va('___xc_a'), self.va('___xc_z')
        require(last - first == 12 and self.read(first, 16, True) ==
                struct.pack('<4I', 0, self.va(BACKEND_INIT), self.va(START), 0)
                and self.relocs(first, 16) == {first + 4, first + 8},
                'texture startup not registered in CRT initializer range')
        require(self.native(0x857394, 4) == struct.pack('<I', CODE[START]), 'native CRT initializer pointer differs')

    def record(self, a, native, size, fields, readonly=True):
        data = bytearray(self.read(a, size, readonly))
        require(self.relocs(a, size) == {a + off for off in fields}, 'lifetime metadata relocation coverage differs')
        for off, (linked, target) in fields.items():
            require(struct.unpack_from('<I', data, off)[0] == linked, 'wrong lifetime metadata target')
            struct.pack_into('<I', data, off, target)
        require(data == self.native(native, size), 'lifetime metadata bytes differ')

    def verify_tables(self):
        for kind, tag, vtable, locator, desc, deleting in TABLES:
            table = self.va('??_7' + kind + '6B@')
            loc = self.va('??_R4' + kind + '6B@')
            cls = self.va('??_R3' + kind + '8')
            bases = self.va('??_R2' + kind + '8')
            base = self.va('??_R1A@?0A@EA@' + kind + '8')
            td = self.va('??_R0' + tag[1:] + '@8')
            self.record(table - 4, vtable - 4, 8, {0: (loc, locator), 4: (self.va(deleting), CODE[deleting])})
            self.record(loc, locator, 20, {12: (td, desc), 16: (cls, locator + 20)})
            self.record(cls, locator + 20, 16, {12: (bases, locator + 36)})
            self.record(bases, locator + 36, 8, {0: (base, locator + 44)})
            self.record(base, locator + 44, 24, {0: (td, desc)})
            self.record(td, desc, 9 + len(tag), {0: (self.va('??_7type_info@@6B@'), 0x867894)}, readonly=False)

    def checked_body(self, symbol, size):
        require(self.syms[symbol]['owner'] == self.owners[symbol], 'unexpected lifetime code owner: ' + symbol)
        return self.body(symbol, size, cil=False, closed=False)[:2]

    def instructions(self, raw, start, tail=None):
        if tail is None:
            return common.closed_body(raw, start)
        ins = list(self.decoder.disasm(raw, start))
        require(sum(i.size for i in ins) == len(raw) and ins[-1].mnemonic == 'jmp' and ins[-1].size == 5 and
                ins[-1].operands[0].type == capstone.x86.X86_OP_IMM and ins[-1].operands[0].imm == tail and
                not any(i.group(capstone.CS_GRP_JUMP) or i.group(capstone.CS_GRP_RET) or i.group(capstone.CS_GRP_INT)
                        for i in ins[:-1]), 'wrong lifetime external tail')
        return ins

    def verify_eh(self):
        handler, raw = self.checked_body(INFO_HANDLER, 27)
        info = struct.unpack_from('<I', raw, 18)[0]
        native_handler, native_info, native_unwind = 0x8549F1, 0x880698, 0x880680
        self.roles.append(('constructor FuncInfo', info, native_info, 36))
        got, relocations = self.normalize_instructions(raw, handler, native_handler,
                                                       self.instructions(raw, handler, self.va(FRAME_HANDLER)))
        require(got == self.native(native_handler, 27) and len(relocations) == 3, 'texture constructor EH handler differs')
        self.record(info, native_info, 36, {8: (info - 24, native_unwind)})
        unwind = {}
        for idx, provider in enumerate((DEQUE_DTOR, SLOTS_DTOR, GEN_DTOR)):
            funclet = '__unwindfunclet$' + CTOR + '$' + str(idx)
            a, native = self.va(funclet), 0x8549D0 + idx * 11
            require(self.syms[funclet]['owner'] == 'module' and a == handler - (3 - idx) * 11,
                    'texture constructor funclet placement differs')
            raw = self.read(a, 11)
            got, sites = self.normalize_instructions(raw, a, native, self.instructions(raw, a, self.va(provider)))
            require(got == self.native(native, 11) and len(sites) == 1, 'texture constructor cleanup differs')
            unwind[8 * idx + 4] = (a, native)
        self.record(info - 24, native_unwind, 24, unwind)
        self.eh = {'size': 120, 'relocation_count': 10}

    def cleanup_instructions(self, raw, start, throw):
        ins = list(self.decoder.disasm(raw, start))
        require(sum(i.size for i in ins) == 310 and ins[-1].bytes == b'\xc3', 'incomplete design cleanup owner')
        tail = start + 0xe5
        indexed = {i.address: i for i in ins}
        jump = indexed.get(tail)
        require(jump is not None and jump.bytes[0] == 0xe9 and jump.operands[0].imm == throw,
                'wrong design cleanup range-error tail')
        seen, pending = set(), [start]
        while pending:
            addr = pending.pop()
            if addr in seen:
                continue
            require(addr in indexed, 'design cleanup control flow escapes its owner')
            seen.add(addr)
            i = indexed[addr]
            if addr == tail or i.mnemonic == 'ret':
                continue
            require(not i.group(capstone.CS_GRP_INT) and i.mnemonic not in {'hlt', 'ud2'}, 'trap in cleanup owner')
            if i.group(capstone.CS_GRP_JUMP):
                require(i.operands[0].type == capstone.x86.X86_OP_IMM, 'indirect design cleanup jump')
                pending.append(i.operands[0].imm)
                if i.mnemonic == 'jmp':
                    continue
            pending.append(addr + i.size)
        require(seen == set(indexed), 'unaccounted bytes in design cleanup owner')
        return ins

    def verify_body(self, symbol, native, size):
        tail = {EXIT: DTOR, DEQUE_DTOR: DEQUE_TIDY}.get(symbol)
        a, raw = self.checked_body(symbol, size)
        require(symbol == CTOR or not any(n.startswith('__ehhandler$' + symbol) for n in self.syms),
                'unexpected lifetime owner EH')
        target = self.native(native, size)
        if symbol == CLEANUP:
            ins = self.cleanup_instructions(raw, a, self.va(XRAN))
            self.cleanup_instructions(target, native, CODE[XRAN])
        else:
            ins = self.instructions(raw, a, self.va(tail) if tail else None)
            self.instructions(target, native, CODE[tail] if tail else None)
        body, sites = self.normalize_instructions(raw, a, native, ins)
        differences = [{'offset': i, 'compiled': x, 'target': y} for i, (x, y) in enumerate(zip(body, target)) if x != y]
        return {'artifact_kind': 'linked-pe', 'result': 'different' if differences else 'exact', 'size': size,
                'compared_size': size, 'matched_compared_bytes': size - len(differences), 'linked_address': a,
                'first_differences': differences[:16], 'relocation_count': len(sites), 'relocations': sites,
                'same_section_relocations': 0, 'external_relocations': len(sites),
                **({'associated_eh': self.eh} if symbol == CTOR else {})}


def compare_artifact(name, image, map_text, target):
    graph = Graph(image, map_text, target)
    for sym, (addr, size) in CONTEXT.items():
        require(graph.verify_body(sym, addr, size)['result'] == 'exact', 'texture manager supporting body differs: ' + sym)
    result = None
    for key, (sym, addr, size) in SPEC.items():
        checked = graph.verify_body(sym, addr, size)
        if key == name:
            result = checked
        else:
            require(checked['result'] == 'exact', 'texture manager dependency differs: ' + key)
    require(result is not None, 'unreviewed texture manager unit')
    return result


def compare_unit(name):
    verify_units()
    image, map_path, *objects = artifacts()
    receipt = json.loads(image.with_suffix('.link.json').read_text())
    require(receipt['schema'] == 'th123-texture-manager-lifetime-v2' and receipt['tools'] == tooling()
            and receipt['parsers'] == {'capstone': capstone.__version__, 'pefile': pefile.__version__}
            and receipt['sha256'] == fingerprints(), 'stale/incomplete texture manager lifetime provenance')
    coff = common.coff()
    target = coff.verified_target()
    for (_, ext, cil), obj in zip(PROVIDERS, objects, strict=True):
        if cil:
            continue
        data, sections, symbols = coff.coff_object(obj)
        defined = {s['name']: s for s in symbols.values()
                   if s['section'] > 0 and s['name'].startswith(('??_C@', '__real@', '__xmm@'))}
        expected = {LITERAL}
        if ext == '.list-grow.obj':
            expected = {LITERAL, '??_C@_0BB@MOGOBHAF@list?$DMT?$DO?5too?5long?$AA@'}
        require(set(defined) == expected, 'unexpected texture manager COFF literals: ' + obj.name)
        for n, sym in defined.items():
            coff.verify_literal_symbol(target, data, sections, sym, LITERALS[n]['address'], 0)
    unit = unit_contract(name)
    result = compare_artifact(name, image.read_bytes(), map_path.read_text(), target)
    result.update(unit=name, symbol=unit['symbol'], target_address=f"0x{unit['target_address']:08X}", object=IMAGE)
    return result
