# ScanTerrainCells wrapper (`0x0004e850`)

Status: diagnostic byte-exact candidate; final implementation coverage still blocked by the harness filler layout.

## Reference evidence

The pinned GOG Direct3D executable contains a 15-byte thunk at RVA `0x0004e850` through `0x0004e85e` inclusive (VA `0x0044e850` through `0x0044e85e`), preceded by `int3` padding after the queue-drain routine and followed by one `int3` byte before [ObjectTerrainHeight](object-terrain-height.md) at `0x0004e860`.

The thunk pushes `1`, `0x40`, and `0`, calls the byte-exact [TerrainCellScan](terrain-cell-scan.md) at `0x0044ddf0`, removes the three outgoing arguments with `add esp, 0xc`, and returns. In C:

```c
void ScanTerrainCells(void)
{
    TerrainCellScan(0, 0x40, 1);
}
```

The arguments are consistent with a scan of the full map: origin packed cell zero, side length `0x40` (64 cells, the compressed-coordinate dimension), and step/radius one. The three immediate pushes are 32-bit, so the parameter types may be any int-sized signed or unsigned types.

## Diagnostic byte-exact candidate

The diagnostic source is preserved in [scan-terrain-cells-diagnostic.c](scan-terrain-cells-diagnostic.c). It places a `TerrainCellScan` stub exactly `0xa60` bytes before the thunk — the reference relative call distance — using a filler function whose padding calls cannot be constant-folded. Those are harness devices, not final source-layout claims. No assembly is used.

Build and comparison inputs from the local probe:

```sh
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT scanwrap.c
wibo local/MSVC420/bin/LINK.EXE /nologo /subsystem:console /incremental:no \
  /nodefaultlib /entry:ScanTerrainCells_4e850 /map:scanwrap.map \
  /out:scanwrap.exe scanwrap.obj
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/revtest/4e850/scanwrap.exe \
  --ranges build/revtest/4e850/ranges.json --require-exact
```

The comparison report is preserved in [scan-terrain-cells-byteexact-report.json](scan-terrain-cells-byteexact-report.json). It reports status `exact` for all **15/15 bytes** in `[0x0004e850, 0x0004e85f)`, with zero unmatched reference or candidate bytes.

No final implementation coverage is claimed because the exact call displacement currently depends on the diagnostic filler layout.
