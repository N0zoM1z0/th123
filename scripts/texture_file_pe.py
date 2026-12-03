"""Bounded DDS, PNG and CV2 proofs in the real bitmap/file-reader LTCG graph."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
from urllib.request import urlopen

import capstone
import pefile
import file_loading_pe as file
import linked_pe as common

ROOT = common.ROOT
require = common.require
UNIT = 'dds-load-texture'
SOURCE = 'src/assets/TextureFileLoadingContext.cpp'
IMAGE = 'build/assets/TextureFileLoadingContext.dll'
LOCK = 'config/texture-file-inputs.json'
LOCK_SHA = 'a42509f8185bcc6620f4260f87b2b098ee81dc2b8eef2d907d16d3167033401f'
DDS = '?load_dds_texture@th123@@YGJPAPAUDdsTexture9@1@PBDPAI2@Z'
PNG = '?load_png@CBitmapData@th123@@UAE_NPBD@Z'
CV2 = '?load_from_file@CBitmapData@th123@@UAE_NPBD@Z'
PNG_CALLBACK = '?CBitmapData_png_read@th123@@YAXPAUPngStruct@1@PAEK@Z'
CALLER = '?load@TextureFileLoading@th123@@SIJPAIPBDPAPAUDdsTexture9@2@0@Z'
CREATE = '?create_file_texture@th123@@YGJIIIIPAPAUDdsTexture9@1@@Z'
D3DX = '_D3DXCreateTexture@32'
BACKEND = '?g_d3d_backend@th123@@3UD3DBackend@1@A'
EXPORTS = (CALLER, file.OPEN, file.OWNER_DTOR, file.PACKAGE)
NATIVE = 0x409150
SIZE = 696
HANDLER = 0x8543BB
EH_INFO = 0x880028
EH_CLEANUP = 0x8543B0
BITMAP_UNITS = {
    'cbitmapdata-load-png': (PNG, 0x41AA20, 703, 0x854638),
    'cbitmapdata-load-cv2': (CV2, 0x41ADB0, 448, 0x854608),
}
SPEC = {UNIT: (DDS, NATIVE, SIZE, HANDLER), **BITMAP_UNITS}
PNG_PROVIDERS = {
    '_png_sig_cmp': (0x8046C0, 'png.obj'),
    '_png_create_read_struct': (0x804590, 'pngread.obj'),
    '_png_create_info_struct': (0x805A70, 'png.obj'),
    '_png_destroy_read_struct': (0x8045C0, 'pngread.obj'),
    '_png_set_read_fn': (0x806090, 'pngrio.obj'),
    '_png_set_sig_bytes': (0x804690, 'png.obj'),
    '_png_read_info': (0x801960, 'pngread.obj'),
    '_png_set_bgr': (0x805C70, 'pngtrans.obj'),
    '_png_read_row': (0x802C30, 'pngread.obj'),
    '_png_read_end': (0x803170, 'pngread.obj'),
    '_png_get_io_ptr': (0x804D40, 'png.obj'),
}
DLL = b'd3dx9_33.dll'
API = b'D3DXCreateTexture'
NATIVE_THUNK = 0x81F6AC
NATIVE_IAT = 0x8572B0

# The PNG provider is context for CBitmapData's actual vtable, not a claimed DDS owner.
EXTRA = ('src/assets/BitmapTextureLoading.cpp', 'src/assets/CBitmapData.hpp',
         'src/assets/CBitmapDataRuntime.cpp', 'src/assets/CBitmapFileLoad.cpp',
         'src/assets/DdsTextureLoading.cpp', 'src/assets/Png125Runtime.hpp',
         'src/assets/TextureFileLoading.hpp',
         'src/engine/D3DBackend.hpp', 'src/engine/D3DTextureQuery.hpp')
COFF_SOURCES = ('src/assets/PackageArchiveStore.cpp', 'src/platform/BootstrapMode.cpp',
                'src/assets/PackageFileIndexNode.cpp', 'src/engine/CriticalSectionWrapper.cpp',
                'src/assets/CsvStringOperations.cpp', 'src/engine/D3DBackendLifetime.cpp',
                'src/engine/D3DBackendShutdown.cpp')


def locked_inputs():
    path = ROOT / LOCK
    require(common.sha(path) == LOCK_SHA, 'DDS input lock differs')
    return json.loads(path.read_text())


def upstream():
    lock = locked_inputs()
    for family in ('libpng-1.5.2', 'zlib-1.2.5-headers'):
        package = lock[family]
        for entry in package['files']:
            yield (ROOT / '.tools/upstream' / family / entry['path'], package, entry)


def check_source(data, entry):
    blob = b'blob ' + str(len(data)).encode() + b'\0' + data
    require(len(data) == entry['size'] and hashlib.sha256(data).hexdigest() == entry['sha256']
            and hashlib.sha1(blob).hexdigest() == entry['git_blob_sha1'],
            'DDS upstream source differs: ' + entry['path'])


def prepare(other_cache=None):
    for path, package, entry in upstream():
        if path.is_file():
            check_source(path.read_bytes(), entry)
            continue
        if other_cache is None:
            repo = package['repository'].removeprefix('https://github.com/')
            url = f'https://raw.githubusercontent.com/{repo}/{package["commit"]}/{entry["path"]}'
            with urlopen(url, timeout=30) as response:
                data = response.read(entry['size'] + 1)
        else:
            data = (other_cache / path.relative_to(ROOT / '.tools/upstream')).read_bytes()
        check_source(data, entry)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def inputs():
    return sorted(set(file.inputs()) - {file.LIST_GROWTH_SOURCE} |
                  set(EXTRA) | set(COFF_SOURCES) | {LOCK, file.SOURCE})


def unit_contract(name=UNIT):
    symbol, target, size, _ = SPEC[name]
    return {'artifact_kind': 'linked-pe', 'linked_contract': 'texture-file-v1',
            'source': SOURCE, 'object': IMAGE, 'profile': file.PROFILE, 'symbol': symbol,
            'target_address': target, 'size': size, 'compare_size': size,
            'provider_source_lock': LOCK, 'inputs': inputs()}


def validate(name):
    units = common.units()
    require(name in SPEC and {n for n,u in units.items() if u['object'] == IMAGE} == set(SPEC),
            'texture-file graph owners differ')
    require(all(units[n] == unit_contract(n) for n in SPEC), 'texture-file recipe or owner differs')
    locked_inputs()


def tool_hashes():
    u32 = '.tools/msvc80-sp1/PlatformSDK/Lib/User32.Lib'
    digest = common.sha(ROOT / u32)
    require(digest == locked_inputs()['user32_sha256'], 'User32 import library differs')
    return {**file.pinned_tools(), u32: digest}


def sdk_plan():
    parts = list(upstream())
    for path, _, entry in parts:
        require(path.is_file(), 'prepare pinned sources with scripts/texture_file_pe.py --prepare')
        check_source(path.read_bytes(), entry)
    png = [p for p, _, _ in parts if p.suffix == '.c']
    lock = json.loads((ROOT / 'config/zlib-source-lock.json').read_text())
    require(lock['commit'] == 'abf180a067223611620dd97dd5681df7c7fa7c9b', 'DDS zlib version differs')
    zlib = [ROOT / 'third_party/zlib-1.2.3' / x['path'] for x in lock['files']]
    for p, entry in zip(zlib, lock['files']):
        check_source(p.read_bytes(), entry)
    return png, zlib, [p for p, _, _ in parts]


def import_archive(raw):
    """Select the DLL's ordinary undecorated export in VC8 short-import metadata."""
    require(raw.startswith(b'!<arch>\n'), 'not a VC8 import archive')
    offset, members, output = 8, 0, bytearray(raw)
    while offset < len(raw):
        h = raw[offset:offset + 60]
        require(len(h) == 60 and h[-2:] == b'`\n', 'bad import member')
        start = offset + 60
        end = start + int(h[48:58])
        require(end <= len(raw), 'truncated import archive')
        data = raw[start:end]
        if h[:16].strip() not in (b'/', b'//'):
            if data.startswith(b'\0\0\xff\xff'):
                names = D3DX.encode() + b'\0' + DLL + b'\0'
                values = struct.unpack_from('<HHHHIIHH', data)
                require(values[:4] == (0, 0xffff, 0, 0x14c)
                        and values[5:] == (len(names), 0, 8) and data[20:] == names,
                        'VC8 import metadata differs')
                struct.pack_into('<H', output, start + 18, 12)  # IMPORT_NAME_UNDECORATE
                members += 1
            else:
                machine, count, _, pointer, symbols, opt, _ = struct.unpack_from('<HHIIIHH', data)
                require(machine == 0x14c and not opt and 2 <= count <= 3
                        and pointer + symbols * 18 <= len(data), 'not an i386 import descriptor')
                for j in range(count):
                    name, *fields = struct.unpack_from('<8sIIIIIIHHI', data, 20 + 40*j)
                    require(name.rstrip(b'\0') in (b'.debug$S', b'.idata$2', b'.idata$3', b'.idata$4', b'.idata$5', b'.idata$6')
                            and not fields[-1] & 0x20000020, 'import descriptor contains code')
        offset = end + (end & 1)
    require(offset == len(raw) and members == 1, 'wrong short-import member count')
    return bytes(output)


def recipe_layout():
    png, zlib, cached = sdk_plan()
    image = ROOT / IMAGE
    folder = image.with_suffix('.sdk')
    c_sources = [*png, *(p for p in zlib if p.suffix == '.c')]
    coff = [(ROOT / s, folder / (Path(s).stem + '.obj')) for s in COFF_SOURCES]
    sdk = [(s, folder / (s.stem + '.obj')) for s in c_sources]
    paths = {ROOT / p for p in [SOURCE, *inputs(), 'config/match-units.toml', 'config/target.toml',
             'config/tools.lock.toml', 'scripts/texture_file_pe.py', 'scripts/linked_pe.py',
             'scripts/file_loading_pe.py', 'scripts/compare-coff-function.py',
             'scripts/compile-unit.sh', 'scripts/run-headless-wine.sh']}
    paths.update([*cached, *zlib, *(o for _, o in coff + sdk), image, image.with_suffix('.map'),
                  image.with_suffix('.ltcg.obj'), image.with_suffix('.literals.obj'),
                  *(folder / n for n in ('pnglibconf.h', 'd3dx.def', 'd3dx.lib', 'd3dx-named.lib'))])
    return image, folder, coff, sdk, paths


def build(name):
    validate(name)
    target = common.coff().verified_target()
    require(b'1.5.2\0' in target and b'inflate 1.2.3 Copyright 1995-2005 Mark Adler' in target,
            'target PNG/zlib lineage differs')
    tools = tool_hashes()
    image, folder, coff, sdk, paths = recipe_layout()
    folder.mkdir(parents=True, exist_ok=True)
    vc = ROOT / '.tools/msvc80-sp1'
    win = lambda p: 'Z:' + str(p.resolve()).replace('/', '\\')
    env = os.environ.copy()
    for key in ('CL','_CL_','LINK','_LINK_','INCLUDE','LIB','LIBPATH','TH123_EXTRA_INCLUDE_DIRS',
                'TH123_MSVC8_ROOT','TH123_WINEPREFIX','WINE'):
        env.pop(key, None)
    env['WINEPATH'] = win(vc / 'bin')
    commands = []

    def run(cmd, log):
        commands.append(cmd)
        with log.open('w') as stream:
            done = subprocess.run(cmd, cwd=ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=180)
        require(done.returncode == 0, f'DDS build failed: {log}')

    def compile_source(src, obj, flags):
        obj.unlink(missing_ok=True)
        run(['scripts/compile-unit.sh', str(src), str(obj), *flags], obj.with_suffix('.compile.log'))

    base_profile = [x for x in file.PROFILE if x != '/GL']
    cil = image.with_suffix('.ltcg.obj')
    compile_source(ROOT / SOURCE, cil, file.PROFILE)
    compile_source(ROOT / SOURCE, image.with_suffix('.literals.obj'), base_profile)
    for src, obj in coff:
        compile_source(src, obj, base_profile)
    prebuilt = ROOT / '.tools/upstream/libpng-1.5.2/scripts/pnglibconf.h.prebuilt'
    (folder / 'pnglibconf.h').write_bytes(prebuilt.read_bytes())
    for src, obj in sdk:
        include = (ROOT / '.tools/upstream/zlib-1.2.5-headers' if src.name.startswith('png')
                   else src.parent)
        compile_source(src, obj, ['/TC','/O2','/MT','/GS-', '/I'+win(folder), '/I'+win(include)])
    definition = folder / 'd3dx.def'
    definition.write_text('LIBRARY d3dx9_33.dll\nEXPORTS\n D3DXCreateTexture@32\n')
    import_lib = folder / 'd3dx.lib'
    wine = ['scripts/run-headless-wine.sh', 'wine']
    run([*wine, str(vc/'bin/lib.exe'), '/nologo', '/machine:x86', '/def:'+win(definition),
         '/out:'+win(import_lib)], folder/'lib.log')
    named = folder / 'd3dx-named.lib'
    named.write_bytes(import_archive(import_lib.read_bytes()))
    libraries = [vc / n for n in ('lib/libcmt.lib','lib/libcpmt.lib','lib/oldnames.lib',
                                  'PlatformSDK/Lib/Kernel32.Lib','PlatformSDK/Lib/User32.Lib')]
    for p in (image, image.with_suffix('.map'), image.with_suffix('.link.json')):
        p.unlink(missing_ok=True)
    run([*wine, str(vc/'bin/link.exe'), '/nologo','/DLL','/LTCG','/NODEFAULTLIB','/OPT:REF',
         '/OPT:NOICF','/BASE:0x10000000','/FIXED:NO', '/MAP:'+win(image.with_suffix('.map')),
         '/OUT:'+win(image), *('/EXPORT:'+s for s in EXPORTS),
         *map(win, [cil, *(o for _, o in coff + sdk), named, *libraries])], image.with_suffix('.link.log'))
    receipt = {'schema': 'th123-texture-file-pe-v2', 'units': sorted(SPEC), 'commands': commands,
               'sha256': {str(p.relative_to(ROOT)): common.sha(p) for p in sorted(paths)},
               'tools': tools, 'parsers': {'capstone': capstone.__version__, 'pefile': pefile.__version__}}
    image.with_suffix('.link.json').write_text(json.dumps(receipt, indent=2) + '\n')
    return receipt


def native_cfg(decoder, body, start):
    """DDS returns through a common epilogue; the last cold block jumps back."""
    ins = list(decoder.disasm(body, start))
    require(sum(i.size for i in ins) == SIZE and ins[-1].mnemonic == 'jmp'
            and ins[-1].operands[0].type == capstone.x86.X86_OP_IMM
            and ins[-1].operands[0].imm == start + 0x282, 'wrong DDS cleanup tail')
    by_addr = {i.address: i for i in ins}
    todo, seen, returns = [start], set(), set()
    while todo:
        va = todo.pop()
        if va in seen:
            continue
        require(va in by_addr, 'DDS control flow escapes the owner')
        seen.add(va)
        i = by_addr[va]
        if i.mnemonic == 'ret':
            require(i.bytes == b'\xc2\x10\0', 'DDS return ABI differs')
            returns.add(va - start)
            continue
        require(not i.group(capstone.CS_GRP_INT) and i.mnemonic not in ('hlt','ud2'), 'trap in DDS')
        if i.group(capstone.CS_GRP_JUMP):
            require(i.operands[0].type == capstone.x86.X86_OP_IMM, 'indirect DDS jump')
            todo.append(i.operands[0].imm)
            if i.mnemonic == 'jmp':
                continue
        todo.append(va + i.size)
    require(seen == set(by_addr) and returns == {0x29B}, 'incomplete DDS owner or cleanup')
    return ins


class DdsGraph(file.Graph):
    def __init__(self, image, map_text, target):
        self.image, self.target = image, target
        self.pe = pefile.PE(data=image)
        require(self.pe.FILE_HEADER.Machine == 0x14C and self.pe.OPTIONAL_HEADER.Magic == 0x10B,
                'not a DDS i386 PE')
        self.syms = common.map_symbols(map_text)
        self.decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.decoder.detail = True
        base = self.pe.OPTIONAL_HEADER.ImageBase
        self.highlow = set()
        for block in self.pe.DIRECTORY_ENTRY_BASERELOC:
            for item in block.entries:
                if item.type:
                    require(item.type == 3 and base + item.rva not in self.highlow, 'wrong DDS HIGHLOW')
                    self.highlow.add(base + item.rva)
        self.exports = {e.name.decode(): base+e.address for e in self.pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
        require(set(self.exports) == set(EXPORTS), 'unreviewed DDS graph exports')
        native = pefile.PE(data=target)
        def imports(pe):
            return {(d.dll.lower(), a.name): a.address for d in pe.DIRECTORY_ENTRY_IMPORT for a in d.imports}
        native_imports = imports(native)
        linked_imports = imports(self.pe)
        require(all(name and (dll, name) in native_imports for dll, name in linked_imports),
                'unreviewed DDS import')
        self.iats = {address: native_imports[key] for key,address in linked_imports.items()}
        self.thunk = self.syms[D3DX]['address']
        thunk = self.read(self.thunk, 6)
        require(native_imports[DLL,API] == NATIVE_IAT and self.native(NATIVE_THUNK, 6) == b'\xff\x25'+struct.pack('<I',NATIVE_IAT)
                and thunk == b'\xff\x25'+struct.pack('<I',linked_imports[DLL,API])
                and self.relocations_in(self.thunk, 6) == {self.thunk+2}, 'D3DX native import thunk differs')
        self.code = {**file.CODE, DDS: NATIVE, CREATE: 0x408C90, D3DX: NATIVE_THUNK, '_printf': 0x8219F8}
        self.roles = [(n,self.syms[n]['address'],a,l) for n,(a,l) in file.DATA.items()]
        self.roles.extend([(BACKEND,self.syms[BACKEND]['address'],0x8A0E10,0x1AC),
                           ('__ehhandler$'+DDS,self.syms['__ehhandler$'+DDS]['address'],HANDLER,1)])
        self.eh = {}

    def relocations_in(self, start, size):
        return {a for a in self.highlow if start-3 <= a < start+size}

    def code_name(self, va):
        if va == self.thunk:
            return D3DX  # Some VC8 MAPs do not mark linked import thunks with `f`.
        return super().code_name(va)

    def body(self, name, size, exported=False, cil=True, closed=True, terminal_trap=False):
        if cil:
            require(self.syms[name]['owner'] == Path(IMAGE).with_suffix('.ltcg.obj').name,
                    'owner is not actual DDS authored CIL')
        return super().body(name, size, exported, cil=False, closed=closed, terminal_trap=terminal_trap)

    def verify_literals(self, obj):
        expected = locked_inputs()['literals']
        data, sections, symbols = common.coff().coff_object(obj)
        family = ('??_C@','__real@','__xmm@')
        literals = {s['name']: s for s in symbols.values() if s['section'] > 0 and s['name'].startswith(family)}
        require(set(literals) == set(expected), 'DDS COFF literal inventory differs')
        for n,(va,size) in expected.items():
            contents = common.coff().coff_defined_data_bytes(data,sections,literals[n])
            require(len(contents) == size, 'DDS literal extent differs')
            common.coff().verify_literal_symbol(self.target,data,sections,literals[n],va,0)
            if n in self.syms:
                p = self.syms[n]['address']
                require(self.read(p,size,True) == contents, 'DDS linked literal differs')
                self.roles.append((n,p,va,size))
        retained = {n for n,s in self.syms.items() if s['owner'] == Path(IMAGE).with_suffix('.ltcg.obj').name
                    and n.startswith(family)}
        require(retained <= set(expected), 'unknown DDS authored literal')

    def verify_caller(self):
        entry = self.syms[CALLER]
        require(entry['owner'] == Path(IMAGE).with_suffix('.ltcg.obj').name and
                entry['function'] and entry['address'] == self.exports[CALLER], 'not the actual bitmap caller')
        a = entry['address']
        nxt = min(s['address'] for s in self.syms.values() if s['function'] and s['address'] > a)
        code = self.read(a,nxt-a).rstrip(b'\xcc')
        ins = list(self.decoder.disasm(code,a))
        require(sum(i.size for i in ins) == len(code) and ins[-1].bytes == b'\xc2\x08\0', 'bad bitmap caller ABI')
        for body, start, dest in ((ins,a,self.syms[DDS]['address']),
                                 (list(self.decoder.disasm(self.native(0x408CF0,1106),0x408CF0)),0x408CF0,NATIVE)):
            edges = [i for i in body if i.bytes[0] == 0xE8 and i.operands[0].imm == dest]
            require(len(edges) == 1 and start <= edges[0].address < start+160, 'wrong DDS caller edge')

    def verify_unwind(self):
        handler = '__ehhandler$'+DDS
        cleanup = '__unwindfunclet$'+DDS+'$0'
        require(self.syms[handler]['owner'] == self.syms[cleanup]['owner'] == 'module', 'not linker DDS unwind code')
        h,b,_,_ = self.body(handler,33,cil=False,closed=False)
        c,cb,_,_ = self.body(cleanup,11,cil=False,closed=False)
        require(b[:4] == b'\x8b\x54\x24\x08' and b[16:18] == b'\x33\xc8'
                and b[18] == 0xE8 and b[23] == 0xB8, 'unreviewed DDS GS handler')
        # The first DWORD relocation is the FuncInfo operand of MOV EAX.
        require(b[28] == 0xE9 and self.relocations_in(h,33)=={h+24} and not self.relocations_in(c,11),
                'DDS unwind relocation coverage differs')
        info = struct.unpack_from('<I',b,24)[0]
        x = bytearray(self.read(info-8,44,True))
        require(self.relocations_in(info-8,44)=={info-4,info+8} and
                struct.unpack_from('<I',x,4)[0]==c and struct.unpack_from('<I',x,16)[0]==info-8,
                'DDS FuncInfo/unwind pointers differ')
        struct.pack_into('<I',x,4,EH_CLEANUP)
        struct.pack_into('<I',x,16,EH_INFO-8)
        require(x == self.native(EH_INFO-8,44), 'complete DDS FuncInfo/unwind differs')
        self.roles.append(('DDS FuncInfo',info,EH_INFO,36))
        for start,raw,target in ((h,b,HANDLER),(c,cb,EH_CLEANUP)):
            ins=list(self.decoder.disasm(raw,start))
            require(sum(i.size for i in ins)==len(raw) and ins[-1].bytes[0]==0xE9, 'DDS unwind tail differs')
            norm,_=self.normalize_instructions(raw,start,target,ins)
            require(norm==self.native(target,len(raw)), 'complete DDS unwind code differs')
        return {'handler_address':HANDLER,'cleanup_address':EH_CLEANUP,'info_address':EH_INFO,
                'bytes':88,'relocations':6}

    def verify_bitmap_readers(self):
        slots = ('??_GCBitmapData@th123@@UAEPAXI@Z', '?load_bitmap@CBitmapData@th123@@UAE_NPBD@Z',
                 PNG, CV2, '?copy_from@CBitmapData@th123@@UAEXPBUCBitmapSourceView@2@@Z')
        native = (0x41A0B0, 0x41A100, 0x41AA20, 0x41ADB0, 0x41ACE0)
        table = self.syms['??_7CBitmapData@th123@@6B@']['address']
        owner = Path(IMAGE).with_suffix('.ltcg.obj').name
        require(self.native(0x871474,20) == struct.pack('<5I',*native) and
                self.relocations_in(table,20) == set(range(table,table+20,4)) and
                all(self.syms[n]['function'] and self.syms[n]['owner']==owner for n in slots) and
                self.read(table,20,True) == struct.pack('<5I',*(self.syms[n]['address'] for n in slots)),
                'bitmap vtable slots or relocations differ')
        self.roles.append(('CBitmapData vtable',table,0x871474,20))
        self.code.update(zip(slots,native))
        for symbol,(target,png_owner) in PNG_PROVIDERS.items():
            entry = self.syms[symbol]
            require(entry['function'] and entry['owner']==png_owner, 'wrong pinned PNG provider: '+symbol)
            self.code[symbol] = target
        require(self.compare(PNG_CALLBACK,0x41A9F0,33)['result']=='exact', 'PNG read callback differs')
        self.roles.append((PNG_CALLBACK,self.syms[PNG_CALLBACK]['address'],0x41A9F0,1))
        for symbol,_,_,handler in BITMAP_UNITS.values():
            name = '__ehhandler$'+symbol
            self.roles.append((name,self.syms[name]['address'],handler,1))
            self.eh_record(symbol,handler)


def compare_artifact(image, map_text, target, literal_obj, name=UNIT):
    g = DdsGraph(image,map_text,target)
    g.verify_literals(literal_obj)
    g.data_and_vtables()
    require(g.compare(file.OPEN,0x40D1E0,213,True)['result']=='exact', 'DDS reader open differs')
    require(g.compare(file.OWNER_DTOR,0x40D1C0,15,True)['result']=='exact', 'DDS reader cleanup differs')
    if name in BITMAP_UNITS:
        g.verify_bitmap_readers()
        symbol, address, size, _ = SPEC[name]
        result = g.compare(symbol,address,size)
        result.update(artifact_kind='linked-pe', unit=name, symbol=symbol, associated_eh=g.eh[symbol])
        return result
    require(name == UNIT, 'unreviewed texture-file owner')
    g.verify_caller()
    a,b,_,_ = g.body(CREATE,88,cil=False)
    code,_=g.normalize(b,a,0x408C90)
    require(code==g.native(0x408C90,88), 'DDS creation provider differs')
    eh=g.verify_unwind()
    s,b,_,gap=g.body(DDS,SIZE,closed=False)
    ins=native_cfg(g.decoder,b,s)
    native=g.native(NATIVE,SIZE)
    native_cfg(g.decoder,native,NATIVE)
    code,rels=g.normalize_instructions(b,s,NATIVE,ins)
    differences=[{'offset':i,'compiled':x,'target':y} for i,(x,y) in enumerate(zip(code,native)) if x!=y]
    return {'artifact_kind':'linked-pe','unit':UNIT,'symbol':DDS,'size':SIZE,'compared_size':SIZE,
            'matched_compared_bytes':SIZE-len(differences),'result':'different' if differences else 'exact',
            'first_differences':differences[:16],'following_CC':gap,'relocations':rels,
            'relocation_count':len(rels),'same_section_relocations':0,'external_relocations':len(rels),
            'associated_eh':eh}


def compare_unit(name):
    validate(name)
    image, folder, _, _, paths = recipe_layout()
    saved = json.loads(image.with_suffix('.link.json').read_text())
    require(saved['schema']=='th123-texture-file-pe-v2' and saved['units']==sorted(SPEC)
            and saved['tools']==tool_hashes()
            and saved['parsers']=={'capstone':capstone.__version__,'pefile':pefile.__version__}, 'stale DDS build tools')
    require(saved['sha256']=={str(p.relative_to(ROOT)):common.sha(p) for p in paths}, 'stale DDS source/artifact')
    require((folder/'d3dx-named.lib').read_bytes()==import_archive((folder/'d3dx.lib').read_bytes()), 'stale DDS import')
    return compare_artifact(image.read_bytes(),image.with_suffix('.map').read_text(),common.coff().verified_target(),
                            image.with_suffix('.literals.obj'),name)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--prepare', action='store_true', required=True)
    parser.add_argument('--source-cache', type=Path, help='use an already verified upstream source cache instead of downloading')
    prepare(parser.parse_args().source_cache)
