# ScanSeed (0x0004ddf0-0x0004df36, 326 bytes) — RESOLVED DUPLICATE

**This function is `TerrainCellScan`, already reconstructed byte-exact** — see
[terrain-cell-scan.md](terrain-cell-scan.md) and
[terrain-cell-scan-byteexact-report.json](terrain-cell-scan-byteexact-report.json).
The two notes were written from opposite ends of the scan pipeline before the identity
was recognized. The union-copy idiom hypothesis in the probe notes below is confirmed
by the byte-exact diagnostic. This note is preserved for the independent semantics
write-up; the probe state is obsolete.

# ScanSeed (0x0004ddf0-0x0004df36, 326 bytes)

The scan-conversion seed routine for the terrain ring-scan pipeline — the caller-side counterpart of the
characterized queue drain at `0x0004df40` (which it calls mid-loop and at the tail).

## Semantics (from the reference instruction stream)

- Args: `packed` center coordinates (byte pair, halved units as in the renderer family), `radius`, `tag`.
- Scan width `w = 2*radius + 1`; start corner `u0/v0` = center bytes minus `2*radius` — a square spiral-fill
  over `(2r+1)^2` cells in halved coordinate units.
- Nested row/col scan loop. Per cell:
  - `cellv = (v & 0xfe) << 6` — row stride 64 in the visited grid; `cellu = u >> 1`.
  - `scan_metric_68c6d0++` — counts scanned cells.
  - If the cell at `cell_grid_68c6d8` is unvisited: enqueue packed uv into `scan_queue_690ae8` (stride-1 SHORT
    queue) with a parallel byte tag in `queue_tags_6906e0`, increment queue count, mark cell visited.
    Else `skip_count_6906dc++`.
  - Queue count stored back every iteration; when it reaches exactly `0x400`, `QueueDrain` is called inline
    and the count reloads.
- Loop advance: `u += 2` per column (2 halved units = 1 cell); rows advance `v += 2` with `u` reset to `u0`.
- Tail: if `radius == 0x40`, drain once more, then — guarded by `recursion_guard_690ae0` byte — recurses once
  with identical arguments. The guard byte is set before and cleared after the recursive call (exactly-once
  reentry: the recursive call sees the guard set and does not recurse further).

## Probe state

`build/revtest/scanseed/seedprobe.c` — first structural probe compiles to 89 vs 88 instructions, so the
operation inventory is close, but positional match is near zero: the function uses the packed-union copy
idiom of the renderer family (`union CellBytes` with byte members at frame slots `esp+0x12`-`esp+0x17`),
not the independent byte variables the first probe uses. The union-copy restructure (`union CellBytes` start/cell/work copies) improved the probe to a
7-instruction exact prefix (9/88 positional) — confirming the family idiom applies here too. Remaining work:
loop-form and allocation iteration as documented for the area-scan in `research/update-terrain-object-area.md`.

## Notes

- Data symbols: `scan_count`/`skip_count` at `0x6906d8`/`0x6906dc`, recursion guard at `0x690ae0`,
  queue tags at `0x6906e0` (parallel array interleaved before the queue), scan queue `0x690ae8`,
  metric `0x68c6d0`, visited grid `0x68c6d8` (64-byte rows — consistent with the 64x64 terrain cell grid).
- `FUNC-0004DDF0` task exists; the queue drain `0x0004df40` it depends on is characterized in earlier notes.
