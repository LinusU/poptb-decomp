"""Validate the target registry and local inputs without running game code."""

import argparse
import csv
from graphlib import TopologicalSorter
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import struct
import sys


ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config" / "gog-1.02-d3d"


def load_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def load_csv(path, columns):
    with path.open(encoding="utf-8", newline="") as stream:
        table = csv.DictReader(stream)
        if table.fieldnames != columns:
            raise ValueError(f"{path.name}: expected columns {', '.join(columns)}")
        rows = list(table)
        if any(None in row or not all(row.values()) for row in rows):
            raise ValueError(f"{path.name}: missing or extra fields")
        return rows


def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def read_pe_identity(path):
    with path.open("rb") as stream:
        dos_header = stream.read(64)
        if len(dos_header) < 64 or dos_header[:2] != b"MZ":
            raise ValueError(f"{path}: invalid DOS header")
        pe_offset, = struct.unpack_from("<I", dos_header, 60)
        stream.seek(pe_offset)
        header = stream.read(84)

    if len(header) < 84 or header[:4] != b"PE\0\0":
        raise ValueError(f"{path}: invalid PE header")
    machine, _, timestamp = struct.unpack_from("<HHI", header, 4)
    optional_size, = struct.unpack_from("<H", header, 20)
    optional_magic, major_linker, minor_linker = struct.unpack_from("<HBB", header, 24)
    if optional_magic != 0x10B or optional_size < 60:
        raise ValueError(f"{path}: expected a PE32 optional header")
    entry_rva, = struct.unpack_from("<I", header, 40)
    image_base, = struct.unpack_from("<I", header, 52)
    image_size, = struct.unpack_from("<I", header, 80)
    return {
        "machine": machine,
        "timestamp": timestamp,
        "optional_magic": optional_magic,
        "linker_version": [major_linker, minor_linker],
        "entry_rva": entry_rva,
        "image_base": image_base,
        "image_size": image_size,
    }


def verify_reference(path, target):
    actual_size = path.stat().st_size
    if actual_size != target["file_size"]:
        raise ValueError(f"size mismatch: {actual_size:,} bytes")
    actual_hash = sha256(path)
    if actual_hash != target["sha256"]:
        raise ValueError(f"SHA-256 mismatch: {actual_hash}")
    for field, observed in read_pe_identity(path).items():
        expected = target[field]
        if isinstance(expected, str):
            expected = int(expected, 16)
        if observed != expected:
            raise ValueError(f"PE field {field} differs: expected {expected}, found {observed}")
    print(f"{target['id']}: reference verified ({actual_hash})")


def validate_tables(target, evidence, symbols, splits):
    image_size = int(target["image_size"], 16)

    def rva(value, allow_image_end=False):
        if not re.fullmatch(r"0x[0-9a-f]{8}", value):
            raise ValueError(f"invalid RVA spelling: {value}")
        address = int(value, 16)
        limit = image_size + int(allow_image_end)
        if address >= limit:
            raise ValueError(f"RVA outside target image: {value}")
        return address

    def check_evidence(key):
        if key not in evidence:
            raise ValueError(f"unknown evidence identifier: {key}")

    seen = set()
    for symbol in symbols:
        address = rva(symbol["rva"])
        check_evidence(symbol["evidence"])
        if address in seen:
            raise ValueError(f"duplicate symbol RVA: {symbol['rva']}")
        seen.add(address)
        if symbol["kind"] not in {"function", "instruction", "global", "vtable"}:
            raise ValueError(f"invalid symbol kind: {symbol['kind']}")
        if symbol["identity"] not in {"descriptive", "historical"}:
            raise ValueError(f"invalid identity status: {symbol['identity']}")

    ends = {}
    for split in sorted(splits, key=lambda row: row["start_rva"]):
        start = rva(split["start_rva"])
        end = rva(split["end_rva"], allow_image_end=True)
        check_evidence(split["evidence"])
        source = PurePosixPath(split["source_file"])
        if source.is_absolute() or ".." in source.parts or source.suffix.lower() not in {".c", ".cpp", ".asm"}:
            raise ValueError(f"invalid translation-unit path: {source}")
        section = split["section"]
        if start >= end or start < ends.get(section, 0):
            raise ValueError(f"empty or overlapping split at {split['start_rva']}")
        ends[section] = end


def validate_tasks(tasks):
    states = {"queued", "ready", "claimed", "review", "blocked", "done"}
    active = {"ready", "claimed", "review", "done"}
    by_id = {task["id"]: task for task in tasks}
    if len(by_id) != len(tasks):
        raise ValueError("duplicate task ID")
    function_rvas = set()
    for task in tasks:
        ident = task["id"]
        if "function_rva" in task:
            rva = task["function_rva"]
            if not isinstance(rva, str) or not re.fullmatch(r"0x[0-9a-f]{8}", rva):
                raise ValueError(f"{ident}: invalid function RVA {rva}")
            if rva in function_rvas:
                raise ValueError(f"{ident}: duplicate function task at {rva}")
            function_rvas.add(rva)
        state = task["state"]
        if state not in states:
            raise ValueError(f"{ident}: unknown task state {state}")
        if not task["scope"] or not task["acceptance"].strip():
            raise ValueError(f"{ident}: scope and acceptance evidence are required")
        if state in {"claimed", "review"} and not task["owner"].strip():
            raise ValueError(f"{ident}: active task has no owner")
        if state == "ready" and task["owner"].strip():
            raise ValueError(f"{ident}: ready task already has an owner")
        if state == "done" and not task.get("result", "").strip():
            raise ValueError(f"{ident}: done task has no result")
        if state == "blocked" and not task.get("blocker", "").strip():
            raise ValueError(f"{ident}: blocked task has no reason")
        for dependency in task["depends_on"]:
            if dependency not in by_id:
                raise ValueError(f"{ident}: unknown dependency {dependency}")
            if state in active and by_id[dependency]["state"] != "done":
                raise ValueError(f"{ident}: incomplete dependency {dependency}")
    tuple(TopologicalSorter({task["id"]: task["depends_on"] for task in tasks}).static_order())


def validate(target):
    evidence = load_json(CONFIG / "evidence.json")
    symbols = load_csv(CONFIG / "symbols.csv", ["rva", "kind", "label", "identity", "evidence"])
    splits = load_csv(CONFIG / "splits.csv", ["section", "start_rva", "end_rva", "source_file", "evidence"])
    tasks = load_json(CONFIG / "tasks.json")
    validate_tables(target, evidence, symbols, splits)
    validate_tasks(tasks)
    print(f"{target['id']}: {len(symbols)} anchors, {len(splits)} reviewed splits, {len(tasks)} tasks")


def verify_inputs(msvc_root, dxsdk_root):
    manifest = load_json(CONFIG / "inputs.json")
    mismatches = []
    for key, root in (("msvc", msvc_root), ("dxsdk", dxsdk_root)):
        for relative, expected in manifest[key].items():
            path = root / relative
            if not path.is_file():
                mismatches.append(f"{key}/{relative}: missing")
                continue
            actual = sha256(path)
            if actual != expected:
                mismatches.append(f"{key}/{relative}: SHA-256 mismatch ({actual})")
    if mismatches:
        raise ValueError("\n".join(mismatches))
    print("Verified all pinned MSVC and DirectX SDK files.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("validate", help="check the symbol, split and task tables")
    commands.add_parser("queue", help="list ready and active tasks")
    reference = commands.add_parser("verify-reference", help="check raw identity with the original")
    reference.add_argument("path", nargs="?", type=Path, default=ROOT / "original" / "D3DPopTB.exe")
    inputs = commands.add_parser("verify-inputs", help="check the pinned toolchain and SDK files")
    inputs.add_argument("--msvc-root", type=Path, required=True)
    inputs.add_argument("--dxsdk-root", type=Path, required=True)
    args = parser.parse_args()
    try:
        target = load_json(CONFIG / "target.json")
        if args.command == "validate":
            validate(target)
        elif args.command == "verify-reference":
            verify_reference(args.path, target)
        elif args.command == "verify-inputs":
            verify_inputs(args.msvc_root, args.dxsdk_root)
        else:
            tasks = load_json(CONFIG / "tasks.json")
            validate_tasks(tasks)
            for task in tasks:
                if task["state"] in {"ready", "claimed", "review"}:
                    owner = f" ({task['owner']})" if task["owner"] else ""
                    print(f"{task['id']}  {task['state']}{owner}  {task['title']}")
    except (OSError, ValueError, KeyError) as error:
        print(error, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
