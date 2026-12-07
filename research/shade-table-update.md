# UpdateShadeTable (`0x000bdcb0`)

Status: characterized; first reconstruction probe matches the exact instruction count, not yet allocation-matched.

## Reference evidence

The pinned GOG Direct3D executable contains a contiguous **131-byte** interval at RVA `0x000bdcb0` through `0x000bdd32` inclusive (VA `0x004bdcb0` through `0x004bdd32`), immediately before the [terrain object area scan](update-terrain-object-area.md) and followed by thirteen `int3` padding bytes. It contains **39 executable instructions**.

The routine is a shade-table regeneration pass over a 256×256 output table:

1. Guarded by two bit tests on the byte at `0x5d45ac`: bit `0x8` and bit `0x10` must both be set, otherwise the routine returns immediately.
2. The output write pointer is the dword global at `0x5d45c4`, loaded once before the loops and pre-incremented per cell (`inc ecx` then store through `[ecx - 1]`).
3. Nested counter loops run `edx` (outer) and `esi` (inner) from 0 to `0xff`. Per cell, the dword scroll base at `0x89d184` is reloaded; both coordinates are formed by adding the base to the outer and inner counters and masking to bytes, combined as `(ycoord << 8) + xcoord` indexing a signed-byte table through the pointer at `0x5d45d0`.
4. The signed table byte is scaled by **425** — emitted as the `lea` chain `5v`, `21v`, `85v`, `425v` — then masked with `0xfffffc03` and shifted right by two. This is fixed-point 8.8 scaling by 425/1024 ≈ 0.415 with the fractional low bits preserved: clearing bits 2–9 before the shift implements `(v * 425 / 1024) * 256 + (v * 425 % 1024) / 4` quantization. The same `& 0xfffffc03; sar 2` idiom appears in the brightness-aware terrain quad renderer's texel scaling at `0x4bf51e`, confirming shared light-level math.
5. The scaled value plus `0x4b80` indexes the palette table through the pointer at `0x5d45c8`; the resulting byte is stored to the output table.
6. A dead `add edi, 0x4b00` precedes the inner-loop comparison — compiler emission with no semantic effect.

The outer loop repeats while `edx < 0x100` and the inner while `esi < 0x100`. Epilogue is `pop edi; pop esi; ret` — no frame, two saved registers.

## Current probe

The independently written C probe is [shade-table-update-probe.c](shade-table-update-probe.c). It uses no assembly. Its MSVC 4.2 `/O2 /MT` object has the exact reference instruction count, **39/39**, and reproduces the operation stream including the guard tests, the pre-incremented write pointer, the scroll-relative coordinate math, the 425 scaling chain and the palette store. With object relocation operands treated as equivalent, **17/39 positions** match directly, with a six-instruction exact prefix covering the entry tests. This is **not** a byte-equality claim.

The residual mismatch is a pure register-permutation: the reference keeps the write pointer in `ecx` and the inner counter in `esi`, while the probe allocates them swapped (`esi` pointer, `ecx` counter), with correspondingly different increment scheduling. The operation inventory is otherwise identical.

## Negative results worth not repeating

- All 120 declaration-order permutations of the five locals: no allocation change; the written order is already the best-scoring arrangement.
- `out++; out[-1] = ...` versus `*++out = ...`: identical output.
- `while` loops in place of the `for` loops: identical output; MSVC canonicalizes the loop form.

Additional negative results: compiling the byte-exact [fade-ramp generator](palette-lighting-init.md) — the function's true binary predecessor — immediately before the probe in one translation unit leaves the allocation unchanged (still 17/39, prefix 6). The register permutation is structural, not context-dependent. Notably the generator itself remains 110/110 in the same combined unit, so its exactness is robust to following functions.

## Interpretation and next step

The function sits immediately before the terrain update module (`0x000bdd40` onward) in binary order and shares its shading math with the quad renderers, so it is a plausible member of the same original translation unit or a neighboring one. The register permutation is the same MSVC 4.2 allocation wall documented for the terrain routines; the most promising direction is reconstructing it together with the preceding palette-initialization routine ending at `0x000bdcac` as real translation-unit context.
