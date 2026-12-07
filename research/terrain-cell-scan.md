# Terrain cell scan (`0x0004ddf0`)

Status: diagnostic byte-exact candidate; final implementation coverage still blocked by the harness data layout and drain stub.

## Reference evidence

The pinned GOG Direct3D executable contains a contiguous **327-byte** interval at RVA `0x0004ddf0` through `0x0004df36` inclusive (VA `0x0044ddf0` through `0x0044df36`). Nine `int3` padding bytes follow before the queue-drain routine at RVA `0x0004df40`. The scan interval contains 88 executable instructions.

Observed ABI:

- Three stack arguments are used.
- The first is a 16-bit packed coordinate copied as a word.
- The second is sign-extended as a 16-bit signed radius or scan width.
- The third is consumed as a byte flag/value, although a full dword stack slot is reloaded for the recursive call.
- The result register is not meaningful before return; the function behaves as `void`.

## Data and control-flow facts

The function computes `side = radius * 2 + 1` as a 32-bit integer. It copies the packed input coordinate, subtracts the low byte of `radius * 2` from both coordinate bytes, and scans a square diamond-stepped region whose rows and columns both use `side` iterations. Coordinates advance by two in the low byte within a row; at the end of a row the low byte is reset from the saved start coordinate and the high byte advances by two.

The scan uses these absolute data operands in the reference image:

| Address | Meaning in the reconstruction |
|---|---|
| `0x0068c6d0` | scan/occupancy test counter |
| `0x0068c6d8` | 128 by 128 byte occupancy grid |
| `0x006906d8` | queued-cell count |
| `0x006906dc` | occupied-cell/conflict counter |
| `0x006906e0` | 1024 queued-cell flag bytes |
| `0x00690ae0` | recursive scan guard byte |
| `0x00690ae8` | 1024 queued packed-coordinate words |

For each cell the function increments the test counter, computes grid coordinates as `[pos.y >> 1][pos.x >> 1]`, and tests the occupancy byte. If the byte is zero it stores the packed coordinate and the third-argument byte at the current queue count, increments the queue count, and marks the corresponding grid byte as one. Otherwise it increments the conflict counter. The queue-count global is written back after every cell. When it reaches `0x400`, the function calls the drain routine at `0x0004df40` and reloads the count.

After the scan, if the radius argument is `0x40`, the function drains the queue. If the guard byte is zero, it sets the guard, recursively calls itself with the same three argument dwords, and clears the guard. The purpose of this second scan is not yet established.

## Source-form evidence

The diagnostic probe in [terrain-cell-scan-diagnostic.c](terrain-cell-scan-diagnostic.c) is small enough to audit. Two source-level facts were decisive:

1. Treating the occupancy object as a two-dimensional `BYTE grid[128][128]` and indexing it as `grid[y >> 1][x >> 1]` reproduces MSVC 4.2's reference register allocation and address calculation order. Equivalent manually flattened arithmetic did not.
2. The inner-loop decrement must precede the coordinate-byte increment in source order. With `cols--; pos.x += 2;`, MSVC emits the reference's `add`, `dec`, `test`, `jne` tail. Reversing those statements lets the compiler branch directly on the `dec` flags and omits the reference `test`.

Unlike several neighboring probes, this function did not require a synthetic preceding function. The isolated MSVC 4.2 `/O2 /MT` compile already reproduces all 88 instructions in order; the remaining object-file differences before linking were only relocation operands.

## Diagnostic byte-exact candidate

The diagnostic source uses independently defined global objects plus an initialized padding array so the linker places the data operands at the reference absolute addresses. This is a harness device, not a reviewed data-layout claim. `DrainTerrainCellScan` is an empty stub; linker alignment places it exactly `0x150` bytes after `TerrainCellScan`, matching the reference relative call layout, but its real implementation remains unreconstructed. The candidate function itself is linked at RVA `0x1000` and compared through the explicit candidate mapping. No assembly is used.

Build and comparison inputs from the local probe:

```sh
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT linkscan_init2.c
wibo local/MSVC420/bin/LINK.EXE /nologo /subsystem:console /incremental:no \
  /nodefaultlib /entry:TerrainCellScan /map:linkscan_init2.map \
  /out:linkscan_init2.exe linkscan_init2.obj
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/revtest/linkscan_init2.exe \
  --ranges build/revtest/scan-byteexact-ranges.json --require-exact
```

The comparison report is preserved in [terrain-cell-scan-byteexact-report.json](terrain-cell-scan-byteexact-report.json). It reports status `exact` for all **327/327 bytes** in `[0x0004ddf0, 0x0004df37)`, with zero unmatched reference or candidate bytes. The diagnostic source SHA-256 is `3694f5e24e9359b62070cc9a664a6309aaa110a906d59b24ee0020d25ada0ad3`; the linked candidate SHA-256 is `135049986eba7b181a95f4f674146c1b8400a71598a80891441ec721bd357dcd`.

This establishes that the reconstructed operation stream can produce the reference bytes exactly under a suitable MSVC 4.2 data and call layout. It does not yet count as final implementation coverage because the exact bytes depend on artificial initialized padding, independent diagnostic globals, an empty queue-drain stub, and explicit candidate range mapping.

## Recommended next claim

Reconstruct the queue-drain routine at RVA `0x0004df40`. Its detailed characterization is now recorded in [terrain-queue-drain.md](terrain-queue-drain.md). It is the real adjacent call target for this scan, is already referenced by the exact diagnostic, and should provide the translation-unit/context evidence needed to replace the empty stub. The scan's data layout also gives direct offsets and sizes for the occupancy grid, queue, counters and guard used by that drain routine.
