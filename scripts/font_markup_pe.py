"""VC8's private constant-one list growth in the actual markup-color caller."""
import json
import os
from pathlib import Path
import subprocess

import capstone
import pefile

import file_loading_pe as file
import linked_pe as common
from linked_pe import require
from select_vector_pe import exception_tables

UNIT = 'font-color-list-incsize'
SOURCE = 'src/assets/TextFontMarkup.cpp'
LOCK = 'config/texture-query-inputs.json'
INPUTS = [LOCK, 'src/assets/TextFontOwner.hpp', 'src/assets/TextFontRuntime.hpp']
IMAGE = 'build/assets/TextFontMarkup.dll'
PROFILE = ['/O2', '/GL', '/GS', '/GR', '/EHsc', '/MT']
GROW = '?_Incsize@?$list@PAIV?$allocator@PAI@std@@@std@@IAEXI@Z'
PUSH = '?set_markup_color@th123@@YGXPAUTextFontOwner194@1@EEE@Z'
BUY = '?_Buynode@?$list@PAIV?$allocator@PAI@std@@@std@@IAEPAU_Node@?$_List_nod@PAIV?$allocator@PAI@std@@@2@PAU342@0ABQAI@Z'
HANDLER = '__ehhandler$' + GROW
ALLOCATE = '??2@YAPAXI@Z'
LITERAL = '??_C@_0BB@MOGOBHAF@list?$DMT?$DO?5too?5long?$AA@'
LITERALS = {LITERAL: {'address': 0x870FC8, 'size': 17},
            '??_C@_0P@GHFPNOJB@bad?5allocation?$AA@': {'address': 0x870F7C, 'size': 15}}
VA, SIZE = 0x408710, 154
CONTRACT = {'artifact_kind': 'linked-pe', 'linked_contract': 'font-markup-v1',
            'source': SOURCE, 'inputs': INPUTS, 'object': IMAGE, 'profile': PROFILE,
            'symbol': GROW, 'target_address': VA, 'size': SIZE, 'compare_size': SIZE, 'literals': LITERALS}


def tooling():
    lock = json.loads(common.local(LOCK).read_text())
    runtime = lock['cpp_runtime']
    path = common.ROOT / '.tools/msvc80-sp1/lib/libcpmt.lib'
    require(lock['schema'] == 'th123-texture-query-inputs-v1' and runtime['path'] == 'lib/libcpmt.lib' and
            path.stat().st_size == runtime['size'] and common.sha(path) == runtime['sha256'],
            'font markup C++ runtime differs')
    return {**common.tool_inputs(), str(path.relative_to(common.ROOT)): common.sha(path)}


def artifacts():
    image = common.local(IMAGE)
    return image, image.with_suffix('.map'), image.with_suffix('.ltcg.obj')


def fingerprints():
    paths = {*artifacts(), *(common.local(p) for p in [SOURCE, *INPUTS, 'config/match-units.toml', 'config/target.toml',
             'config/tools.lock.toml', 'scripts/linked_pe.py', 'scripts/compare-coff-function.py', 'scripts/compile-unit.sh',
             'scripts/run-headless-wine.sh', 'scripts/font_markup_pe.py', 'scripts/file_loading_pe.py', 'scripts/select_vector_pe.py'])}
    return {str(p.relative_to(common.ROOT)): common.sha(p) for p in sorted(paths)}


def verify_unit(name):
    require(name == UNIT and common.units()[name] == CONTRACT, 'unreviewed font markup recipe')


def build(name):
    verify_unit(name)
    tools = tooling()
    image, map_path, obj = artifacts()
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
    commands = [['scripts/compile-unit.sh', SOURCE, str(obj), *PROFILE],
                ['scripts/run-headless-wine.sh', 'wine', str(vc / 'bin/link.exe'), '/nologo', '/DLL', '/LTCG',
                 '/NODEFAULTLIB', '/OPT:REF', '/OPT:NOICF', '/BASE:0x10000000', '/FIXED:NO',
                 '/MAP:' + win(map_path), '/OUT:' + win(image), '/EXPORT:' + PUSH, *map(win, [obj, *libs])]]
    for cmd, s in zip(commands, ('.compile.log', '.link.log'), strict=True):
        path = image.with_suffix(s)
        with path.open('w') as log:
            result = subprocess.run(cmd, cwd=common.ROOT, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=120)
        require(result.returncode == 0, 'font markup build failed: ' + str(path))
    result = {'schema': 'th123-font-markup-v1', 'commands': commands, 'tools': tools, 'sha256': fingerprints(),
              'parsers': {'capstone': capstone.__version__, 'pefile': pefile.__version__}}
    receipt.write_text(json.dumps(result, indent=2) + '\n')
    return result


class Graph(file.Graph):
    def __init__(self, image, map_text, target):
        self.image, self.target = image, target
        self.pe = pefile.PE(data=image)
        require((self.pe.FILE_HEADER.Machine, self.pe.OPTIONAL_HEADER.Magic) == (0x14c, 0x10b), 'not an i386 font markup image')
        self.syms = common.map_symbols(map_text)
        base = self.pe.OPTIONAL_HEADER.ImageBase
        self.decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.decoder.detail = True
        self.eh, self.iats, self.highlow = {}, {}, set()
        for block in self.pe.DIRECTORY_ENTRY_BASERELOC:
            for r in block.entries:
                va = base + r.rva
                if r.type:
                    require(r.type == 3 and va not in self.highlow, 'invalid font markup PE relocation')
                    self.highlow.add(va)
        self.exports = {e.name.decode('ascii'): base + e.address for e in self.pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
        require(self.exports == {PUSH: self.va(PUSH)}, 'constant-count growth must remain private')
        owner = artifacts()[2].name
        for s in (PUSH, GROW, BUY):
            require(self.syms[s]['function'] and self.syms[s]['owner'] == owner, 'not a genuine font list provider')
        for s, crt in ((ALLOCATE, 'new.obj'), (file.THROW, 'throw.obj'), ('___security_cookie', 'gs_cookie.obj'),
                       ('@__security_check_cookie@4', 'secchk.obj'), ('___CxxFrameHandler3', 'trnsctrl.obj')):
            require(self.syms[s]['owner'] == 'libcmt:' + crt, 'wrong font markup CRT provider')
        authored = {s for s, entry in self.syms.items() if entry['owner'] == owner and s.startswith(('??_C@', '__real@', '__xmm@'))}
        require(authored == set(LITERALS), 'unreviewed font markup literal set')
        for n, entry in LITERALS.items():
            size = entry['size']
            require(self.read(self.va(n), size, True) == self.native(entry['address'], size), 'font markup literal differs')
        self.code = {ALLOCATE: 0x81FBDC,
                     '?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z': 0x402200,
                     file.LOGIC_STRING: 0x401670, file.THROW: 0x81FF80, file.STRING_DTOR: 0x401E00,
                     '@__security_check_cookie@4': 0x81FB35, '___CxxFrameHandler3': 0x81F7F7}
        self.roles = [(n, self.va(n), native, size) for n, native, size in (
            (HANDLER, 0x851CC8, 1), ('___security_cookie', 0x8943B8, 4), (LITERAL, 0x870FC8, 17),
            ('__TI3?AVlength_error@std@@', 0x87FC00, 16), ('??_7length_error@std@@6B@', 0x857A00, 8))]

    def va(self, name):
        return self.syms[name]['address']

    def verify_caller(self):
        # Only the typed call boundary is context, not a match of the color loop.
        start = self.va(PUSH)
        width = min(s['address'] for s in self.syms.values() if s['function'] and s['address'] > start) - start
        ins = common.closed_body(self.read(start, width).rstrip(b'\xcc'), start)
        calls = [i for i in ins if i.mnemonic == 'call' and i.operands[0].type == capstone.x86.X86_OP_IMM]
        require(sum(i.operands[0].imm == self.va(GROW) for i in calls) == 1 and
                sum(i.operands[0].imm == self.va(BUY) for i in calls) == 1 and
                all(i.bytes == b'\xc2\x10\0' for i in ins if i.mnemonic == 'ret'), 'font color insertion call boundary differs')
        native = next(self.decoder.disasm(self.native(0x411A8C, 5), 0x411A8C))
        require(native.bytes[0] == 0xE8 and native.operands[0].imm == VA, 'wrong native font color caller')
        a, b, _, _ = self.body(BUY, 51, cil=False)
        resolved, sites = self.normalize(b, a, 0x415530)
        require(resolved == self.native(0x415530, 51) and len(sites) == 1, 'whole folded font list allocation differs')


def compare_artifact(image, map_text, target):
    graph = Graph(image, map_text, target)
    graph.verify_caller()
    a, raw, ins, _ = graph.body(GROW, SIZE, cil=False)
    require(ins[-1].bytes == b'\xc3', 'private no-stack-count return ABI differs')
    original = graph.native(VA, SIZE)
    common.closed_body(original, VA)
    body, sites = graph.normalize_instructions(raw, a, VA, ins)
    require(len(sites) == 8, 'constant-count list relocation count differs')
    graph.eh_record(GROW, 0x851CC8, cleanup_provider=file.STRING_DTOR)
    metadata = exception_tables(graph, False)
    differences = [{'offset': i, 'compiled': x, 'target': y} for i, (x, y) in enumerate(zip(body, original)) if x != y]
    return {'artifact_kind': 'linked-pe', 'result': 'different' if differences else 'exact', 'size': SIZE,
            'compared_size': SIZE, 'matched_compared_bytes': SIZE - len(differences), 'linked_address': a,
            'first_differences': differences[:16], 'relocation_count': len(sites), 'relocations': sites,
            'same_section_relocations': 0, 'external_relocations': len(sites), 'associated_eh': graph.eh[GROW],
            'exception_metadata': metadata}


def compare_unit(name):
    verify_unit(name)
    image, map_path, _ = artifacts()
    receipt = json.loads(image.with_suffix('.link.json').read_text())
    require(receipt['schema'] == 'th123-font-markup-v1' and receipt['tools'] == tooling() and
            receipt['parsers'] == {'capstone': capstone.__version__, 'pefile': pefile.__version__} and
            receipt['sha256'] == fingerprints(), 'stale/incomplete font markup witness')
    result = compare_artifact(image.read_bytes(), map_path.read_text(), common.coff().verified_target())
    result.update(unit=name, symbol=GROW, target_address=f'0x{VA:08X}', object=IMAGE)
    return result
