# UpdateTerrainBrightnessArea (`0x000be0b0`)

Status: characterized; close operation-level probe, not byte exact.

## Reference evidence

The pinned GOG Direct3D executable contains a contiguous **375-byte** interval at RVA `0x000be0b0` through `0x000be226` inclusive (VA `0x004be0b0` through `0x004be226`). It contains **103 executable instructions** and is immediately followed by nine bytes of `int3` padding before the exact leaf probe at RVA `0x000be230`.

The routine receives a packed cell coordinate and a signed 16-bit radius. It computes `side = radius * 2 + 1`, subtracts the doubled low radius byte from both packed coordinate bytes, and scans a square of `side * side` cells. Both loop tests are present even though the outer test already establishes a nonzero side. The inner counter is register-resident; the outer row counter remains stack-resident. Constant `2` is kept in `cl` and used for coordinate-byte increments.

For each cell it applies the same brightness calculation as [UpdateTerrainBrightness](update-terrain-brightness.md):

- reconstruct the compressed map-element index with `((w & 0xfe) << 1) | (w & 0xfe00)`;
- read the center height from map element byte offset `+4`;
- copy the coordinate union by value;
- advance the copied low coordinate byte by two and read the east neighbor;
- restore the low byte, advance the high byte by two, and read the south neighbor;
- evaluate `(light[2] + light[1] * southdiff - light[0] * eastdiff) / 350` with signed arithmetic;
- add `((element byte +0xe & 0xf) + 8) << 4`;
- clamp to `[0, 0xff]` and store the low byte at brightness offset `+0xd`.

The loop tail then increments the low coordinate byte by two. At the end of each row it increments the high coordinate byte by two before restoring the low coordinate byte from the row-start copy; that ordering is visible in the reference and is reproduced by the current probe.

## Current probe

The independently written C probe is preserved in [update-terrain-brightness-area-probe.c](update-terrain-brightness-area-probe.c). It uses no assembly. Its MSVC 4.2 `/O2 /MT` object has the exact reference instruction count, **103/103**, and reproduces:

- the prologue and radius/side arithmetic;
- square scan control flow and outer/inner loop tails;
- the coordinate-copy idiom;
- all height, light-vector, clamp, and brightness operations in the reference order after the neighbor reads;
- the correct `+0xe` shading byte and `+0xd` brightness byte offsets.

The object comparison report is [update-terrain-brightness-area-probe-report.json](update-terrain-brightness-area-probe-report.json). With large-address object operands normalized, **64/103 positions** match directly. Treating expected relocation operands as equivalent, **67/103 positions** match. The first divergence is instruction 26. This is **not** a byte-equality claim.

## Remaining mismatch

The substantive mismatch is a compact register-allocation/scheduling problem in instructions 26–62:

- reference keeps the center height in `eax` and copies it to `ebx` for `eastdiff`;
- the probe keeps the center height in `ebp` instead;
- as a result, east/south compressed-index calculation uses different register pairs (`edx`/`ebp` in reference versus mostly `eax`/`edx` in the probe);
- the compiler schedules the copied low-byte store after the center load in the probe, while the reference stores it before the center load;
- several independent zeroing, copy, mask, and mutation instructions are otherwise the same operations in a different order.

The tail of the loop, including the outer-row ordering, is matched by the current probe.

## Negative results worth not repeating

These avenues were probed without solving the allocation mismatch:

- declaration-order permutations for the height and difference locals: no change;
- signedness/type variations for the height and difference locals: several changed allocation globally but introduced incorrect widths or worse tails; difference temporaries must remain 32-bit `int` semantics;
- rewriting direct versus temporary neighbor-height expressions: usually optimized to the identical stream;
- moving the center assignment before or after the union copy/increment: usually identical;
- splitting compressed-index masks into named temporaries: identical;
- splitting or deferring difference assignments: identical or worse;
- `for` loops in place of the two `while` loops: shorter, incorrect control-flow streams;
- signed versus unsigned coordinate byte fields and radius-width temporaries: some global allocation changes, none correct;
- `register` local hints: ignored for all tested combinations;
- volatile tile/cast forms: no useful ordering change;
- `/Ow` and `/Oa`: broad optimization losses and worse streams;
- `/G5`, `/G3`, `/G4`, `/Ox`, `/O1`, `/Os`, `/Ot`, `/Ob0`, and `/Ob1`: none solved the allocation; `/O2` remains the best supported flag set;
- 160 simple synthetic preceding-function contexts and 1–20 repeated copies of the area routine: no allocation change;
- the synthetic predecessor context that unlocks the byte-exact `UpdateTerrainObject` instruction stream (`extra794/795/796` from the [object diagnostic](update-terrain-object.md)): no allocation change, still 64/103 with prefix 26;
- the actual reconstructed `UpdateTerrainObject` as a real preceding translation-unit neighbor in the same file: no allocation change, still 64/103 with prefix 26;
- 260 dependency-preserving statement-order permutations: best result remained the same 67/103 relocation-insensitive positional score, with 42 unique output streams;
- treating the brightness calculation as an `__inline` helper called with `pos.w` compiles to the same stream as the manual probe. A union-by-value helper argument is worse. The inline-origin hypothesis remains plausible semantically, but the tested form does not solve allocation.

## Interpretation and next step

The operation reconstruction is probably close: the exact leaf and this area routine share the same coordinate-copy mutation pattern and arithmetic. The remaining area mismatch is not evidence of different semantics. It is evidence that a still-missing source construction or translation-unit/codegen state controlled MSVC 4.2's choice to reserve `ebp`/`edx` for compressed-index calculation and use `eax` for the center height.

The most promising new direction is to reconstruct the preceding terrain/object routine at RVA `0x000bdff0` and the larger loop routine ending at RVA `0x000bdfe7`. They are real adjacent translation-unit candidates, unlike the synthetic contexts already ruled out. The queue-drain routine at RVA `0x0004df40` remains an independent ready claim.
