# Terrain quad renderers — RVA 0x000bee20 and 0x000bf1b0

Status: characterized at instruction level; no probe reconstruction yet.

These two routines are the only call targets of `UpdateTerrainObject` at RVA `0x000bdff0` (see [update-terrain-object.md](update-terrain-object.md)), which dispatches between them on byte `0x00895da8 & 4`. Both take `(unsigned short packed_cell, long offset)` on the stack and both are fixed-point software rasterizers that draw one terrain mesh quad (8×8 output pixels) using the halved-coordinate terrain cell grid.

## Shared structure

Both functions open with the same four-fold neighbor-height evaluation, using the exact `cell_index(w) = ((w & 0xfe) << 1) | (w & 0xfe00)` idiom documented in [update-terrain-brightness.md](update-terrain-brightness.md): the packed cell word is ANDed `0xfe`, doubled, ORed with the `0xfe00` bits, scaled by 4 (`lea`/`mov` with `4*eax`) and used as a byte offset into the `LandPos` array. Per corner:

- `movsx` signed halfword height at cell `+4`, plus `0x4b` (75).
- If the cliff byte at cell `+0xa` is nonzero, another `0x4b` is added.
- The result is clamped to at most `0x3fe` (signed `jle`).

The four corners are the cell itself, east (`x+2`), south (`y+2`), and south-west (`x-2` after the y step), matching the neighbor order used by `UpdateTerrainBrightness`. Corner values live in the frame at repeating offsets and feed fixed-point interpolants:

- Differences are shifted `<< 0xd` (×8192) for edge interpolation; the diagonal correction term is `sar 3` (an eighth, matching the 8-pixel edges).
- Corner bases are shifted `<< 0x10` — 16.16 fixed-point heights.
- The outer loop runs 8 rows (`mov dword [esp+..], 8`), the inner loop 8 pixels, with per-pixel edge stepping and per-row stepping of the interpolation accumulators.

Inner loop shading (both functions): a signed byte texel fetch (`movsx ebx, byte [ecx]`), a signed halfword table fetch indexed by the fixed-point height high bits (`movsx edi, word [edi + 2*ebp]` — the same table idiom as the light-vector/index tables), integer multiply, arithmetic shifts, sum clamped to `0..0xff` using the `test bh, bh`/`jge` sequence, then a final palette-style byte lookup `mov bl, [ebx + ebp]` and a byte store to the output buffer at `edx`. Per-row the output pointer advances `0xf8` (248) and the texel source advances `0x3e0` (992), consistent with drawing an 8-wide strip into wider buffers.

## Differences

`0x000bee20` (RVA `0x000bee20`, frame `0x60`, about 254 instructions ending with `ret` then seven `int3` pad bytes before `0x000bf1b0`):

- Reads the byte at cell `+0` low bits only implicitly; no brightness byte load.
- Uses `and al, 0xe; shr al, 1` on both packed coordinate bytes to derive the texel fetch base — the low nibble of the unhalved coordinate selects sub-cell texture position, consistent with the bit-interleaved offset computed by the caller `(x & 31) * 8 + (y & 31) << 11` terms.

`0x000bf1b0` (RVA `0x000bf1b0`, frame `0x80`):

- Additionally loads the brightness byte at cell `+0xd` — the byte written by `UpdateTerrainBrightness` — into the shading accumulation, so this variant applies the precomputed terrain brightness.
- Tests bit `0x8` of the cell flags byte at `+0` and selects `0x20` versus `0` into a shading base term.
- Otherwise the same fixed-point interpolator structure.

## Interpretation

These are the two terrain-quad drawing routines behind the `UpdateTerrainObject` dispatch: the flag at `0x00895da8 & 4` selects between a brightness-aware variant (`0x000bf1b0`, when the bit is clear — the `je` in the caller jumps to `0x000bf1b0` on zero) and the plain variant (`0x000bee20`). The caller's bit-interleaved `offset` argument is the destination buffer offset for the 8×8 quad: `(x & ~31) << 11 | (y & ~31) << 13 | (x & 31) * 8 | (y & 31) << 11` decomposes screen/texture tiling by 32-cell blocks, and the global `0x005d45b0` adds the buffer base.

## Reconstruction notes for the next claim

- The four neighbor evaluations are copy-paste-like repeated basic blocks with only the coordinate mutation (`+2`, `+2`, `-2`) differing — in source this is almost certainly the same union byte-mutation idiom (`mark.b.x += 2` etc.) as `UpdateTerrainBrightness`, which required the aggregate union copy `mark = cell` for byte exactness.
- The fixed-point interpolation with `<< 0xd` edges, `sar 3` diagonal terms and `<< 0x10` bases, the 8×8 loop nest, and the clamp idiom are strong structural constraints for probe construction.
- These functions are the natural translation-unit neighbors of `UpdateTerrainObject`; reconstructing them first should supply the real context needed for its `ecx`-allocation mismatch, since they use `ecx`/`edx` in exactly the byte-extraction positions that `UpdateTerrainObject` does not.
