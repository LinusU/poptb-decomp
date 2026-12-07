# Terrain cell-scan invocation (`0x0004e850`)

Status: diagnostic byte-exact candidate; no final implementation coverage claimed. The descriptive names `TerrainCellScan` and `InvokeFullTerrainCellScan` are provisional PC-side names, not recovered original symbols.

## Reference evidence

The pinned GOG Direct3D executable contains a 15-byte leaf-call wrapper at RVA `0x0004e850` through `0x0004e85e` inclusive. One `int3` padding byte follows before the object-aware terrain-height function at `0x0004e860`.

The instruction stream is:

```text
push 1
push 0x40
push 0
call 0x0044ddf0
add esp, 0xc
ret
```

Under the observed cdecl ABI this is a call equivalent to `TerrainCellScan(0, 0x40, 1)`, with result discarded. The target at `0x0004ddf0` is the recursive cell-scan routine that also invokes the large queue-drain routine at `0x0044df40`. The target is `0xa60` bytes before the wrapper in the reference image, so the call displacement is part of the raw evidence.

## Diagnostic byte-exact candidate

The diagnostic probe is preserved in [terrain-cell-scan-invoke-diagnostic.c](terrain-cell-scan-invoke-diagnostic.c). Its wrapper itself is the human-readable C shape above. The large scan body is currently represented by artificial diagnostic filler so that the linked call target is exactly `0xa60` bytes before the wrapper; six tiny filler functions are additionally forced into the diagnostic link with `/include` to reproduce the final alignment. Those filler bytes are harness devices, not implementation claims. No assembly is used.

Build and comparison inputs from the local probe:

```sh
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT thunkdiag2.c
wibo local/MSVC420/bin/LINK.EXE /nologo /subsystem:console /incremental:no \\
  /nodefaultlib /entry:InvokeFullTerrainCellScan \\
  /include:_thunkfill0 /include:_thunkfill1 /include:_thunkfill2 \\
  /include:_thunkfill3 /include:_thunkfill4 /include:_thunkfill5 \\
  /map:thunkdiag2.map /out:thunkdiag2.exe thunkdiag2.obj
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \\
  --candidate build/revtest/thunkdiag2.exe \\
  --ranges build/revtest/thunk-candidate-ranges.json --require-exact
```

The comparison report is preserved in [terrain-cell-scan-invoke-byteexact-report.json](terrain-cell-scan-invoke-byteexact-report.json). It reports status `exact` for all **15/15 bytes** in `[0x0004e850, 0x0004e85f)`, with zero unmatched reference or candidate bytes. The diagnostic source SHA-256 was `0f20b2112c5f10184e5a3437691dc9ead7229775fe9e66524e8a34ef9a090b4e`; the linked candidate SHA-256 was `231237bc6ebae0bd9bf34390ec9103775950602f232df9cd61cc1124df36b40d`.

This proves the wrapper operation stream and call displacement. Final coverage requires reconstructing the real scan routine at `0x0004ddf0`, the queue-drain routine at `0x0004df40`, and their translation-unit/layout context.
