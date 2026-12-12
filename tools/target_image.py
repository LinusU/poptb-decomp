"""Lay out the GOG PE32 image and account for every missing file interval."""
import argparse
import csv
from hashlib import sha256
import json
from pathlib import Path
import struct

from tools.audit_functions import Section, section_at
from tools.compare_image_ranges import Image
from tools.project import CONFIG, load_json

TARGET = load_json(CONFIG / 'target.json')
BASE = int(TARGET['image_base'], 16)
# Name, virtual extent, characteristics, initialized extent if shorter.
LAYOUT = (
    ('.text', 0x184a24, 0x60000020, None),
    ('CSEG#1', 0x8768, 0x60000020, None),
    ('.rdata', 0x8578, 0x40000040, None),
    ('.data', 0x7739b0, 0xc0000040, 0x58600),
    ('.idata', 0x1ed4, 0xc0000040, None),
    ('CSEG#2', 0xd024, 0xe0000040, None),
    ('DSEG', 0x1028, 0xc0000040, None),
    ('IDCT_DAT', 0x1658, 0xc0000040, None),
    ('UVA_DATA', 0x4acc, 0xc0000040, None),
    ('.rsrc', 0x2fc4, 0x40000040, None),
    ('.reloc', 0x23d16, 0x42000040, None),
)


def align(value, boundary):
    return (value + boundary - 1) & -boundary


def sections():
    va, offset = BASE + 4096, align(376 + 40 * len(LAYOUT), 512)
    result = {}
    for name, size, flags, initialized in LAYOUT:
        raw = align(initialized or size, 512)
        result[name] = Section(name, va, size, offset, raw, flags)
        va += align(size, 4096)
        offset += raw
    if offset != TARGET['file_size'] or va - BASE != int(TARGET['image_size'], 16):
        raise ValueError('incorrect target extents')
    return result


def imports(rows, rva):
    # The descriptor order, sorted thunk groups and hint/name order differ.
    groups, names = {}, {}
    for row in rows:
        dll, name, ordinal = row['dll'], row['name'], row['ordinal']
        if not name and not ordinal:
            if dll in groups:
                raise ValueError('duplicate DLL descriptor')
            groups[dll] = []
        else:
            groups[dll].append(row)
        if not ordinal:
            order = int(row['name_order'])
            if order in names:
                raise ValueError('duplicate import name order')
            prefix = struct.pack('<H', int(row['hint'])) if name else b''
            names[order] = prefix + (name or dll).encode('ascii') + b'\0'

    descriptors = (len(groups) + 1) * 20
    lookup = align(descriptors, 64)
    size = 4 * sum(len(entries) + 1 for entries in groups.values())
    data = bytearray(lookup + 2 * size)
    offsets = {}
    for i in range(len(names)):
        offsets[i] = rva + len(data)
        data.extend(names[i])
        if len(data) % 2:
            data.append(0)
    dll_names = {row['dll']: offsets[int(row['name_order'])] for row in rows
                 if not row['name'] and not row['ordinal']}
    cursor = lookup
    for dll in sorted(groups):
        index = list(groups).index(dll)
        struct.pack_into('<5I', data, index * 20, rva + cursor, 0, 0,
                         dll_names[dll], rva + cursor + size)
        for row in groups[dll]:
            value = (0x80000000 | int(row['ordinal']) if row['ordinal']
                     else offsets[int(row['name_order'])])
            for table in (cursor, cursor + size):
                struct.pack_into('<I', data, table, value)
            cursor += 4
        cursor += 4
    return data, descriptors, (rva + lookup + size, size)


def headers(linker, layout, descriptors, iat):
    if sha256(linker).hexdigest() != load_json(CONFIG / 'inputs.json')['msvc']['bin/LINK.EXE']:
        raise ValueError('unexpected LINK.EXE')
    data = bytearray(layout['.text'].raw_offset)
    data[:128] = linker[:128]  # Standard Microsoft DOS stub.
    struct.pack_into('<4sHHIIIHH', data, 128, b'PE\0\0', int(TARGET['machine'], 16),
                     len(layout), int(TARGET['timestamp'], 16), 0, 0, 224, 0x10e)
    code = sum(s.raw_size for s in layout.values() if s.flags & 0x20)
    initialized = sum(align(s.virtual_size, 512) for s in layout.values() if s.flags & 0x40)
    struct.pack_into('<HBB9I', data, 152, 0x10b, *TARGET['linker_version'], code,
                     initialized, 0, int(TARGET['entry_rva'], 16), layout['.text'].va - BASE,
                     layout['.rdata'].va - BASE, BASE, 4096, 512)
    struct.pack_into('<6H4I2H6I', data, 192, 4, 0, 0, 0, 4, 0, 0,
                     int(TARGET['image_size'], 16), len(data), 0, 2, 0,
                     0x100000, 4096, 0x100000, 4096, 0, 16)
    # The relocation directory excludes the trailing part of .reloc.
    for index, name, size in [(1, '.idata', descriptors), (2, '.rsrc', layout['.rsrc'].virtual_size),
                              (5, '.reloc', 0x1b458)]:
        struct.pack_into('<II', data, 248 + 8 * index, layout[name].va - BASE, size)
    struct.pack_into('<II', data, 248 + 8 * 12, *iat)
    for i, s in enumerate(layout.values()):
        struct.pack_into('<8sIIII12xI', data, 376 + 40 * i, s.name.split('#')[0].encode(),
                         s.virtual_size, s.va - BASE, s.raw_size, s.raw_offset, s.flags)
    return data


def build(output, linker):
    layout = sections()
    section = layout['.idata']
    with (CONFIG / 'imports.csv').open() as stream:
        table, descriptors, iat = imports(list(csv.DictReader(stream)), section.va - BASE)
    if len(table) != section.virtual_size:
        raise ValueError('import table size mismatch')
    header = headers(linker, layout, descriptors, iat)
    data = bytearray(TARGET['file_size'])
    data[:len(header)] = header
    data[section.raw_offset:section.raw_offset + len(table)] = table
    spans = [(0, len(header), 'headers'),
             (section.raw_offset, section.raw_offset + section.raw_size, 'imports')]
    partial = Image(output / 'partial.exe')
    for row in load_json(output / 'ranges.json'):
        rva = int(row['reference_rva'], 16)
        size = row['reference_size']
        if row.get('candidate_rva') != hex(rva) or row.get('candidate_size') != size:
            raise ValueError(f'unresolved or resized entry at {rva:#x}')
        code = partial.range_at(rva, size)
        s = section_at(layout.values(), BASE + rva, size)
        if not s or not s.flags & 0x20000000:
            raise ValueError(f'invalid executable range at {rva:#x}')
        offset = s.file_offset(BASE + rva)
        if row.get('shared_tail'):
            if offset < spans[-1][0] or offset + size > spans[-1][1] or data[offset:offset+size] != code:
                raise ValueError('unverified shared tail')
            continue
        data[offset:offset+size] = code
        spans.append((offset, offset + size, 'runtime' if 'library_member' in row else 'source'))
    return data, sorted(spans)


def account(data, spans, reference=None):
    counts, gaps = {}, []
    end = 0
    for start, stop, origin in spans:
        if not end <= start < stop <= len(data):
            raise ValueError('invalid or overlapping contributions')
        if reference is not None and data[start:stop] != reference[start:stop]:
            raise ValueError(f'{origin} mismatch at file interval [{start:#x}, {stop:#x})')
        if start > end:
            gaps.append((end, start))
        counts[origin] = counts.get(origin, 0) + stop - start
        end = stop
    if end < len(data):
        gaps.append((end, len(data)))
    return dict(contributions=counts, missing_bytes=sum(b-a for a, b in gaps),
                missing_file_intervals=gaps, verified=reference is not None)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('linker', type=Path)
    parser.add_argument('--verify', type=Path, help='check every placed byte against the pinned PE')
    parser.add_argument('--require-complete', action='store_true')
    args = parser.parse_args()
    data, spans = build(args.output, args.linker.read_bytes())
    reference = Image(args.verify, TARGET['sha256']).data if args.verify else None
    report = account(data, spans, reference)
    report['sha256'] = sha256(data).hexdigest()
    (args.output / 'target.bin').write_bytes(data)
    (args.output / 'coverage.json').write_text(json.dumps(report, indent=2) + '\n')
    print(report['contributions'], 'missing bytes:', report['missing_bytes'])
    if args.require_complete and (report['missing_bytes'] or report['sha256'] != TARGET['sha256']):
        raise SystemExit('Incomplete reconstruction')


if __name__ == '__main__':
    main()
