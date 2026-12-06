"""List Direct3D function leads by RVA, with recorded ranges and task claims."""

import argparse
import csv
from hashlib import sha256
from pathlib import Path
import struct
import sys

from tools.audit_functions import load_registered_functions, read_seeds
from tools.compare_image_ranges import Image
from tools.project import CONFIG, load_json, validate_tasks

EXPORT_SHA256 = "6fdb2a22bdcaf717ab7443a6e6bdda7f764b4b7d97897667f5d3adef8af4e564"
COLUMNS = ("rva", "label", "section", "export_body_count", "export_references",
           "proposed_range_size", "task", "state", "owner")


def inventory(seeds, reference, registered, ranges, tasks):
    executable = [section for section in reference.sections if section.flags & 0x20000000]
    proposed = {int(row["reference_rva"], 16): row for row in ranges}
    claims = {int(task["function_rva"], 16): task for task in tasks if "function_rva" in task}
    addresses = set(seeds) | set(registered) | {reference.base + rva for rva in proposed.keys() | claims.keys()}
    for va in sorted(addresses):
        rva = va - reference.base
        section = next((section.name for section in executable if section.contains_backed(va)), None)
        if section is None:
            raise ValueError(f"{rva:#010x}: entry lies outside file-backed executable bytes")
        seed = seeds.get(va)
        bound = proposed.get(rva, {})
        task = claims.get(rva, {})
        yield (
            f"{rva:#010x}", registered.get(va) or bound.get("symbol") or (seed.label if seed else ""),
            section, seed.body_count if seed else "", seed.reference_count if seed else "",
            bound.get("reference_size", ""), task.get("id", ""), task.get("state", ""), task.get("owner", ""),
        )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("seeds", type=Path, help="pinned OpenPopTB Direct3D functions.tsv")
    parser.add_argument("--rva", type=lambda value: int(value, 16), help="look up a single hexadecimal RVA")
    args = parser.parse_args()
    try:
        reference = Image(args.reference, load_json(CONFIG / "target.json")["sha256"])
        data = args.seeds.read_bytes()
        if sha256(data).hexdigest() != EXPORT_SHA256:
            raise ValueError("function export SHA-256 mismatch; use the pinned Direct3D TSV")
        tasks = load_json(CONFIG / "tasks.json")
        validate_tasks(tasks)
        rows = list(inventory(
            read_seeds(data.decode("utf-8")), reference, load_registered_functions(reference.base),
            load_json(CONFIG / "pilot-ranges.json"), tasks,
        ))
        if args.rva is not None:
            rows = [row for row in rows if int(row[0], 16) == args.rva]
            if not rows:
                raise ValueError(f"unknown RVA {args.rva:#010x}")
        writer = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
        writer.writerow(COLUMNS)
        writer.writerows(rows)
    except (OSError, ValueError, KeyError, struct.error) as error:
        print(error, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
