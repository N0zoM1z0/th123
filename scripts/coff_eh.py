"""Opt-in whole-COMDAT comparison for VC8 C++ exception handling."""
from __future__ import annotations

import struct

ASSOCIATIVE = 5
COMDAT = 0x1000
CODE = 0x20
DISCARDABLE = 0x02000000


def owned_sections(sections, symbols, root, layout='inline-catch'):
    """Return the primary code, handler, and xdata section numbers.

    Accept only a rooted code COMDAT with inline catches, separate unwind
    funclets, or both, and exactly the two associative EH sections. No owner
    extent is inferred from the size requested in the match manifest.
    """
    if layout not in ('inline-catch', 'unwind', 'inline-catch-unwind'):
        raise ValueError(f'unsupported EH layout {layout!r}')
    has_catches = layout != 'unwind'
    has_unwind = layout != 'inline-catch'
    name = root['name']
    primary = root['section']
    sec = sections[primary - 1]
    if (root['storage'], root['type'], root['value']) != (2, 0x20, 0):
        raise ValueError('EH owner must be the external function at COMDAT offset zero')
    if sec['flags'] & (COMDAT | CODE) != (COMDAT | CODE):
        raise ValueError('EH owner is not a code COMDAT')
    aliases = [s for s in symbols.values()
               if s['section'] == primary and s['type'] == 0x20 and s is not root]
    if has_catches:
        if not aliases or any(s['storage'] != 3 or not 0 < s['value'] < sec['size']
                              or not s['name'].startswith('__catch$' + name + '$')
                              for s in aliases):
            raise ValueError('EH owner does not consist of one root and inline catch funclets')
    elif aliases:
        raise ValueError('unwind root contains unexpected code symbols')

    associated = {}
    for s in symbols.values():
        if (s['section'] <= 0 or s['storage'] != 3 or s['type'] != 0 or s['value'] != 0
                or s['aux_count'] != 1):
            continue
        section = sections[s['section'] - 1]
        if s['name'] != section['name'] or not section['flags'] & COMDAT:
            continue
        parent, selection = struct.unpack_from('<HB', s['aux'], 12)
        if selection != ASSOCIATIVE or parent != primary:
            continue
        # The linker discards this VC8 debug-only frame record. It isn't
        # part of the PE's runtime exception table.
        if s['name'] == '.debug$F' and section['flags'] & DISCARDABLE:
            continue
        if s['name'] in associated:
            raise ValueError('duplicate associative EH COMDAT')
        associated[s['name']] = s['section']
    if set(associated) != {'.text$x', '.xdata$x'}:
        raise ValueError('expected exactly one associated EH handler and xdata COMDAT')
    handler, xdata = associated['.text$x'], associated['.xdata$x']
    funcs = sorted((s for s in symbols.values() if s['section'] == handler and s['type'] == 0x20),
                   key=lambda s: s['value'])
    info = [s for s in symbols.values()
            if s['section'] == xdata and s['name'] == '__ehfuncinfo$' + name]
    if (not funcs or funcs[-1]['name'] != '__ehhandler$' + name
            or funcs[0]['value'] != 0 or not sections[handler - 1]['flags'] & CODE
            or any(s['storage'] != 3 or not 0 <= s['value'] < sections[handler - 1]['size']
                   for s in funcs)
            or len(info) != 1 or not 0 <= info[0]['value'] < sections[xdata - 1]['size']
            or sections[xdata - 1]['flags'] & CODE):
        raise ValueError('EH handler or FuncInfo does not belong to the selected root')
    if not has_unwind and len(funcs) != 1:
        raise ValueError('inline EH handler COMDAT contains unexpected funclets')
    if has_unwind and (len(funcs) < 2 or funcs[-1]['value'] <= 0 or any(
            not s['name'].startswith('__unwindfunclet$' + name + '$') for s in funcs[:-1])):
        raise ValueError('unwind EH handler COMDAT lacks the root unwind funclets')
    return primary, handler, xdata


def compare_associations(data, sections, symbols, unit, pe_data, *,
                         target_bytes, section_relocations, verify_literal_symbol):
    """Verify associated bytes and every relocation without crediting them as owners."""
    name = unit['symbol']
    [root] = [s for s in symbols.values() if s['name'] == name and s['section'] > 0]
    spec = unit['coff_eh']
    primary, handler, xdata = owned_sections(sections, symbols, root,
                                             spec.get('layout', 'inline-catch'))
    [entry] = [s for s in symbols.values() if s['section'] == handler
               and s['name'] == '__ehhandler$' + name]
    bases = {primary: unit['target_address'], handler: spec['handler_address'] - entry['value'],
             xdata: spec['xdata_address']}
    if unit.get('symbols', {}).get(entry['name']) != spec['handler_address']:
        raise ValueError('primary EH handler binding disagrees with the associated handler')
    externals = spec.get('symbols', {})
    used = set()
    reports = []
    for sn, expected in ((handler, spec['handler_size']), (xdata, spec['xdata_size'])):
        sec = sections[sn - 1]
        start = sec['raw_offset']
        if not expected or expected != sec['size'] or not start or start + expected > len(data):
            raise ValueError(f'invalid or incomplete EH extent for {sec["name"]}')
        code = bytearray(data[start:start + expected])
        original = target_bytes(pe_data, bases[sn], expected)
        occupied = set()
        for reloc in section_relocations(data, sec, symbols):
            offset, target, kind = reloc['rva'], reloc['target'], reloc['type']
            field = set(range(offset, offset + 4))
            if offset + 4 > expected or field & occupied:
                raise ValueError('out-of-range or overlapping EH relocation')
            occupied.update(field)
            target_sn = target['section']
            if target_sn in bases:
                if not 0 <= target['value'] < sections[target_sn - 1]['size']:
                    raise ValueError('EH relocation leaves its owning COMDAT')
                addr = bases[target_sn] + target['value']
            elif target['name'] in externals:
                addr = externals[target['name']]
                used.add(target['name'])
                verify_literal_symbol(pe_data, data, sections, target, addr,
                                      struct.unpack_from('<I', code, offset)[0])
            else:
                raise ValueError(f'undeclared EH relocation to {target["name"]}')
            addr += struct.unpack_from('<I', code, offset)[0]
            if kind == 'REL32':
                addr -= bases[sn] + offset + 4
            elif kind != 'DIR32':
                raise ValueError(f'unsupported EH relocation type {kind}')
            struct.pack_into('<I', code, offset, addr & 0xffffffff)
        if code != original:
            first = next(i for i, (left, right) in enumerate(zip(code, original)) if left != right)
            raise ValueError(f'EH byte mismatch at 0x{bases[sn] + first:08X}')
        reports.append({'section': sec['name'], 'size': expected, 'relocations': len(occupied) // 4})
    if used != set(externals):
        raise ValueError(f'unused EH symbols: {sorted(set(externals) - used)!r}')

    literals = spec.get('literals', {})
    defined = [s for s in symbols.values() if s['section'] > 0
               and s['name'].startswith(('__real@', '__xmm@', '??_C@'))]
    if {s['name'] for s in defined} != set(literals):
        raise ValueError('EH unit literal inventory does not match the object')
    for s in defined:
        verify_literal_symbol(pe_data, data, sections, s, literals[s['name']], 0)
    return {'sections': reports, 'literal_count': len(defined)}
