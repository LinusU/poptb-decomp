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

## Detailed fixed-point semantics of 0x000bee20

Instruction-level decode of the full interval (annotated disassembly in local file `build/revtest/bee20-full.txt`):

### Corner evaluation, repeated four times

Each corner block copies the running position word into `esp+0x10`, recomputes the cell index, and reads three attributes:

- `brightness` — byte at cell `+0xd`, zero-extended into a frame dword (`esp+0x30/38/3c/34` for corners 1/2/3/4).
- `height` — signed halfword at cell `+4`, plus `0x4b`; if the cliff byte at `+0xa` is nonzero another `0x4b` is added; clamped to `0x3fe` maximum with signed comparison (`esp+0x14/1c/20/18`).
- `cliff` — the byte at `+0xa` itself, zero-extended (`esp+0x40/48/4c/44`).

The position mutations between blocks are byte operations on the copied union: corner 2 adds `+2` to the low byte (east), corner 3 adds `+2` to the high byte (south), corner 4 subtracts `2` from the low byte (south-west). This is the same union byte-mutation idiom as `UpdateTerrainBrightness`.

### Interpolation setup

For each of the three attributes `A` (brightness, height, cliff), with corners c1 (origin), c2 (east), c3 (south-east), c4 (south-west):

```
edge_vertical   = (c4 - c1) << 13        # y-edge step per row, 13 fraction bits
edge_horizontal = (c2 - c1) << 13        # x-edge step per pixel
diagonal        = (((c3 - c4) << 13) - edge_horizontal) >> 3   # signed /8 edge correction per row
base            = c1 << 16               # 16.16 fixed accumulator seed
```

Brightness uses frame slots `esp+0x10/0x24/0x64/0x54`, height `esp+0x60/0x28/0x68/0x58`, cliff `esp+0x14/0x2c/0x6c/0x5c`. The `<< 13` steps with 16.16 accumulators mean each accumulator receives `step << 3` per pixel — consistent with 8-pixel edges covering the full `<<16` difference.

### Texture coordinate

From the packed argument bytes: `ty = (high & 0xe) >> 1`, `tx = (low & 0xe) >> 1`; the texel pointer seed is `(ty << 8 | tx) << 5` plus the dword global `0x005d45d0` — i.e. `ty * 8192 + tx * 32`, a 1024-byte-row texture indexed in 4-byte units (the inner loop advances the pointer by 4 per pixel and by `0x3e0` per row, 0x400-row stride net).

### Inner loop, per pixel (8 per row, 8 rows)

```
hi     = height_acc >> 16                       (arithmetic)
texel  = (signed char)*texptr
light  = ((short *)0x005d45b8)[hi]              sign-extended
prod   = light * texel
prod   = (prod & 0xfffffc03) >> 2               arithmetic; equivalent to (prod >> 10) << 8
frac   = (height_acc & 0xffff00ff) >> 8         arithmetic; equivalent to hi << 8
prod  += frac
shade  = (texel >> 2) + (brightness_acc >> 16)  arithmetic shifts
clamp shade to [0, 0xff] via the test-bh fast path:
    if ((shade & 0xff00) != 0) shade = shade < 0 ? 0 : (shade > 0xff ? 0xff : shade)
shade += prod
pix    = ((byte *)0x005d45c8)[shade]
block  = ((cliff_acc >> 0x12) << 7)             cliff fixed-point bits 18+ select 128-entry blocks
pix    = ((byte *)0x005d45cc)[pix + block]
*outptr++ = pix                                 edx pre-incremented, stored at -1
texptr += 4
height_acc     += edge_horizontal_height        (esp+0x28)
brightness_acc += edge_horizontal_brightness    (esp+0x24)
cliff_acc      += edge_horizontal_cliff         (esp+0x2c)
```

### Row epilogue

```
outptr += 0xf8          # net row stride 256 after the 8 pixel stores
texptr += 0x3e0         # net row stride 1024 after the 8x4 pixel steps
vertical accumulators (esp+0x54/58/5c) += vertical edge steps (esp+0x10/0x60/0x14)
horizontal edge steps  (esp+0x24/28/2c) += diagonal corrections (esp+0x64/68/6c)
```

The diagonal correction applied to the horizontal edges each row is what shears the quad correctly for non-planar corner heights — a classic affine-plus-bilinear-correction software rasterizer for one terrain mesh cell.

### Globals

| Address | Use |
|---|---|
| `0x005d45b8` | signed-short light table indexed by height integer part |
| `0x005d45c8` | first palette/shade byte table indexed by clamped shade+prod |
| `0x005d45cc` | second palette byte table indexed by pix + cliff 128-blocks |
| `0x005d45d0` | texture base offset added to the coordinate seed |
| `0x008a03e4` | LandPos array base (cells indexed by cell_index*4 bytes) |

## Probe status for 0x000bee20

A first full reconstruction probe is preserved in [terrain-quad-plain-probe.c](terrain-quad-plain-probe.c). It implements the complete decoded semantics: four corner evaluations with the union byte-mutation idiom, three-channel fixed-point interpolation setup, texture coordinate seed, and the 8x8 rasterizer loop with palette shading. Compiled isolated with MSVC 4.2 `/O2 /MT` it produces **227 instructions versus 254 in the reference**, with only incidental positional matches so far.

Known structural divergences visible even in the prologue:

- The reference keeps two copies of the packed position: an initial word store at `esp+0` and a mutated working copy at `esp+0x10/0x11`, and re-reads the original argument bytes from the argument stack slot (`esp+0x74`) when advancing east — suggesting a `mark = cell` aggregate copy structure rather than in-place mutation of a single union.
- The reference frame is `0x60` bytes versus the probe's `0x40`: MSVC memory-allocates considerably more intermediates in the reference, the same allocation-scale divergence documented for `UpdateTerrainObject`.
- The corner blocks in the reference store every attribute to the frame immediately; the probe's registers-first allocation coalesces them.

These are the expected first-pass differences for a function of this size; the probe's purpose is to fix the semantic skeleton so subsequent allocation work has a stable base. Comparison status: pending, not byte-exact.
