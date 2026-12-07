# UpdateTerrainBrightness (`0x000be230`)

Status: diagnostic byte-exact candidate; final implementation coverage still blocked by the diagnostic data-layout harness.

## Reference evidence

The pinned GOG Direct3D executable contains a contiguous **247-byte** interval at RVA `0x000be230` through `0x000be326` inclusive (VA `0x004be230` through `0x004be326`). The interval contains **76 executable instructions**. It is a leaf routine with one 16-bit stack argument; the result register is not meaningful before return, so the reconstruction is `void`.

The routine is called from the terrain scan queue-drain routine when the queued-cell flag byte is nonzero. The drain call site pushes one word-containing dword and removes four bytes after the call.

## Behavior

The argument is a packed coordinate whose low and high bytes are the two cell coordinates. The function:

1. computes the map-element index with `((w & 0xfe) << 1) | (w & 0xfe00)`;
2. reads the center height from the map element at `+4`;
3. copies the coordinate union by value, advances the copied low byte by two, and reads the east neighbor height;
4. restores the copied low byte, advances the copied high byte by two, and reads the south neighbor height;
5. computes `eastdiff = center - east` and `southdiff = south - center`;
6. evaluates `(light[2] + light[1] * southdiff - light[0] * eastdiff) / 350` using signed 32-bit multiplication and signed division by 350 (`0x15e`);
7. adds `((element byte +0xe & 0xf) + 8) << 4`;
8. clamps negative values to zero and values greater than or equal to `0x100` to `0xff`; and
9. stores the low byte into element brightness byte `+0xd`.

Observed absolute data operands:

| Address | Meaning in the reconstruction |
|---|---|
| `0x008a03e4` | map-element table base used by `lea` |
| `0x008a03e8` | center/east/south height halfwords at table offset `+4` |
| `0x00937aa8` | first light/shading vector halfword, subtracted with `eastdiff` |
| `0x00937aaa` | second light/shading vector halfword, multiplied by `southdiff` |
| `0x00937aac` | third light/shading vector halfword, added before division |

The consecutive halfword addresses are consistent with a three-element signed-short vector or tightly packed vector fields.

## Important reconstruction evidence

The winning source uses two `CellBytes` unions and an aggregate union copy:

```c
cell.w = packed;
tile = cell_ptr(cell.w);
center = tile->height;
mark = cell;
mark.b.x += 2;
```

The aggregate assignment `mark = cell` is significant. Writing only `mark.w = cell.w` lets MSVC 4.2 propagate/coalesce the copy and produces a shorter memory-increment sequence. The aggregate copy produces the reference copy-through-register sequence and the distinctive `mov al, dl; add al, 2` byte increment. No assembly or compiler-specific codegen forcing is used.

The first probe scored only 42/76 sequence-matched instructions. Signed-short height temporaries, explicit integer difference temporaries, the aggregate union copy, and treating the three light operands as consecutive halfword array elements brought the candidate to the exact reference instruction count and operation order. The remaining object-file differences were only relocation displacements.

## Diagnostic byte-exact candidate

The diagnostic uses two source files:

- [update-terrain-brightness-diagnostic.c](update-terrain-brightness-diagnostic.c) — the reconstructed function;
- [update-terrain-brightness-diagnostic-data.c](update-terrain-brightness-diagnostic-data.c) — independently defined padding and scalar/array objects that place the referenced data operands at their reference absolute addresses.

The separate data object is a harness device. It avoids MSVC/linker global-alignment padding that otherwise moves the diagnostic symbols by four bytes. It is not a reviewed data-layout claim. The function itself uses no assembly.

Build and comparison inputs from the local probe:

```sh
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT linkupd_code.c
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT linkupd_data.c
wibo local/MSVC420/bin/LINK.EXE /nologo /subsystem:console /incremental:no \
  /nodefaultlib /entry:UpdateTerrainBrightness /map:linkupd.map \
  /out:linkupd.exe linkupd_code.obj linkupd_data.obj
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/revtest/linkupd.exe \
  --ranges build/revtest/upd-byteexact-ranges.json --require-exact
```

The linker map placed `level_data` at `0x008a03e4` and the three-element halfword array at `0x00937aa8`. The comparison report is preserved in [update-terrain-brightness-byteexact-report.json](update-terrain-brightness-byteexact-report.json). It reports status `exact` for all **247/247 bytes** in `[0x000be230, 0x000be327)`, with zero unmatched reference or candidate bytes. The diagnostic source SHA-256 values are:

- function source: `4d67af5fdba11e6043532ef7c3e3b215290b38bdc4b71763d18a45731e09aca1`
- data layout source: `61fd4c421bbea03e016aadc94b3f3bf5b88f1acc24546ac59b91bb3e97b60270`
- linked candidate: `3bf105e0e494eb7e96957f763c1aa4df1226c98055d7f8dc184ecbe26e9bdfa1`

This establishes that the reconstructed operation stream can produce the reference bytes exactly under a suitable MSVC 4.2 data layout. It does not count as final implementation coverage because the exact bytes currently depend on artificial initialized padding, independent diagnostic globals, and explicit candidate range mapping.

## Neighboring brightness-area routine

The immediately preceding routine begins at RVA `0x000be0b0` (VA `0x004be0b0`) and ends before the padding at `0x000be227`. It scans a square of radius-adjusted cells and applies the same brightness calculation to each cell. Its inner loop exposes the same coordinate-copy idiom more clearly: the loop position must remain unmodified, so a copied union is advanced for east/south lookups. That neighboring evidence motivated the aggregate-copy experiment that completed this leaf reconstruction.

A close MSVC probe of that 103-instruction area routine now has the same instruction count and reproduces the entry, scan setup, arithmetic tail, loop tails, and most interior ordering. Its remaining differences are concentrated in register selection/scheduling around the neighbor index calculations. The detailed probe evidence is recorded in [update-terrain-brightness-area.md](update-terrain-brightness-area.md). It is a strong next reconstruction claim together with the small routine at `0x000bdff0` and the large queue-drain routine at `0x0004df40`.
