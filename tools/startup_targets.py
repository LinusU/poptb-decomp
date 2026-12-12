"""Audit the direct calls in the GOG startup body and link a local comparison image."""
import argparse
import csv
import json
from pathlib import Path
import struct
import subprocess

from tools.compare_image_ranges import Image, compare_ranges
from tools.link_reconstruction import BASE
from tools.project import CONFIG, load_json
from tools.x86len import insn_length

ENTRY = 0xa4450
BODY_END = 0xa4924
# Switch tables follow the last instruction. Each pair is a count of
# 32-bit case addresses and the number of byte selectors indexing them.
SWITCHES = {
    ENTRY: [(7, 11)],
    0x9a9d0: [(5, 0), (4, 0)],
    0x92ff0: [(12, 26)],
    0xaab80: [(95, 194), (4, 0), (50, 184)],
    0xa2660: [(6, 0)],
    0x57a60: [(4, 14)],
    0x9ad20: [(4, 0), (5, 0)],
}


def direct_calls(body, start=ENTRY):
    pos = 0
    while pos < len(body):
        size = insn_length(body, pos)
        if size <= 0 or pos + size > len(body):
            raise ValueError(f'incomplete instruction at {start+pos:#x}')
        if body[pos] == 0xe8 and size == 5:
            offset, = struct.unpack_from('<i', body, pos + 1)
            yield start + pos, start + pos + 5 + offset
        pos += size


def read_plan():
    with (CONFIG / 'startup.csv').open() as stream:
        rows = list(csv.DictReader(stream))
    plan = {int(row['rva'], 16): int(row['code_end'], 16) for row in rows}
    if len(plan) != len(rows) or any(start >= end for start, end in plan.items()):
        raise ValueError('invalid startup layout')
    return plan


def table_size(start):
    size = 0
    for count, selectors in SWITCHES.get(start, []):
        size = ((size + 3) & ~3) + 4 * count + selectors
    return size


def split_tables(image, start, end):
    tables = []
    pos = end
    for count, selectors in SWITCHES.get(start, []):
        pos = (pos + 3) & ~3
        values = struct.unpack(f'<{count}I', image.range_at(pos, count * 4))
        pos += count * 4
        indices = list(image.range_at(pos, selectors)) if selectors else []
        pos += selectors
        tables.append(dict(labels=[hex(v - BASE) for v in values], indices=indices))
    return tables


def assemble_tables(start, tables, boundaries):
    layout = SWITCHES.get(start, [])
    if len(layout) != len(tables):
        raise ValueError('wrong number of switch tables')
    data = bytearray()
    for (count, selectors), table in zip(layout, tables):
        labels = [int(value, 16) for value in table['labels']]
        indices = table['indices']
        if len(labels) != count or len(indices) != selectors:
            raise ValueError('incorrect switch dimensions')
        if any(label not in boundaries for label in labels) or any(not 0 <= i < count for i in indices):
            raise ValueError('invalid switch destination')
        if len(data) % 4 == 2:
            # VC4.2 aligns the next table with MOV EDI, EDI.
            data.extend(b'\x8b\xff')
        data.extend(struct.pack(f'<{count}I', *(BASE + rva for rva in labels)))
        data.extend(indices)
    return data


def run_asm(exe, action, start, data):
    return subprocess.run([exe, action, f'{BASE+start:x}'], input=data,
                          stdout=subprocess.PIPE, check=True).stdout


def prepare(exe, reference, folder):
    image = Image(reference, load_json(CONFIG / 'target.json')['sha256'])
    folder.mkdir(parents=True)
    for start, end in read_plan().items():
        text = run_asm(exe, 'decode', start, image.range_at(start, end-start))
        (folder / f'{start:08x}.asm').write_bytes(text)
        if start in SWITCHES:
            tables = split_tables(image, start, end)
            (folder / f'{start:08x}.json').write_text(json.dumps(tables, indent=2) + '\n')


def assemble(exe, folder, start, end):
    text = (folder / f'{start:08x}.asm').read_bytes()
    code = run_asm(exe, 'encode', start, text)
    if len(code) != end - start:
        raise ValueError(f'resized code at {start:#x}')
    if start in SWITCHES:
        addresses = {int(line.split()[0], 16) - BASE for line in text.splitlines()
                     if line.split(b';')[0].strip()}
        tables = load_json(folder / f'{start:08x}.json')
        code += assemble_tables(start, tables, addresses)
    return code


def place(data, offset, code, occupied):
    end = offset + len(code)
    if offset < 0 or end > len(data):
        raise ValueError('placement outside image')
    for lo, hi in occupied:
        a, b = max(lo, offset), min(hi, end)
        if a < b and data[a:b] != code[a-offset:b-offset]:
            raise ValueError(f'conflicting contribution at file offset {a:#x}')
    data[offset:end] = code
    occupied.append((offset, end))


def link(exe, folder, output):
    partial = Image(output / 'partial.exe')
    section, = partial.sections
    data = bytearray(partial.data)
    ranges = load_json(output / 'ranges.json')
    occupied = []
    for row in ranges:
        start = int(row['candidate_rva'], 16)
        offset = section.file_offset(BASE + start)
        occupied.append((offset, offset + row['candidate_size']))
    for start, end in read_plan().items():
        code = assemble(exe, folder, start, end)
        if not section.contains_backed(BASE + start, len(code)):
            raise ValueError(f'entry outside comparison section at {start:#x}')
        place(data, section.file_offset(BASE + start), code, occupied)
        ranges.append(dict(symbol=f'LocalAsm_{start:08X}', origin='local-reassembly',
                           reference_rva=hex(start), candidate_rva=hex(start),
                           reference_size=len(code), candidate_size=len(code)))
    (output / 'startup.bin').write_bytes(data)
    (output / 'startup-ranges.json').write_text(json.dumps(ranges, indent=2) + '\n')


def checked_entries(rows, wanted):
    plan = read_plan()
    with (CONFIG / 'layout.csv').open() as stream:
        sizes = {int(row['rva'], 16): int(row['size']) for row in csv.DictReader(stream)}
    if sizes.keys() & plan.keys() or not plan.keys() <= wanted:
        raise ValueError('obsolete or unrelated local assembly')
    for start, end in plan.items():
        sizes[start] = end - start + table_size(start)

    selected = {}
    for row in rows:
        rva = int(row['reference_rva'], 16)
        if rva not in wanted:
            continue
        if rva in selected or row.get('candidate_rva') != hex(rva):
            raise ValueError(f'duplicate or displaced entry at {rva:#x}')
        if rva not in sizes or any(row.get(k) != sizes[rva]
                                   for k in ('reference_size', 'candidate_size')):
            raise ValueError(f'incorrect extent at {rva:#x}')
        expected = 'local-reassembly' if rva in plan else 'compiled'
        if row.get('origin', 'compiled') != expected:
            raise ValueError(f'incorrect origin at {rva:#x}')
        selected[rva] = row
    if wanted != selected.keys():
        raise ValueError(f'missing entries: {sorted(wanted - selected.keys())}')
    return selected


def audit(reference, output):
    original = Image(reference, load_json(CONFIG / 'target.json')['sha256'])
    linked = Image(output / 'startup.bin')
    rows = load_json(output / 'startup-ranges.json')
    calls = list(direct_calls(original.range_at(ENTRY, BODY_END - ENTRY)))
    if (len(calls), len(set(dst for _, dst in calls))) != (77, 71):
        raise ValueError('unexpected startup call inventory')
    if list(direct_calls(linked.range_at(ENTRY, BODY_END - ENTRY))) != calls:
        raise ValueError('linked startup calls differ')
    wanted = {ENTRY} | {dst for _, dst in calls}
    by_rva = checked_entries(rows, wanted)
    compared = compare_ranges([by_rva[rva] for rva in sorted(wanted)], original, linked)
    for result in compared:
        if result['status'] != 'exact':
            raise ValueError(f"mismatch at {result['reference_rva']}")
        result['origin'] = by_rva[int(result['reference_rva'], 16)].get('origin', 'compiled')
    derived = sum(row['origin'] == 'local-reassembly' for row in compared
                  if int(row['reference_rva'], 16) != ENTRY)
    report = dict(reference_sha256=original.digest, candidate_sha256=linked.digest,
                  direct_calls=[dict(site=hex(site), target=hex(dst)) for site, dst in calls],
                  compiled_targets=len(wanted)-1-derived, reassembled_targets=derived,
                  ranges=compared)
    (output / 'startup-audit.json').write_text(json.dumps(report, indent=2) + '\n')
    print(f"77 direct calls, 71 exact targets ({report['compiled_targets']} compiled, "
          f"{derived} locally reassembled)")


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['prepare', 'link', 'audit'])
    parser.add_argument('output', type=Path)
    parser.add_argument('--reference', type=Path, default=Path('original/D3DPopTB.exe'))
    parser.add_argument('--assembler', type=Path, default=Path('build/startup-asm/debug/startup-asm'))
    args = parser.parse_args()
    source = args.output / 'startup-asm'
    if args.action == 'prepare':
        prepare(args.assembler, args.reference, source)
    elif args.action == 'link':
        link(args.assembler, source, args.output)
    else:
        audit(args.reference, args.output)
