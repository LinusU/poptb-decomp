# Reload terrain (`0x000bd170`)

Status: **byte-exact** — 188/188 bytes verified raw in the joint `bd820` harness
together with the five resource-module functions (1456/1456 bytes total).
Evidence: [reload-terrain-byteexact-report.json](reload-terrain-byteexact-report.json),
diagnostic source [reload-terrain-diagnostic.c](reload-terrain-diagnostic.c).

## Shape

`ReloadTerrain(void)` is the mode-2 terrain reload entry point, immediately
preceding `InitTerrain` (`0x000bd230`, mode 3). It:

1. sets the mode byte `0x5d45a8` to 2 (same variable serves as shutdown flag);
2. if flags bit 4 set, frees the entity tables and clears bit 4 (memory-form `and`, unlocked by the TU-predecessor idiom);
3. calls `LightingResources(1)`, `TerrainResources(0)`, `ResourceInit(1)`;
4. if flags bit `0x100` clear (tested as byte at flags+1), allocates the 0x10000
   shade-index buffer and reloads it through the open/read path, output path
   buffer at `0x5d45dc`, then sets bit `0x100` (memory-form `or`);
5. calls `fn_42af10`.

The probe matched 46/46 instructions on the first attempt; every initial diff
was a relocation artifact.

## Harness discoveries this round

- **MSVC 4.2 `.data` array footprints**: arrays of size ≤ 4 align/round to 4
  bytes; larger arrays align/round to **8** (measured: 1→4, 4→4, 5→8, 9→16,
  16→16, 17→24, 20→24, 112→112). Byte scalars occupy a full dword slot.
- Consequently arrays can only start at 8-aligned positions (size > 4), so the
  output path buffer at `0x5d45dc` (mod 8 = 4) is unreachable as a standalone
  array. It is instead referenced as `strings_5d45f0 - 0x14` — MSVC folds the
  negative constant into the displacement, exactly like positive offsets.
- The quantization oscillation in pad feedback is diagnosed by exact analytic
  footprint computation; pinning pad sizes beats feedback whenever the target
  layout is fully determined.

## Reference facts

- Mode byte/shutdown flag `0x5d45a8` values: 1 = shutdown, 2 = reload, 3 = init.
- Output path buffer `0x5d45dc`–`0x5d45ef` (20 bytes, ends exactly where the
  packed string region begins at `0x5d45f0`).
