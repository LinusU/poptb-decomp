# Terrain queue drain (`0x0004df40`)

Status: new characterization; no candidate compiled yet.

## Range and ABI

The pinned GOG Direct3D executable contains one contiguous routine at RVA `0x0004df40` through RVA `0x0004e841` inclusive (VA `0x0044df40` through `0x0044e841`), followed by 14 bytes of `int3` padding before the small scan wrapper at `0x0004e850`. The function interval is **2306 bytes** and contains **622 executable instructions**. It reserves `0x80` bytes of stack, takes no observed arguments, returns no meaningful value, and uses the normal cdecl register discipline.

The routine is the call target used by the exact `TerrainCellScan` diagnostic. It drains the packed-cell queue produced by that scan and then performs terrain type, slope, occupancy, brightness, and object-update side effects.

## Shared queue and map operands

| Address | Observed use |
|---|---|
| `0x006906d8` | signed dword queue count/entry counter |
| `0x00690ae8` | packed-word queue entries, two bytes per entry |
| `0x006906e0` | per-entry nonzero flag byte tested before brightness/object work |
| `0x008a03e4` | map-element table base |
| `0x008a03e8` | map-element signed height halfword addressing at element offset `+4` |
| `0x005aa319` | transition table used in the second pass |
| `0x005aa328` | bitmask table indexed by `(low_nibble * 7)` scale-two rows |
| `0x005aa450` | global water/terrain threshold input to the first pass |
| `0x0089c661` | global terrain flag byte; bit `0x80` gates height propagation and is cleared at exit |
| `0x0068c6d8` | start of a 16 KiB zeroed region (`0x1000` dwords), ending exactly at the queue counter |

Packed queue entries use the same coordinate compression as the brightness routines: `((w & 0xfe) << 1) | (w & 0xfe00)` indexes the map table in dword units.

## First pass: neighborhood heights and terrain flags

The first loop iterates packed queue entries while the count is positive. For each entry it materializes nine map-element pointers in local stack slots `0x14` through `0x34`:

1. center;
2. north;
3. northeast;
4. east;
5. southeast;
6. south;
7. southwest;
8. west;
9. northwest.

The apparent mutation order is interleaved by the optimizer, but the first index calculation reads the unmodified center word before the first coordinate-byte decrement. The final increments restore the copied packed coordinate.

The center element's flag dword is ORed with `0x10`. All nine signed height halfwords are loaded from element offset `+4`. The center/east/south/southeast heights are averaged with signed division by four. The routine computes absolute deviations from that average for those four cells, selects the maximum deviation, and updates center flag bit `0x1` according to which cells attain the maximum.

It then scans all nine heights and tracks:

- the maximum height;
- the minimum height, initialized to `0x401`;
- the index of the minimum-height neighbor in the nine-element ring order.

The minimum-index value is clamped to `0xf`, shifted into the high nibble, and merged into center byte `+0xe` while preserving its low nibble. This is strong layout evidence that byte `+0xe` combines a low-nibble terrain/type value with a high-nibble direction or shading selection. The brightness leaf later uses the low nibble at this same offset.

If the maximum height is nonzero and center flag bit `0x40000` is clear, the routine stores `clamp((maximum - minimum) >> 3, 1, 0x7f)` in center byte `+0xa`. If the maximum height is zero and the same flag is clear, byte `+0xa` becomes zero. It sets center flag bit `0x20` when the minimum is positive and the maximum is below `0x200`; otherwise it clears that bit.

The pass also maintains center flag bit `0x1000000`. It initially sets the bit when any height in the center/east/south/southeast block is nonzero, then clears it if selected neighbor elements already have flag bit `0x200` (visible as `testb $0x2, +1`) or if a wider ring of heights exceeds a threshold derived from `0x005aa450`. The wider scan materializes additional southward/eastward positions through a sequence of packed-coordinate byte mutations. If the four-cell block is entirely zero, the bit is cleared directly.

## Second pass: slope/type transitions

A second loop over the same packed entries reconstructs the center, east, south, and southeast element pointers. It compares byte `+0xa` at those four elements with `0xaa` as an unsigned byte. If any is greater than `0xaa`, center flag bit `0x40000` is set; otherwise it is cleared.

It then derives four booleans from whether the four `+0xa` bytes are greater than one. These booleans are combined into an index used with table `0x005aa319`. The result updates the low nibble of center byte `+0xc` through the distinctive sequence `xor old, table; and 0xf; xor old`, preserving the high nibble.

If center flag bit `0x1000000` is set, the new low nibble selects a `(value * 7)` scale-two row in bitmask table `0x005aa328`. If that row does not have any of mask bits `0x3c`, the routine clears bit `0x1000000`.

## Third pass: height propagation and brightness calls

A third loop again walks the packed queue. When global byte `0x0089c661` bit `0x80` is clear and the center height halfword is zero, it tests the low nibble of center byte `+0xc` against bitmask table `0x005aa328` using mask bit `0x1`. If accepted, it constructs three neighbor element pointers by packed-coordinate mutation and requires the same bitmask bit in each corresponding low-nibble row. When all tests pass, it writes word `1` to the center height halfword at element offset `+4`.

Independently, if the per-entry byte at `0x006906e0(index)` is nonzero, the routine pushes the packed queue word as one dword and calls `UpdateTerrainBrightness` at VA `0x004be230` / RVA `0x000be230`, then removes four bytes. This is the direct caller evidence for the exact brightness leaf. It is also evidence that the leaf's argument is one packed word passed in a 32-bit stack slot.

## Fourth pass: object/occupancy update calls

A fourth loop repeats the per-entry nonzero byte test at `0x006906e0(index)`. For each marked entry it loads the packed queue word and calls the terrain/object routine at VA `0x004bdff0` / RVA `0x000bdff0` with the same one-word-in-dword ABI. This makes `0x000bdff0` the next important adjacent reconstruction claim.

## Exit cleanup

After the loops the routine:

1. stores zero to queue count `0x006906d8`;
2. clears bit `0x80` in global byte `0x0089c661`;
3. zeroes `0x1000` dwords starting at `0x0068c6d8` with `rep stosd`; and
4. restores registers and returns.

The zeroed interval is exactly 16 KiB and ends at the queue counter address. It does not clear the packed-word queue entries or the per-entry flag bytes, but those are ignored once the count is zero.

## Reconstruction implications

This routine is much larger than the surrounding leaf probes and should be decomposed evidence-first rather than guessed as one source form. Useful independent claims are:

- reconstruct `0x000bdff0`, now confirmed as the object/occupancy update callback;
- reconstruct the brightness-area routine `0x000be0b0`, whose allocation context remains documented in [update-terrain-brightness-area.md](update-terrain-brightness-area.md);
- preserve the exact ring order, mutation scheduling, stack layout, and flag-bit operations before attempting the drain candidate;
- use the exact leaf at [update-terrain-brightness.md](update-terrain-brightness.md) and exact scan at [terrain-cell-scan.md](terrain-cell-scan.md) as fixed ABI/layout anchors.

No byte comparison or candidate coverage is claimed here.
