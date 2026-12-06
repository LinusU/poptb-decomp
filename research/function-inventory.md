# MAP-001 · Direct3D function inventory

The external [OpenPopTB Direct3D export](https://github.com/iagodemacedo/OpenPopTB-MacOS/blob/1b1c58ef33e0e45b502ec8f09301617e1098d51f/re/export_d3d/functions.tsv) was checked against the pinned GOG executable. The TSV used here has SHA-256 `6fdb2a22bdcaf717ab7443a6e6bdda7f764b4b7d97897667f5d3adef8af4e564`. Use the Direct3D export from `re/export_d3d`. The [upstream exporter](https://github.com/iagodemacedo/OpenPopTB-MacOS/blob/1b1c58ef33e0e45b502ec8f09301617e1098d51f/re/scripts/ExportAll.java) writes the number of addresses in each Ghidra function body. Discontiguous code makes that number unsuitable as a range length.

## Repeat the audit

Use an analysis environment with `capstone==5.0.9`, then run from the repository root. The JSON is written locally and contains address metadata.

```sh
mkdir -p reports
python -m tools.audit_functions /path/to/D3DPopTB.exe /path/to/functions.tsv \
  > reports/function-audit.json
```

All **4,215** unique seed entries are in file-backed executable ranges. The export includes the PE entry at VA `0x0055d6c0` and every function currently listed in the symbol registry.

| Section | File-backed VA range, end exclusive | Seed entries |
|---|---|---:|
| `.text` | `0x00401000–0x00585a24` | 4,207 |
| `CSEG#1` | `0x00586000–0x0058e768` | 5 |
| `CSEG#2` | `0x00d0e000–0x00d1b024` | 3 |

`CSEG#2` has the PE execute flag, with no code-content flag. It belongs in the audit. Both `CSEG` sections also need code/data separation when defining splits.

## Six apparent overlaps

Five later seed entries are exception cleanup routines. They calculate a frame-relative address and jump to a helper. Each appears as a relocated action pointer in a state-zero unwind map owned by a `FuncInfo` record with magic `0x19930520`. The [MSVC exception metadata layout](https://hex-rays.com/hubfs/freefile/Recon-2012-Skochinsky-Compiler-Internals.pdf#page=14) explains the record relationship. Keep these action entry points as analysis targets. Whole-function attribution should account for their owning handler.

| Earlier seed VA | Cleanup entry VA | FuncInfo VA | Unwind action pointer VA |
|---|---|---|---|
| `0x004fca00` | `0x004fcb38` | `0x005958d8` | `0x005958fc` |
| `0x004fcfb0` | `0x004fd109` | `0x00595950` | `0x00595974` |
| `0x0052a510` | `0x0052a6b3` | `0x00595e08` | `0x00595e2c` |
| `0x00555260` | `0x0055537c` | `0x005965d0` | `0x005965f4` |
| `0x00570e20` | `0x00570ed1` | `0x00596fb0` | `0x00596fd4` |

The sixth pair is CRT code. The pinned `LIBCMT.LIB` member `strchr.obj` has a 204-byte code section that matches the PE at `0x0055da30` exactly. Its exported `_strchr` symbol starts 16 bytes into that section, at `0x0055da40`. A reachable exit is located before the exported entry. This accounts for a Ghidra body count that appears to run into the following entry when added to the entry address. The object ends at `0x0055dafc`, where all 123 bytes of `setjmp3.obj` match after masking its single four-byte COFF relocation at section offset `0x28`. The two contributions abut. Recheck using `llvm-ar` and `llvm-readobj --sections --symbols --relocations` on those members.

## Direct-call support and indirect leads

The script checks immediate calls in the initial straight-line block of each seed. It stops before the next seed and at the first jump, return, trap, or undecodable byte. This conservative pass found **721** distinct call targets among the seeds and no unseeded direct-call targets. Later blocks and indirect calls need separate evidence.

The PE relocation pass found **435** seeded and **6,602** unseeded executable-address targets. **65** seeds had both a direct call in the limited scan and a relocation pointing to them. A relocation can refer to an interior instruction, table destination, or callable entry. The 6,602 are leads for classification.

The Theseus Direct3D translation configuration identifies two run-length sprite blitter jump tables at VA ranges `[0x0058d378, 0x0058dd64)` and `[0x0058dd78, 0x0058e764)`. Each range contains 635 relocation sites pointing to 131 distinct unseeded addresses. Those entries are concrete examples of indirect branch destinations and should be grouped by table before evaluating function boundaries.

The split map stays empty. This audit supports pilot entry selection and gives reviewers specific CRT and exception handling cases to exclude from naïve coverage totals.
