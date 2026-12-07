# Palette lighting initialization (`0x000bdb50` and caller)

Status: characterized; first probe written, not allocation-matched.

## Probe — full instruction shape match

The independently written C probe is [palette-fade-probe.c](palette-fade-probe.c). It uses no assembly. Its MSVC 4.2 `/O2 /MT` object reproduces the complete reference instruction stream — **110/110 positions match** with object relocation operands treated as equivalent, exact count included. The linked diagnostic comparison is **byte-exact**: see [palette-fade-byteexact-report.json](palette-fade-byteexact-report.json), reporting status `exact` for all **349/349 bytes** in `[0x000bdb50, 0x000bdcad)` with zero unmatched bytes. The diagnostic source is preserved in [palette-fade-diagnostic.c](palette-fade-diagnostic.c).

Build and comparison inputs from the local probe:

```sh
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT o1.c o2.c o3.c
wibo local/MSVC420/bin/LINK.EXE /nologo /subsystem:console /incremental:no \
  /nodefaultlib /entry:GenerateFadeRamps /map:linkobj.map \
  /out:linkobj.exe o1.obj o2.obj o3.obj
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/revtest/bdb50/linkobj.exe \
  --ranges build/revtest/bdb50/ranges.json --require-exact
```

The harness uses **three separate objects**: chained filler objects before and after, with the probe compiled alone in the middle object. This is a significant diagnostic technique result: compiling the probe in its own translation unit preserves the isolated-compilation register allocation that matches the reference, while harness functions in the same translation unit disturb it. The fillers reproduce the exact call displacements to the `PaletteOp` stub (`0x1a880` bytes before) and the `NearestColor` stub (`0x68b10` bytes after the function start); the data globals sit at the reference absolute addresses `0x5d45ac`, `0x5d45cc` and `0x87eff8` through initialized padding arrays. Those are harness devices, not final source-layout claims. No final implementation coverage is claimed.

Three semantic corrections were decisive beyond the continuous-walk loop structure:

1. The `PaletteOp` callee argument order is pointer first, flag second — `PaletteOp(src, 0)` opening and `PaletteOp(ptr, 1)` closing each step iteration.
2. The per-entry branch is inverted relative to the first guess: unused entries store the **identity** byte — `*out = (unsigned char)i` — visible in the reference as `mov [edi], bl` with `ebx` the entry counter, while used entries fall through to the interpolation. Palette entries outside the fade ramps stay fixed, which is the sensible ramp semantics.
3. The interpolation operand order is `(base[j] - walk[j]) * step / 15 + walk[j]`.

The marking loops use the post-increment-dereference idiom `used[(unsigned char)*base++] = 1`; writing the increment as a separate statement emits the widened-index zeroing after the first increment instead of before it, a scheduling difference that cost four positions. The second marking loop shares its pointer variable with the step loop's walking source pointer — reusing one local unifies the register allocation (`esi`) across both regions.


## The fade-table generator at `0x000bdb50`

The pinned GOG Direct3D executable contains a contiguous routine at RVA `0x000bdb50` through `0x000bdcac` inclusive (VA `0x004bdb50`–`0x004bdcac`), ending in `pop ebp/edi/esi/ebx; add esp, 0x10c; ret` immediately before [UpdateShadeTable](shade-table-update.md). It reserves a **0x10c-byte frame** dominated by a 256-byte local byte table at `esp+0x1c`.

Guarded by bit `0x8` of the terrain flag byte at `0x5d45ac` (returns if clear). Behavior:

1. Zeroes the 256-byte local table with `rep stosd` (64 dwords).
2. Marks palette indices in use: two nested marking loops scan 10 rows × 0x80 bytes at palette base `+0x1b00` and 16 rows × 0x80 bytes at palette base `+0x800` through the pointer at `0x5d45cc`, setting `local[byte]` nonzero for every index byte found. The first loop stores counter `dl` starting at one; the second stores zero-valued `dl` — so the local table distinguishes index classes, not just used/unused.
3. Runs an outer loop of **16 steps** (`esp+0x10` counter 0–15). Each step invokes `0x4a32d0` twice with the palette source pointer at `0x87eff8` (bracketing the per-entry loop; likely select/lock and release of a palette), then loops over 256 palette entries, striding the source by four bytes per entry.
4. For entries whose local-table byte is zero, the output byte is zero. Otherwise each of the three RGB channels is interpolated: `(target - source) * step / 15 + source` with signed `idiv` by 15, where target and source are successive bytes of the strided entries. The three results are pushed with the palette pointer to `0x526660` — a color-cube nearest-index lookup — and the result byte is stored into the output table at `0x88e000` (linear, one byte per entry, per step row presumably through the running pointer `edi` starting at `0x88e000`).

This is a 16-step lighting/fade palette-ramp generator feeding the shading pipeline documented in [terrain-quad-renderers.md](terrain-quad-renderers.md) and [shade-table-update.md](shade-table-update.md).

## The orchestrating caller ending at `0x000bdb4e`

Immediately before the generator, a smaller routine (start before `0x4bdb00`, exact start not yet isolated):

1. copies **0x10000 bytes** from `0x89cd23` into the shade-index table pointer at `0x5d45d0` through the memcpy-like helper `0x525f80`, passing a pointer-sized local — this populates the exact index table consumed by `UpdateShadeTable`;
2. calls the fade-table generator `0x4bdb50`;
3. if bit `0x10` of the flags at `0x5d45ac` is set, writes `1` to the dword at `0x5d45d8` and calls [UpdateShadeTable](shade-table-update.md) at `0x4bdcb0`.

This is the terrain lighting initialization path: copy the base index table, regenerate fade ramps, then conditionally regenerate the 256×256 shade table. It corroborates the shared-module hypothesis for the terrain routines and makes this caller plus the generator the real translation-unit neighbors of `UpdateShadeTable`.

## Next steps

- Isolate the exact start of the orchestrating caller (before `0x4bdb00`) and its ABI.
- Reconstruct the fade-table generator as a probe; its `idiv`-by-15 interpolation, `rep stosd` and table-marking loops are distinctive and should compare cleanly.
- Identify callees `0x4a32d0` (palette lock/release pair) and `0x526660` (RGB nearest-index lookup) at characterization level.
