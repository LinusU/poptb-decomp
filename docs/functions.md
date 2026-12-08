# Function-by-function workflow

Run these commands from the repository root with Python 3.9 or newer. Keep the reference executable, TSV and reports local.

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
python3 tools/project.py validate
python3 -m unittest discover -s tests
python3 tools/project.py queue
```

## Pick one entry

Use `python3 tools/project.py queue` for current ownership. The [pilot notes](../research/pilot-001.md) include exit paths, caller evidence and the ring jump table. `FUNC-0004E940` (`SampleTerrainHeight`, 509 proposed code bytes) is blocked on a non-exact interpolation probe; its semantic source is [`src/reconstructed/terrain_height.c`](../src/reconstructed/terrain_height.c), with current evidence in [sample-terrain-height.md](../research/sample-terrain-height.md). `FUNC-000BDD40` (`UpdateTerrainObjectArea`) is also blocked: its [semantic source](../src/reconstructed/terrain_object_area.c) has a full [linked raw report](../research/update-terrain-object-area-linked-report.json), but only 280 of 424 reference bytes match. `FUNC-00002E20` is complete: its [constant-true source](../src/reconstructed/constant_true_predicate.c) matches all 3 reference bytes in the [raw report](../research/constant-true-predicate-byteexact-report.json). `FUNC-00005090` is also complete: its [cell-pair source](../src/reconstructed/advance_cell_pair.c) matches all 35 reference bytes in the [raw report](../research/advance-cell-pair-byteexact-report.json). `FUNC-00008D00` is complete: its [conditional byte setter source](../src/reconstructed/object_byte_af.c) matches all 20 reference bytes in the [raw report](../research/object-byte-af-byteexact-report.json). `FUNC-000F2440` is complete: its [object byte/flag setter source](../src/reconstructed/object_byte_af_flags.c) matches all 30 reference bytes in the [raw report](../research/object-byte-af-flags-byteexact-report.json). `FUNC-000F2460` and `FUNC-000F24A0` are complete: their [byte-field sources](../src/reconstructed/byte_field_equals.c) match all 24 reference bytes each in the [first raw report](../research/byte-field-equals-byteexact-report.json) and [second raw report](../research/byte-field-equals-a2-byteexact-report.json). `FUNC-0000CBD0` is complete: its [packed-word source](../src/reconstructed/word_flag_update.c) matches all 25 reference bytes in the [raw report](../research/word-flag-update-byteexact-report.json). `FUNC-000F1500` is complete: its [object-flag source](../src/reconstructed/object_flag_update.c) matches all 47 reference bytes in the [raw report](../research/object-flag-update-byteexact-report.json). `FUNC-000F1590` is complete: its [object-flag clear source](../src/reconstructed/object_flag_clear.c) matches all 60 reference bytes in the [raw report](../research/object-flag-clear-byteexact-report.json). `FUNC-000E96D0` is complete: its [signed-word clamp source](../src/reconstructed/word_clamp.c) matches all 18 reference bytes in the [raw report](../research/word-clamp-byteexact-report.json). `FUNC-000BAAF0` is complete: its [nested byte-field source](../src/reconstructed/detached_byte_predicate.c) matches all 27 reference bytes in the [raw report](../research/detached-byte-predicate-byteexact-report.json). `FUNC-0009AFB0` is complete: its [range-checksum source](../src/reconstructed/range_checksum.c) matches all 48 reference bytes in the [raw report](../research/range-checksum-byteexact-report.json). `FUNC-000DA0D0` is complete: its [guarded byte setter source](../src/reconstructed/object_byte_b0.c) matches all 26 reference bytes in the [raw report](../research/object-byte-b0-byteexact-report.json). `FUNC-000DE7B0` is complete: its [type-five source](../src/reconstructed/type_five_field_matches.c) matches all 59 reference bytes in the [raw report](../research/type-five-field-match-byteexact-report.json). `FUNC-000F21F0` is complete: its [object-list counter source](../src/reconstructed/object_list_counter.c) matches all 35 reference bytes in the [raw report](../research/object-list-counter-byteexact-report.json). `FUNC-000F2220` is complete: its [object-byte source](../src/reconstructed/object_bytes.c) matches all 59 reference bytes in the [raw report](../research/object-byte-setter-byteexact-report.json). `FUNC-000F5050` is complete: its [byte-range source](../src/reconstructed/byte_in_range.c) matches all 21 reference bytes in the [raw report](../research/byte-range-byteexact-report.json). `FUNC-000F2840` is complete: its [object-item scan source](../src/reconstructed/object_item_scan.c) matches all 74 reference bytes in the [raw report](../research/object-item-scan-byteexact-report.json). `FUNC-000F7920` is complete: its [indexed-item scan source](../src/reconstructed/indexed_item_scan.c) matches all 63 reference bytes in the [raw report](../research/indexed-item-scan-byteexact-report.json). Historical naming and split attribution remain open for these functions. `D3D-001` is separate renderer work. Diagnostic exactness does not close final implementation coverage when synthetic data, stubs or predecessor context remain.

For later claims, save the [pinned OpenPopTB Direct3D export](https://raw.githubusercontent.com/iagodemacedo/OpenPopTB-MacOS/1b1c58ef33e0e45b502ec8f09301617e1098d51f/re/export_d3d/functions.tsv) at `local/functions.tsv`. The command checks both input hashes and joins the export to the local symbol registry, pilot ranges and function tasks.

```sh
mkdir -p reports
python3 -m tools.function_queue original/D3DPopTB.exe local/functions.tsv > reports/function-queue.tsv
python3 -m tools.function_queue original/D3DPopTB.exe local/functions.tsv --rva 0x0009a2f0
```

The current export provides 4,215 leads, ordered by RVA. A blank task column means no function task has been filed. Export body counts are for triage only. Code can be discontiguous, and some entries belong to CRT or exception handling. Check a lead's control flow before recording a contiguous interval. The [inventory audit](../research/function-inventory.md) records known exceptions and examples of indirect branch targets.

Claim an existing function task or add one to `tasks.json` using `FUNC-<eight-digit uppercase hex RVA>` and the lowercase canonical `function_rva` used by the inventory. Coordinate claims before editing shared ranges. In each pass record the entry evidence, exit and tail paths, calling convention and observed argument widths, dependencies and any adjacent table or padding. If a candidate will come later, record its comparison as pending. Reopen the same task for that comparison.

## Compare one function

A candidate may be linked at a different RVA. Use its build map or PDB to locate its entry and determine its full extent. Record both sizes from evidence, including any candidate-only tail. Document discontiguous code as separate intervals. Keep tables, data and padding out of the function's code ranges and account for them separately where relevant.

Save a local JSON manifest with one entry per contiguous interval. The pilot ranges show the reference fields. Add `candidate_rva` as a hexadecimal string and `candidate_size` as a positive integer in bytes for each full linked candidate interval. Then run:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate local/candidate.exe --ranges local/function-ranges.json \
  --require-exact > reports/function-result.json
```

Exit status **0** means all selected intervals are byte-identical. **2** means at least one interval differs or lacks a candidate mapping, or the manifest is empty. **1** means an input or report error. The report retains the two image hashes, resolved byte totals and differing spans with RVAs. For a strict pass, keep the command, both full range mappings, result and independently produced build inputs. If bytes differ, record the first differing RVA and the likely cause so the next pass can resume there.

Exact bytes establish equality for the compared ranges. Record behavioral traces and historical name or file attribution on their own evidence. Ask for focused review when bounds or ownership are disputed or a normalized comparison introduces an exception. Track one task per active function and keep unresolved bytes visible. The final executable check is equality with the complete pinned SHA-256.
