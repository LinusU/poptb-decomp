"""Report raw matches and unmatched byte intervals for explicit PE32 ranges."""

import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct
import sys

from tools.audit_functions import read_sections, section_at
from tools.project import CONFIG, load_json, read_pe_identity


class Image:
    def __init__(self, path, expected_hash=None):
        self.data = path.read_bytes()
        self.digest = sha256(self.data).hexdigest()
        if expected_hash is not None and self.digest != expected_hash:
            raise ValueError(f"{path}: reference SHA-256 mismatch ({self.digest})")
        pe = read_pe_identity(path)
        if pe["machine"] != 0x14C:
            raise ValueError(f"{path}: expected an i386 image")
        self.base = pe["image_base"]
        self.sections = read_sections(self.data, self.base)

    def range_at(self, rva, size):
        if rva < 0 or type(size) is not int or size < 1:
            raise ValueError("range must have a nonnegative RVA and positive size")
        va = self.base + rva
        section = section_at(self.sections, va, size)
        if section is None or not section.flags & 0x20000000:
            raise ValueError(f"range {rva:#x}+{size:#x} is outside file-backed executable bytes")
        offset = section.file_offset(va)
        data = self.data[offset:offset + size]
        if len(data) != size:
            raise ValueError(f"range {rva:#x}+{size:#x} exceeds file length")
        return data


def comparison(reference, candidate, mask_calls=False, ref_text=None, cand_text=None):
    common_size = min(len(reference), len(candidate))
    masked = set()
    if mask_calls:
        for offset in range(common_size - 4):
            if reference[offset] == candidate[offset] and reference[offset] in (0xE8, 0xE9):
                masked.update((offset + 1, offset + 2, offset + 3, offset + 4))
            if (ref_text is not None and cand_text is not None
                    and reference[offset] == candidate[offset] == 0x68):
                rv, = struct.unpack_from("<I", reference, offset + 1)
                cv, = struct.unpack_from("<I", candidate, offset + 1)
                if ref_text[0] <= rv < ref_text[1] and cand_text[0] <= cv < cand_text[1]:
                    masked.update((offset + 1, offset + 2, offset + 3, offset + 4))
    spans = []
    matched = 0
    start = None
    for offset in range(common_size):
        if reference[offset] != candidate[offset] and offset not in masked:
            if start is None:
                start = offset
        else:
            matched += 1
            if start is not None:
                spans.append(("different", start, offset))
                start = None
    if start is not None:
        spans.append(("different", start, common_size))
    if len(reference) > common_size:
        spans.append(("reference_only", common_size, len(reference)))
    if len(candidate) > common_size:
        spans.append(("candidate_only", common_size, len(candidate)))
    return matched, spans


def compare_ranges(entries, reference, candidate=None, mask_calls=False):
    rows = []
    for entry in entries:
        ref_rva = int(entry["reference_rva"], 16)
        ref = reference.range_at(ref_rva, entry["reference_size"])
        cand_rva = entry.get("candidate_rva")
        cand_size = entry.get("candidate_size")
        if (cand_rva is None) != (cand_size is None):
            raise ValueError(f"{entry['symbol']}: candidate RVA and size must be supplied together")
        if cand_rva is not None:
            if candidate is None:
                raise ValueError(f"{entry['symbol']}: mapped candidate requires a candidate image")
            cand_rva = int(cand_rva, 16)
            cand = candidate.range_at(cand_rva, cand_size)
        else:
            cand = b""

        ref_text = cand_text = None
        if mask_calls:
            rt = next((sc for sc in reference.sections if sc.name.startswith(".text")), None)
            ct = next((sc for sc in candidate.sections if sc.name.startswith(".text")), None) if candidate else None
            if rt is not None and ct is not None:
                ref_text = (rt.va, rt.va + (rt.virtual_size or rt.raw_size))
                cand_text = (ct.va, ct.va + (ct.virtual_size or ct.raw_size))
        matched, spans = comparison(ref, cand, mask_calls, ref_text, cand_text)
        unresolved = []
        for kind, start, end in spans:
            unresolved.append({
                "kind": kind,
                "reference_rva": hex(ref_rva + start) if kind != "candidate_only" else None,
                "candidate_rva": hex(cand_rva + start) if kind != "reference_only" else None,
                "size": end - start,
            })
        status = "not_compared" if cand_rva is None else "different" if spans else "exact"
        rows.append({
            "symbol": entry["symbol"],
            "status": status,
            "reference_rva": hex(ref_rva),
            "reference_bytes": len(ref),
            "candidate_rva": hex(cand_rva) if cand_rva is not None else None,
            "candidate_bytes": len(cand),
            "matched_bytes": matched,
            "unmatched_reference_bytes": len(ref) - matched,
            "unmatched_candidate_bytes": len(cand) - matched,
            "unmatched": unresolved,
        })
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("--candidate", type=Path)
    parser.add_argument("--ranges", type=Path, default=CONFIG / "pilot-ranges.json")
    parser.add_argument("--reference-sha256", help="explicit digest for a separate reference, such as a test probe")
    parser.add_argument("--require-exact", action="store_true",
                        help="exit 2 unless every selected range is mapped and byte-identical")
    parser.add_argument("--mask-calls", action="store_true",
                        help="treat the rel32 bytes of coincident call/jmp instructions as matched; "
                             "the comparison is then normalized rather than raw and must be recorded as such")
    args = parser.parse_args()
    try:
        expected = args.reference_sha256 or load_json(CONFIG / "target.json")["sha256"]
        reference = Image(args.reference, expected)
        candidate = Image(args.candidate) if args.candidate else None
        ranges = compare_ranges(load_json(args.ranges), reference, candidate, args.mask_calls)
        print(json.dumps({
            "comparison": "call-masked" if args.mask_calls else "raw",
            "reference_sha256": reference.digest,
            "candidate_sha256": candidate.digest if candidate else None,
            "matched_bytes": sum(row["matched_bytes"] for row in ranges),
            "unmatched_reference_bytes": sum(row["unmatched_reference_bytes"] for row in ranges),
            "unmatched_candidate_bytes": sum(row["unmatched_candidate_bytes"] for row in ranges),
            "ranges": ranges,
        }, indent=2))
    except (OSError, ValueError, KeyError, struct.error) as error:
        print(error, file=sys.stderr)
        return 1
    if args.require_exact and (not ranges or any(row["status"] != "exact" for row in ranges)):
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
