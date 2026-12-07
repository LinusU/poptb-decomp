# UpdateTerrainObjectArea (`0x000bdd40`)

Status: characterized; full linked raw comparison recorded, not byte-exact. The semantic reconstruction is tracked in [`src/reconstructed/terrain_object_area.c`](../src/reconstructed/terrain_object_area.c).

## Reference evidence

The pinned GOG Direct3D executable contains the routine at RVA `0x000bdd40` (VA `0x004bdd40`). It runs through RVA `0x000bdfdb` with the shared epilogue at `0x000bdfe0`–`0x000bdfe7` (`pop ebp/edi/esi/ebx; add esp,0x10; ret`), followed by eight `int3` padding bytes before `UpdateTerrainObject` at `0x000bdff0`. About **185 executable instructions**.

The routine receives a packed cell coordinate (`esp+0x24` after pushes) and a signed 16-bit radius (`esp+0x28`). It is the area-scan combination of the brightness update and the object update, structured as **two sequential square scan loops** over the same `side = radius * 2 + 1` square:

1. **Brightness scan** (`0x4bdd9a`–`0x4bdeb8`): inlines the entire [UpdateTerrainBrightness](update-terrain-brightness.md) leaf computation — compressed map-element index, center/east/south heights through the union-copy mutation idiom, light vector arithmetic `/350`, shadow nibble `+8 << 4`, clamp, brightness store at `+0xd`. The constant `2` is held in `cl`; the row counter is memory-resident at `esp+0x1c`; the inner counter is register-resident in `esi`. Scan positions live in the copy at `esp+0x14`, the row-start copy at `esp+0x12`, and the neighbor working copy at `esp+0x16` (with the `esp+0x10` slot as an intermediate copy).

2. **Object scan** (`0x4bdebe`–`0x4bdfd5`): recomputes the start coordinate from the arguments, then scans the same square inlining the [UpdateTerrainObject](update-terrain-object.md) logic per cell — but additionally guarded per-cell by `cmp byte [0x5d45a8], 3` / `jne skip` even though the function entry already tested the same global. The inline copy matches the corrected object semantics exactly: halved coordinates (`shr` of each byte), the object-index table read `y*128+x`, the conditional record bit-clear/increment, the bit-interleaved offset plus `object_base_offset`, the union-passed-by-value renderer dispatch on `terrain_flag & 4` (constant `4` hoisted in `ebp`), and the occupancy store using the memory-resident halved `y` reloaded after the calls (`esp+0x24` after the two pushes = the `esp+0x1c` backup). The offset term order here is **x-high, x-low, y-high, y-low** — observe `and ecx,0x1f`/`and eax,-0x20` adjacent at `0x4bdf5a`–`0x4bdf67` — which differs from the standalone function's x-high/y-high/x-low/y-low order, further evidence that MSVC 4.2 term evaluation order is context-sensitive rather than source-form-determined.

The routine ends with `call 0x4206d0` before the epilogue — a terrain flush/invalidate notification after the area update.

Entry guard: `cmp byte [0x5d45a8], 3` / `jne epilogue` at `0x4bdd43`–`0x4bdd4e`.

## Current probe

The independently written C probe is [update-terrain-object-area-probe.c](update-terrain-object-area-probe.c). It uses no assembly. Its MSVC 4.2 `/O2 /MT` object has **183 instructions versus the reference 185** — the operation inventory is close. With object relocation operands treated as equivalent, **73/183 positions** match directly and the first **30 instructions match exactly**, covering the entry guard, radius/side arithmetic, the doubled-radius start-coordinate subtraction, and the scan-frame initialization including the correct union-copy frame layout (`esp+0x10` intermediate, `esp+0x12` start, `esp+0x14` position, `esp+0x16` neighbor). This is **not** a byte-equality claim.

A key structural result: the brightness scan requires the same intermediate working-copy idiom as the leaf and the standalone area routine — `cell = pos` first, then `mark = cell` — reproducing the reference's double copy through the `esp+0x10` slot. Introducing it raised the positional score from 27 to 73 and extended the exact prefix from 21 to 30 instructions. The residual mismatches from instruction 30 onward are dominated by MSVC 4.2 scheduling noise (independent zeroing, copy, mask and mutation instructions in different orders) plus register-allocation differences consistent with the documented plateaus of the neighboring routines.

## Significance for the module

This routine is the immediate binary predecessor of `UpdateTerrainObject` and the strongest candidate for the translation-unit context that governs the object function's exact register allocation and offset-term evaluation order. The synthetic predecessors used in the byte-exact object diagnostic are substitutes for this missing context. Reconstructing this routine byte-exact — most likely together with the brightness leaf/area routines and the object function in one translation unit — is the keystone for final implementation coverage of the whole terrain update module at `0x000bdd40`–`0x000bf8xx`.

## 2026-12-07 linked follow-up

The semantic reconstruction is now checked into [`src/reconstructed/terrain_object_area.c`](../src/reconstructed/terrain_object_area.c). Two corrections were established in this pass:

- `terrain_flag_895da8` must be read as a **dword**. The reference hoists `mov ebp,4` and emits `test dword ptr [0x895da8],ebp`; a byte declaration produces a different immediate test and perturbs allocation.
- The object-record mask is `~2` (`and ...,-3`). The original probe's mask was correct; an intermediate `~3` variant was rejected.

The checked-in source independently reproduces **184 candidate instructions versus 186 reference instructions**, **82/186 normalized positions**, and the **30-instruction exact prefix**. The linked diagnostic uses reference-address data, a contiguous initialized data area, empty renderer/flush stubs and filler functions. It is therefore evidence about the instruction stream, not final implementation coverage.

Searches preserved as negative results:

- 120 brightness-local declaration permutations: best 73/183, no improvement over the original probe.
- 24 object-local declaration orders crossed with `int`/`short`/`long` index types: `short` reaches 186/186 instructions and 96 positions, but changes the required immediate sign extension into a later `movsx` and worsens the operation stream; it was not promoted.
- 120 declaration permutations after switching the inline object copy to the first cell union: best 64/184.
- 120 randomized/simple translation-unit predecessors: best 88/184 with the same 30-instruction prefix. Sixteen trivial predecessors reproduce that mode.
- `__inline` brightness/object helpers, early-copy difference formulations, all-`int` height locals, row-update reordering, and comma-form loop tails did not produce an exact or semantically preferable result.

The full linked raw report is preserved in [update-terrain-object-area-linked-report.json](update-terrain-object-area-linked-report.json). The final diagnostic candidate used the 16-trivial-predecessor allocation mode (88/184 normalized positions); the linker omitted those unreferenced predecessors but retained their codegen influence. The comparison covered the complete reference interval `[0x000bdd40,0x000bdfe8)` (424 bytes) and the complete candidate function through its `ret` at candidate RVA `0x000011a2` (675 bytes):

```text
status: different
matched_bytes: 280
unmatched_reference_bytes: 144
unmatched_candidate_bytes: 395
candidate_sha256: d22d75222fd4a7f951fc69570da0fb2cfcb570aa1b5f79e35793d0a436159395
```

The 395 unmatched candidate bytes comprise 144 differing in-range bytes and a 251-byte candidate-only tail. The first difference is the entry guard's branch displacement at reference RVA `0x000bdd50`; later differences include brightness scheduling/allocation, the inline object index chain, and call targets. Command:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/objarea/linked.exe --ranges build/objarea/ranges.json \
  --require-exact
```

Exit status was **2**, as required for a non-exact result. The checked-in semantic source SHA-256 is `55268570d9e2976fba399d7a5543f5d2a3f8e59644bc84d4835f17818a214345`. Its unmatched spans remain visible; no normalized or call-masked result is presented as raw equality.

## Stack-frame reconstruction follow-up

A four-union `ScanFrame` now records the observed layout directly: `cell` at `esp+0x10`, `start` at `esp+0x12`, `pos` at `esp+0x14`, and `mark` at `esp+0x16`. This was checked from the compiled instructions, not assumed from C layout rules. Reusing `frame.cell` in the object loop reproduces the reference's `[esp+0x10]` copy without moving the other slots. The checked-in source now independently scores **90/186 normalized positions** with the same 30-instruction prefix (184 candidate instructions).

The rebuilt full linked diagnostic is recorded in [update-terrain-object-area-frame-report.json](update-terrain-object-area-frame-report.json). It again covers 424 reference bytes and the complete 675-byte candidate function, with **280 matched, 144 unmatched reference, and 395 unmatched candidate bytes** (exit 2). Candidate SHA-256: `9492f2a5e5560d70dc34c587fbf78616bb3edcd49e9b916280a79f6d1efe1d29`. Source SHA-256: `fc832844bd9d368a4f26756a14c4cabbac382e89e489761e8108f9df90cabfad`. The raw byte count is unchanged from the earlier layout, but the stack-slot and object-copy mismatches are resolved and the normalized score rose from 82 to 90.

Additional negative results from this pass:

- Block-scoped per-loop unions fixed the object copy but moved `start`/`pos`; the explicit frame was needed to keep all four slots stable.
- 120 brightness declaration permutations and 32 height/difference type combinations did not change the 90-position plateau.
- 200 randomized/simple predecessors did not exceed 90 positions with the frame layout.
- `register` declarations, object-only `__inline` helpers, block-scoped brightness locals, and ten countdown-loop formulations did not reproduce the remaining allocation.
- A `short` object-index temporary reached 186 instructions and 93 positions, but introduced 16-bit index arithmetic and an extra sign extension; it was not promoted.
- An early-copy brightness variant reached 100 positions, but compiled the east difference as a 16-bit subtraction. That is not equivalent to the reference's 32-bit subtraction and was rejected.
- `/Ox` reached 186 instructions but appended two non-reference padding instructions after `ret`; `/O1`, `/Ob0`, `/Ol-`, `/G5`, `/Oa`, and `/Ow` were worse.

## Halved-y width follow-up

A 36-case coordinate-type survey found that declaring the halved `y` coordinate as `unsigned char` is semantically valid (the packed byte is shifted right once, so its range is 0–127) and reaches **186/186 instructions with 101/186 normalized positions**. The checked-in source now uses that type and independently reproduces the result. The object-table pointer is loaded separately, as in the reference; the remaining chain difference is `edx` versus `eax` for the computed index.

The rebuilt linked diagnostic is [update-terrain-object-area-ybyte-report.json](update-terrain-object-area-ybyte-report.json). It covers the same 424-byte reference interval and the complete 683-byte candidate function: **280 matched, 144 unmatched reference, and 403 unmatched candidate bytes**, exit 2. Candidate SHA-256: `4d55d3dbf67700b0886c774f9ece50ba8ca005aa391b575792efa24028fe9f81`. Source SHA-256: `c01e115dc40e1c299459ff1a0d62a12fabdac659cfb6ccb4324137f594195a86`.

Further negative results: 120 brightness declaration permutations with the byte-wide `y`, eight equivalent `y` extraction forms, eight table-index expression forms, `register` qualifiers, pointer qualifiers, integer/pointer/double-pointer/array-pointer table declarations, and 24 offset-term permutations did not exceed 101 positions. A double-pointer table declaration reached 108 positions but added an invalid second dereference, so it was rejected. The 100-position 16-bit brightness near-miss remains rejected.

## Expression-structure follow-up

The 101-position plateau survived another set of structurally different probes:

- 19 coordinate-order/index-temporary forms with byte-wide `y` all remained at 101 positions or worse.
- 10 further constant-suffix and widened-coordinate index forms also remained at 101 positions or worse.
- Three local-array formulations for the brightness heights/differences did not improve on 101 positions.
- All 63 subsets of block-scoped brightness local declarations compiled successfully and remained at 101 positions.
- Seven brightness-loop `for`/countdown alternatives were worse (best 97/186); none preserved the reference allocation.
- 12 sequential/factored offset-accumulation forms canonicalized to the same instruction stream.
- 32 height/difference type combinations with byte-wide `y` did not change the result.
- Real predecessor contexts built from the terrain-lighting loader, palette-fade generator and shade-table update, in all seven non-conflicting combinations, also remained at 101 positions.
- 108 completed randomized-predecessor objects with byte-wide `y` were rescored after the longer survey stalled; none exceeded 101 positions.
- Signedness changes that preserved the observed loads (`short center`) were identical; unsigned radius was worse.

One safe alternate formulation is preserved as a negative result: deferring the east-difference subtraction until after the south-height load reaches a longer **43-instruction prefix** and allocates the east difference/divisor to `ebx` like the reference, but scores only 64/185 overall because it changes the neighbor-index schedule and light-expression allocation. It was not promoted.

## Next steps

- Iterate on loop-structure details: the reference inner loops are `do/while`-shaped with the `cols` test inside, the row counter memory-resident in the brightness scan but register-resident (`edi`) in the object scan.
- The brightness scan uses `cl` for the increment constant, implying the compiler keeps constant `2` in `cl` across the loop — matching the standalone brightness-area routine.
- Match the per-cell `terrain_mode` re-test inside the object scan (present in the probe).
