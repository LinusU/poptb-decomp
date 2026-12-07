# UpdateTerrainObjectArea (`0x000bdd40`)

Status: characterized; first full reconstruction probe written, not yet allocation-matched.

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

## Next steps

- Iterate on loop-structure details: the reference inner loops are `do/while`-shaped with the `cols` test inside, the row counter memory-resident in the brightness scan but register-resident (`edi`) in the object scan.
- The brightness scan uses `cl` for the increment constant, implying the compiler keeps constant `2` in `cl` across the loop — matching the standalone brightness-area routine.
- Match the per-cell `terrain_mode` re-test inside the object scan (present in the probe).
