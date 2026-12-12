"""Place i386 MSVC function COMDATs in a non-runnable comparison image."""
import argparse
import csv
import json
from pathlib import Path
import struct

from tools.project import CONFIG

BASE = 0x400000


def functions(data):
    """Read entire text contributions, retaining every COFF relocation."""
    machine, count, _, symbols, nsyms, optional, _ = struct.unpack_from('<HHIIIHH', data)
    if machine != 0x14c or optional:
        raise ValueError('expected i386 COFF object')
    strings = symbols + 18 * nsyms

    def symbol(index):
        if index >= nsyms:
            raise ValueError('invalid symbol index')
        pos = symbols + 18 * index
        name = data[pos:pos+8]
        if name[:4] == bytes(4):
            start = strings + int.from_bytes(name[4:], 'little')
            name = data[start:data.index(b'\0', start)]
        return name.rstrip(b'\0').decode('ascii')

    index = 0
    sections = set()
    while index < nsyms:
        value, section, kind, storage, aux = struct.unpack_from(
            '<IhHBB', data, symbols + index * 18 + 8)
        name_index = index
        index += 1 + aux
        if section <= 0 or kind != 0x20 or storage != 2:
            continue
        if section > count or section in sections or value:
            raise ValueError('expected one function per section, compile with /Gy')
        sections.add(section)
        pos = 20 + 40 * (section - 1)
        size, raw, rel, _, nrel, _, flags = struct.unpack_from('<IIIIHHI', data, pos + 16)
        if flags & 0x1020 != 0x1020 or not size or raw + size > len(data):
            raise ValueError('expected complete code COMDAT')
        fixups = []
        for i in range(nrel):
            offset, target, typ = struct.unpack_from('<IIH', data, rel + 10*i)
            if offset + 4 > size:
                raise ValueError('relocation outside code')
            fixups.append((offset, symbol(target), typ))
        yield symbol(name_index), (data[raw:raw+size], fixups)


def relocate(code, fixups, rva, addresses):
    result = bytearray(code)
    for offset, target, typ in fixups:
        address = addresses[target]
        if typ == 0x14:  # IMAGE_REL_I386_REL32
            address -= BASE + rva + offset + 4
        elif typ != 6:  # IMAGE_REL_I386_DIR32
            raise ValueError(f'unsupported relocation {typ:#x}')
        addend, = struct.unpack_from('<I', code, offset)
        struct.pack_into('<I', result, offset, (addend + address) & 0xffffffff)
    return result


def comparison_image(text):
    # Minimal PE32 container for compare_image_ranges. No entry point or imports.
    header = bytearray(512)
    header[:2] = b'MZ'
    struct.pack_into('<I', header, 60, 128)
    struct.pack_into('<4sHHIIIHH', header, 128, b'PE\0\0', 0x14c, 1, 0, 0, 0, 224, 0x101)
    struct.pack_into('<H', header, 152, 0x10b)
    struct.pack_into('<III', header, 180, BASE, 4096, 512)
    struct.pack_into('<II', header, 208, 4096 + len(text), 512)
    struct.pack_into('<8sIIII12xI', header, 376, b'.text', len(text), 4096,
                     len(text), 512, 0x60000020)
    return header + text


def link(output):
    with (CONFIG / 'layout.csv').open() as stream:
        rows = list(csv.DictReader(stream))
    with (CONFIG / 'externals.csv').open() as stream:
        addresses = {row['symbol']: int(row['va'], 16) for row in csv.DictReader(stream)}
    objects = {}
    ranges = []
    text = bytearray(0x190000)
    previous = 0
    end = 4096
    for row in rows:
        path = Path(row['source'])
        obj = output / path.suffix[1:] / (path.stem + '.obj')
        if obj not in objects:
            objects[obj] = dict(functions(obj.read_bytes()))
        rva = int(row['rva'], 16)
        size = int(row['size'])
        if rva < 4096 or rva <= previous or size <= 0 or rva + size > len(text) + 4096:
            raise ValueError(f'invalid or overlapping range at {rva:#x}')
        previous = rva
        entry = dict(symbol=row['symbol'], reference_rva=hex(rva), reference_size=size)
        ranges.append(entry)
        if not row['coff']:
            entry['unresolved'] = ['unmapped function']
            continue
        code, fixups = objects[obj][row['coff']]
        # Probes sometimes reuse one C++ name for unrelated callees.
        targets = {}
        for _, name, _ in fixups:
            scoped = row['rva'] + '|' + name
            if scoped in addresses:
                targets[name] = addresses[scoped]
            elif name in addresses:
                targets[name] = addresses[name]
        missing = sorted({name for _, name, _ in fixups if name not in targets})
        if missing:
            entry['unresolved'] = missing
            continue
        code = relocate(code, fixups, rva, targets)
        start = rva - 4096
        if start + len(code) > len(text):
            raise ValueError('code outside image')
        # A few earlier tasks are tails inside a longer task. Compare both
        # only if the separately compiled bytes agree on the entire overlap.
        if rva < end:
            if rva + len(code) > end or text[start:start+len(code)] != code:
                raise ValueError(f'conflicting code at {rva:#x}')
            entry['shared_tail'] = True
        else:
            text[start:start+len(code)] = code
            end = rva + len(code)
        entry.update(candidate_rva=hex(rva), candidate_size=len(code))
    (output / 'partial.exe').write_bytes(comparison_image(text))
    (output / 'ranges.json').write_text(json.dumps(ranges, indent=2) + '\n')
    print(f"Placed {sum('candidate_rva' in r for r in ranges)} of {len(ranges)} ranges")


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    link(parser.parse_args().output)
