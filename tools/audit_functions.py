"""Check an external Ghidra function export against the pinned PE32 image."""

import argparse
import csv
from collections import Counter, defaultdict
from dataclasses import dataclass, replace
from hashlib import sha256
import json
from pathlib import Path
import struct
import sys

from tools.project import CONFIG, load_json, read_pe_identity


@dataclass(frozen=True)
class Section:
    name: str
    va: int
    virtual_size: int
    raw_offset: int
    raw_size: int
    flags: int

    @property
    def backed_size(self):
        return min(self.virtual_size or self.raw_size, self.raw_size)

    def contains_backed(self, va, size=1):
        return self.va <= va and va + size <= self.va + self.backed_size

    def file_offset(self, va):
        return self.raw_offset + va - self.va


@dataclass(frozen=True)
class Seed:
    va: int
    label: str
    body_count: int
    reference_count: int


def read_sections(data, base):
    pe, = struct.unpack_from("<I", data, 0x3C)
    count, = struct.unpack_from("<H", data, pe + 6)
    optional_size, = struct.unpack_from("<H", data, pe + 20)
    section_start = pe + 24 + optional_size
    sections = []
    occurrences = Counter()
    for i in range(count):
        fields = struct.unpack_from("<8sIIIIIIHHI", data, section_start + i * 40)
        name, virtual_size, rva, raw_size, raw_offset, *_, flags = fields
        name = name.rstrip(b"\0").decode("ascii")
        occurrences[name] += 1
        sections.append(Section(name, base + rva, virtual_size, raw_offset, raw_size, flags))
    counts = occurrences.copy()
    occurrences.clear()
    result = []
    for section in sections:
        name = section.name
        occurrences[name] += 1
        label = f"{name}#{occurrences[name]}" if counts[name] > 1 else name
        result.append(replace(section, name=label))
    return result


def read_seeds(text):
    seeds = {}
    for number, line in enumerate(text.splitlines(), 1):
        if not line.strip():
            continue
        try:
            address, label, size, references = line.split("\t")
            seed = Seed(int(address, 16), label, int(size), int(references))
        except ValueError as error:
            raise ValueError(f"line {number}: expected VA, label, byte count and reference count") from error
        if not label or seed.body_count < 1 or seed.reference_count < 0:
            raise ValueError(f"line {number}: invalid export record")
        if seed.va in seeds:
            raise ValueError(f"line {number}: duplicate VA {seed.va:#010x}")
        seeds[seed.va] = seed
    return seeds


def section_at(sections, va, size=1):
    return next((section for section in sections if section.contains_backed(va, size)), None)


def relocation_sites(data, base, sections):
    pe, = struct.unpack_from("<I", data, 0x3C)
    rva, length = struct.unpack_from("<II", data, pe + 24 + 96 + 5 * 8)
    if not length:
        return
    section = section_at(sections, base + rva, length)
    if section is None:
        raise ValueError("relocation directory is outside backed section data")
    start = section.file_offset(base + rva)
    end = start + length
    while start < end:
        if start + 8 > end:
            raise ValueError("truncated relocation block")
        page, size = struct.unpack_from("<II", data, start)
        if size < 8 or size % 2 or start + size > end:
            raise ValueError("invalid relocation block size")
        for (entry,) in struct.iter_unpack("<H", data[start + 8:start + size]):
            kind, offset = entry >> 12, entry & 0xFFF
            if kind == 3:
                yield base + page + offset
            elif kind:
                raise ValueError(f"unexpected relocation type {kind} in this i386 image")
        start += size


def direct_call_sites(data, seeds, executable):
    import capstone as cs
    from capstone.x86_const import X86_INS_CALL, X86_INS_HLT, X86_INS_UD2, X86_OP_IMM

    decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_32)
    decoder.detail = True
    targets = defaultdict(list)
    ordered = sorted(seeds)
    for index, va in enumerate(ordered):
        section = section_at(executable, va)
        if section is None:
            continue
        limit = section.va + section.backed_size
        if index + 1 < len(ordered):
            limit = min(limit, ordered[index + 1])
        start = section.file_offset(va)
        for insn in decoder.disasm(data[start:start + limit - va], va):
            if insn.id == X86_INS_CALL and insn.operands[0].type == X86_OP_IMM:
                target = insn.operands[0].imm & 0xFFFFFFFF
                if section_at(executable, target):
                    targets[target].append(insn.address)
            if (insn.id in {X86_INS_HLT, X86_INS_UD2} or
                    any(insn.group(group) for group in
                        (cs.CS_GRP_JUMP, cs.CS_GRP_RET, cs.CS_GRP_INT, cs.CS_GRP_IRET))):
                break
    return targets


def file_backed_targets(data, seeds, sections, executable, base):
    relocated = defaultdict(list)
    for site in relocation_sites(data, base, sections):
        src = section_at(sections, site, 4)
        if src is None:
            continue
        target, = struct.unpack_from("<I", data, src.file_offset(site))
        if section_at(executable, target):
            relocated[target].append(site)
    calls = direct_call_sites(data, seeds, executable)
    return calls, relocated


def build_report(data, seeds, base, entry_rva):
    sections = read_sections(data, base)
    executable = [section for section in sections if section.flags & 0x20000000]
    ordered = sorted(seeds.values(), key=lambda seed: seed.va)
    calls, relocated = file_backed_targets(data, seeds, sections, executable, base)
    registered = load_registered_functions(base)
    section_counts = Counter()
    outside = []
    crossing = []
    overlap = []
    for index, seed in enumerate(ordered):
        section = section_at(executable, seed.va)
        if section is None:
            outside.append(hex_va(seed.va))
            continue
        section_counts[section.name] += 1
        if not section.contains_backed(seed.va, seed.body_count):
            crossing.append(hex_va(seed.va))
        if index + 1 < len(ordered):
            next_seed = ordered[index + 1]
            if seed.va + seed.body_count > next_seed.va:
                overlap.append([hex_va(seed.va), hex_va(next_seed.va)])

    def describe(va):
        return {
            "va": hex_va(va),
            "section": section_at(executable, va).name,
            "direct_calls": [hex_va(site) for site in calls.get(va, ())],
            "relocations": [hex_va(site) for site in relocated.get(va, ())],
        }

    return {
        "seed_count": len(seeds),
        "executable_sections": [
            {
                "section": section.name,
                "start_va": hex_va(section.va),
                "backed_end_va": hex_va(section.va + section.backed_size),
                "file_offset": hex_va(section.raw_offset),
                "seeds": section_counts[section.name],
            }
            for section in executable
        ],
        "entry_seed": hex_va(base + entry_rva) if base + entry_rva in seeds else None,
        "registry_functions": len(registered),
        "missing_registry_functions": {
            hex_va(va): label for va, label in registered.items() if va not in seeds
        },
        "outside_executable_sections": outside,
        "body_count_crosses_section": crossing,
        "body_count_reaches_next_entry": overlap,
        "seeded_direct_call_targets": len(seeds.keys() & calls.keys()),
        "seeded_relocation_targets": len(seeds.keys() & relocated.keys()),
        "seeded_targets_with_both": len(seeds.keys() & calls.keys() & relocated.keys()),
        "unseeded_targets": [describe(va) for va in sorted((calls.keys() | relocated.keys()) - seeds.keys())],
    }


def load_registered_functions(base):
    with (CONFIG / "symbols.csv").open(newline="", encoding="utf-8") as stream:
        return {
            base + int(row["rva"], 16): row["label"]
            for row in csv.DictReader(stream)
            if row["kind"] == "function"
        }


def hex_va(value):
    return f"{value:#010x}"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("seeds", type=Path, help="external OpenPopTB Direct3D functions.tsv")
    args = parser.parse_args()
    try:
        target = load_json(CONFIG / "target.json")
        data = args.executable.read_bytes()
        digest = sha256(data).hexdigest()
        if digest != target["sha256"]:
            raise ValueError(f"reference SHA-256 mismatch: {digest}")
        exported = args.seeds.read_bytes()
        seeds = read_seeds(exported.decode("utf-8"))
        pe = read_pe_identity(args.executable)
        report = build_report(data, seeds, pe["image_base"], pe["entry_rva"])
        report["reference_sha256"] = digest
        report["export_sha256"] = sha256(exported).hexdigest()
        print(json.dumps(report, indent=2))
    except ModuleNotFoundError as error:
        if error.name != "capstone":
            raise
        print("Install capstone==5.0.9 in the analysis environment.", file=sys.stderr)
        return 1
    except (OSError, ValueError, struct.error) as error:
        print(error, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
