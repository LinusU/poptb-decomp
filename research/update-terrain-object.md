# UpdateTerrainObject — RVA 0x000bdff0

Status: diagnostic byte-exact candidate; final implementation coverage still blocked by the harness data layout, synthetic predecessors and renderer stubs.

## Reference evidence

The pinned GOG Direct3D executable contains a contiguous **188-byte** interval at RVA `0x000bdff0` through `0x000be0ab` inclusive (VA `0x004bdff0` through `0x004be0ab`), immediately before `UpdateTerrainBrightnessArea` at RVA `0x000be0b0`. The interval contains **56 executable instructions**. The indexed reference listing is preserved in the local probe directory as `build/revtest/bdff0-indexed.txt`.

Observed behavior, instruction by instruction:

1. Early-out: returns unless byte `0x005d45a8 == 3` (terrain mode test).
2. The packed `unsigned short` argument is copied to a two-byte local at `esp+6` inside a four-byte aligned slot. The low byte is halved into `ebx` (`x`) and the high byte is halved into `cl` (`y`); both shifts are byte shifts on zero-extended values.
3. `y` is copied to a dword local at `esp+8` and reloaded from memory twice later; the multiply-by-128 use reuses the still-live register copy. Frame size is exactly 8 bytes (`sub esp, 8`).
4. Table lookup: sign-extended `short` load from the pointer global at `0x009bcfc8`, indexed `(y << 7) + x` — the same halved-coordinate grid idiom as `occupancy_grid[pos.b.y >> 1][pos.b.x >> 1]` in `TerrainCellScan` with row stride 128.
5. If the index is non-negative, byte `+2` of the 8-byte records at pointer global `0x009bcfd8` is ANDed with `-3` (clears bits 0–1) and byte `+3` is incremented. The table base is reloaded from the global for each operation, so the original source performs two independent global accesses rather than caching a struct pointer.
6. A bit-interleaved offset is computed in `ecx` in strict term order: `(x & ~31) << 11`, then `(y & ~31) << 13`, then `(x & 31) * 8` (as `lea`), then `(y & 31) << 11`; the dword global `0x005d45b0` is added. `y` is reloaded from `esp+8` for both `y` terms.
7. The packed argument is reloaded as a dirty dword from the cell memory at `esp+6` into `eax` — the upper halfword is whatever the union copy left behind, so the callee parameter cannot be semantically wider than `unsigned short`.
8. Call dispatch: if byte `0x00895da8 & 4` is zero, calls RVA `0x000bf1b0`; otherwise calls RVA `0x000bee20`. Arguments are pushed offset-first then packed, consistent with right-to-left cdecl of `callee(unsigned short packed, long offset)`.
9. After the call and the 8-byte argument cleanup, a byte store writes `1` to `(x >> 2) + (packed & ~3) * 8 + 0x009bc318`; `x` survives the calls in callee-saved `ebx` and is shifted with `sar ebx, 2`, while the packed argument dword is reloaded from the argument stack slot before the `add esp, 8` cleanup and ANDed with `-4` as a full dword.

Only `eax`, `ebx` and `ecx` are used in the entire reference function; `edx` never appears.

## Probe reconstruction

The probe source is preserved in [update-terrain-object-probe.c](update-terrain-object-probe.c); the closest variant (with `y` marked `volatile` as a spill-shape experiment) is the local file `build/revtest/bdff0/probe_vy.c`. Its semantic reconstruction:

```c
void UpdateTerrainObject(unsigned short packed)
{
    union CellBytes cell;
    int x;
    int y;
    int object;
    long offset;

    if (terrain_mode_5d45a8 != 3)
        return;
    cell.w = packed;
    x = cell.b.x >> 1;
    y = cell.b.y >> 1;
    object = object_index_9bcfc8[(y << 7) + x];
    if (object >= 0) {
        object_base_9bcfd8[object * 8 + 2] &= -3;
        object_base_9bcfd8[object * 8 + 3]++;
    }
    offset = ((x & ~31) << 11) + ((y & ~31) << 13)
           + ((x & 31) * 8) + ((y & 31) << 11)
           + object_base_offset_5d45b0;
    if (terrain_flag_895da8 & 4)
        TerrainObjectUpdateB(cell.w, offset);
    else
        TerrainObjectUpdateA(cell.w, offset);
    occupancy_9bc318[(x >> 2) + (packed & ~3) * 8] = 1;
}
```

Two ABI facts had to be corrected relative to the first probe attempt:

- The callee prototypes must take `unsigned short` as the first parameter. With `unsigned long` prototypes MSVC zero-extends the push, which the reference does not do — it pushes the dirty dword at `esp+6`.
- The frame is exactly 8 bytes: a four-byte aligned slot holding the two-byte cell union at `esp+6`, plus a dword copy of `y` at `esp+8`.

With the correction, the isolated `/O2 /MT` probe has the exact reference instruction count (**56/56**), the exact prologue/epilogue sizes, the same stack offsets, and the same operation stream. The closest isolated variant (with `y` temporarily forced memory-resident through `volatile`) reaches 19/56 exact positional matches before relocation normalization artifacts, with the residual differences being almost entirely systematic.

## Residual mismatch

The remaining differences are register-allocation artifacts, not operational differences:

- The reference allocates the whole `y`/object-index/offset chain in `ecx`; every probe variant allocates it in `edx` instead.
- The reference loads the packed argument into `ax` and reuses `al` directly for the `x` shift. The probes load it into `cx` and need an extra `mov al, cl` — compensated elsewhere so the instruction count still matches.
- The reference zeroes `ebx`/`ecx` up front; the probes interleave the zeroing with the shifts.
- The reference evaluates the offset terms strictly left-to-right as written; the probes reassociate the commutative additions, batching the memory-reload terms.
- The `volatile` device used to force the `y` dword spill adds one reload the reference does not have (the multiply uses the live register copy), so `volatile` is evidence about the spill shape, not a final source claim.

The `y` spill itself is now explained: because the reference keeps the chain in `ecx`, `ecx` is needed for the object index (`movsx`) immediately after the multiply, so the zero-extended `y` is spilled to `esp+8` once and reloaded for the two later `y` terms. In probe variants the chain lands in `edx` and no spill is ever needed, which is why non-volatile probes produce a 4-byte frame.

## Negative results

Searches performed with the local probe harness, all without improvement beyond the systematic-allocation plateau:

- Local declaration-order permutations: all 120 permutations of the five locals crossed with `long`/`short`/`int` object-index types (360 compilations) produce identical allocation, shape score 16/56.
- `x`/`y` types `unsigned char`, `char`, `short`, `unsigned short`, `long`, `unsigned int`: all worse or identical; byte types add movzx/incorrect-width sequences.
- Extraction forms: `(packed & 0xff) >> 1` produces 16-bit `and`/`movzx` noise; extracting `x` before the union copy does not move the packed load to `eax`.
- Two-step extraction (`y = cell.b.y; y >>= 1`), index-expression forms (`x + y * 128`), object-index `short` type, union-memory mutation (`cell.b.y >>= 1`): all identical or worse.
- First synthetic-context scan (120 randomized predecessor-function variants, half volatile): best shape 19/56 with the volatile form; no variant changed the `edx` allocation of the chain.

## Breakthrough: the occupancy store uses the halved y, not the packed word

Careful stack arithmetic on the reference tail corrects the semantic reconstruction. The load `mov eax, dword ptr [esp + 0x10]` before the `add esp, 8` argument cleanup reads the **y backup dword** in the frame (pushed-state `esp+8`), not the packed argument. The occupancy store is therefore:

```c
occupancy_9bc318[(x >> 2) + (y & ~3) * 8] = 1;
```

with `y` the halved high byte — exactly matching the same load pattern in the inlined copy inside the area-scan routine at `0x000bdd40` (`esp+0x24` pre-cleanup = its y-backup slot). This single fact explains the entire allocation mystery:

- **`y` is live across the renderer calls** because it is needed for the occupancy index afterwards. Scratch registers are call-clobbered, so the compiler must either spill `y` to memory or use a callee-saved register. The reference spills it — hence the dword store at frame `esp+8` and the two reloads in the offset computation. No volatile or exotic construct is involved.
- **`x` needs no spill** because it already lives in callee-saved `ebx` for exactly the same reason.
- The isolated probe's 4-byte frame is now explained too: MSVC 4.2 overlaps the dead cell-copy slot with the y-spill slot when their live ranges do not intersect. In the reference they **do** intersect, because the callee argument is re-read from the cell memory at `esp+6` (`mov eax, [esp+6]` — the dirty-dword push) *after* the y spill, forcing separate slots and the 8-byte frame.

So the remaining reconstruction requirement is narrow: make the compiler pass the callee argument by reloading the union memory rather than keeping the value in a scratch register. The probe already passes `cell.w`, but MSVC coalesces the copy into a register in isolation; in the reference compilation the register pressure of the surrounding expressions evidently forced the memory reload instead.

## Probe breakthrough: union pass-by-value

Passing the cell union **by value** to the callees — `TerrainObjectUpdateA(cell, offset)` — reproduces the reference allocation exactly in isolation, with no volatile or synthetic context:

- The packed load lands in `ax`, `x`/`y` extract in the exact reference order (`xor` zeroing up front, `bl`/`cl`), the whole chain allocates to `ecx` with `edx` unused, and `y` spills to the frame dword at `esp+8` because it is live across the calls.
- The frame is exactly 8 bytes; the callee argument is re-read from union memory as a dirty dword, matching the reference push.
- Positional instruction comparison: **45/56 exact** (38/56 raw before normalization), 56/56 instruction count. All remaining positional differences are either expected object-file relocation operands or the term ordering inside the single bit-interleaved offset expression: MSVC canonically evaluates the four masked/shifted terms in one fixed order (`y`-low, `x`-high, `y`-high, `x`-low) regardless of written order, grouping or algebraic form, while the reference evaluates them strictly `x`-high, `y`-high, `x`-low, `y`-low. Over a dozen expression forms — term reversal, multiplication forms, separate accumulation, factored `x`/`y` offsets, shift-then-mask forms — all canonicalize identically, so the reference order must come from a structural difference not yet identified (possibly the inlined-loop compilation context shared with the area-scan routine, whose own inline copy uses yet a third order with the `lea`-fused `x` terms first).

The probe source in [update-terrain-object-probe.c](update-terrain-object-probe.c) is now human-readable natural C with no diagnostic devices; the strict byte comparison remains pending on the expression-order residue.

## Interpretation and next claim

The operation stream is essentially established; what remains is a compiler-allocation context problem of the kind documented in [compiler-probe.md](compiler-probe.md): the reference compilation never uses `edx` at all, while isolated compiles prefer `edx` for the main chain. The neighboring `TerrainCellScan` matched exactly without context, so the key missing evidence may be either the real preceding translation-unit functions (the most promising being the terrain-scan/brightness module shared with `UpdateTerrainBrightnessArea` at `0x000be0b0` and `UpdateTerrainBrightness` at `0x000be230`) or a source construct that makes `ecx` — not `edx` — the natural first scratch register for the byte extraction chain.

Recommended next claim: reconstruct the two callee routines at RVA `0x000bee20` and `0x000bf1b0`. They share this function's packed-coordinate and bit-interleaved-offset idioms, are the only two call targets, and their translation-unit relationship is the most direct evidence for the context that produced the reference allocation. A secondary avenue is a wider synthetic-context scan seeded with byte-oriented predecessor functions.

## The area-scan variant at RVA 0x000bdd40

While mapping callees, the function immediately preceding `UpdateTerrainObject` in the binary was identified: a routine starting at RVA `0x000bdd40` (`sub esp, 0x10`; the same `byte 0x005d45a8 != 3` early-out, jumping to an epilogue at `0x000bdfe0`). Its tail contains — inlined — the exact same computation as `UpdateTerrainObject`: the bit-interleaved offset with the **`ecx` chain allocation**, the same `test`/`push`/`je` call dispatch to the two quad renderers, `sar ebx, 2`, and the same occupancy byte store `[ebx + 8*eax + addr]`, all wrapped in a nested row/column loop over a square of cells with the union byte-mutation position advance (`add byte [esp+0x14], 2` per column, reset-x/`add byte [esp+0x15], 2` per row). It ends with a call before the epilogue, analogous to the `TerrainCellScan`/`DrainTerrainCellScan` pairing.

This is the `UpdateTerrainObject` analogue of `UpdateTerrainBrightnessArea` and is almost certainly its translation-unit neighbor. Two consequences:

- The inline copy in the area-scan routine uses `ecx` for the offset chain — the same allocation the isolated `UpdateTerrainObject` reference shows. This corroborates that the allocation is a real source-structure consequence, not random context noise: two independent compilations of the same logic in the same module agree.
- The area-scan routine is a smaller and more constrained reconstruction target than the rasterizers and directly exercises the disputed allocation. Reconstructing it is now the highest-value next claim: a byte-exact or near-exact probe would pin down the source construct responsible for the `ecx` chain, which can then be applied to `UpdateTerrainObject` itself.

One structural caution for disassembly: the routine is not contiguously obvious — the epilogue at `0x000bdfe0` sits after a short padding gap following the main body's `ret` at `0x000bde89`, so naive linear sweeps lose synchronization around `0x000bde90`. Any indexed listing must follow control flow rather than byte order in that region.

## The area routine inlines UpdateTerrainBrightness too

Instruction-level decode of `0x000bdd40` shows the per-cell body inlines not just the object update but the **entire `UpdateTerrainBrightness` leaf computation**: the east/south neighbor height differences through the same cell-index recompute chain, the light-vector expression `light_x[2] + light_x[1]*southdiff - light_x[0]*eastdiff` with the halfword globals at `0x937aa8/aa/ac`, signed division by `0x15e` (350) using `cltd`/`idiv`, the `(unit_shadow & 0xf) + 8) << 4` shadow term, and the signed clamp — followed by the object-index table update and renderer dispatch. It is the combined brightness+object area refresh, the real sibling of both `UpdateTerrainBrightnessArea` and `UpdateTerrainObject`.

Its loop structure: `radius`-derived `side = radius*2+1` (`lea ecx, [1 + eax*2]` with sign-extended radius), start position copied at `esp+0x12` with `radius*2` subtracted from both bytes using the `add al,al`/`subb` doubling idiom, a working copy at `esp+0x14`, and per-cell a third copy at `esp+0x16` for the brightness neighbor walk (`+cl`/`-2` byte mutations with `ecx=2`). This triple-copy structure — start/working/neighbor — is the missing evidence for why the leaf routines use aggregate union copies: the original source copies the union per neighbor step rather than mutating in place, exactly matching the `mark = cell` requirement found in the `UpdateTerrainBrightness` byte-exact diagnostic.

This routine is the single most valuable reconstruction target in the module: it pins down the union-copy idiom, the `ecx` allocation chain, and the loop skeleton shared by three other functions.

## Diagnostic byte-exact candidate

The diagnostic source is preserved in [update-terrain-object-diagnostic.c](update-terrain-object-diagnostic.c). It combines:

- the human-readable reconstruction — union pass-by-value callees, halved-coordinate extraction, object record update, bit-interleaved offset, occupancy store using the halved `y` — with no assembly and no volatile devices in the function itself;
- three synthetic predecessor functions (`extra794/795/796`) reproducing the MSVC 4.2 translation-unit register allocation and the offset-term evaluation order — harness devices, not final source-layout claims;
- two empty renderer stubs placed at the exact reference call distances (`0x1125` and `0xd8e` bytes ahead of the call sites) through filler functions, plus diagnostic globals placed at the reference absolute addresses with initialized padding arrays.

Build and comparison inputs from the local probe:

```sh
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT linkobj.c
wibo local/MSVC420/bin/LINK.EXE /nologo /subsystem:console /incremental:no \
  /nodefaultlib /entry:UpdateTerrainObject /map:linkobj.map \
  /out:linkobj.exe linkobj.obj
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/revtest/bdff0/linkobj.exe \
  --ranges build/revtest/bdff0/tobj-byteexact-ranges.json --require-exact
```

The comparison report is preserved in [update-terrain-object-byteexact-report.json](update-terrain-object-byteexact-report.json). It reports status `exact` for all **188/188 bytes** in `[0x000bdff0, 0x000be0ac)`, with zero unmatched reference or candidate bytes. The diagnostic source SHA-256 is `21bb435bbb768193796c91afc9dcae89b22e152c3bb5c440b72466cca62ea94f`; the linked candidate SHA-256 is `aa4abf2a605f5bde9810c440a58e0c4f03c02a23f6944b034d33986a6a699775`.

This establishes that the reconstructed operation stream — including the corrected occupancy semantics `(x >> 2) + (y & ~3) * 8`, the union pass-by-value convention, and the `x`-high/`y`-high/`x`-low/`y`-low offset term order — produces the reference bytes exactly under a suitable MSVC 4.2 translation-unit context and memory layout. It does not yet count as final implementation coverage because the exact bytes depend on synthetic predecessor functions, empty renderer stubs, filler padding and diagnostic data placement.

A key negative result refined by this outcome: the offset-term evaluation order is **translation-unit-context-sensitive**, not source-form-sensitive. Over a dozen written orderings, groupings and algebraic forms all canonicalize identically in isolation; the reference order appears only with suitable preceding-function context. This parallels the register-allocation sensitivity documented in [compiler-probe.md](compiler-probe.md) but applies to expression reassociation, not just register choice.

## Real translation-unit neighbor tests

After the byte-exact diagnostic, two real-neighbor hypotheses were tested for what supplies the allocation context in place of the synthetic predecessors:

- brightness leaf and brightness area preceding the object function in source order: 37/56 positional match, worse than the 45/56 isolated union-by-value form;
- binary order — the object function first, then the brightness area and leaf in the same translation unit: 41/56 positional match, still short of the 56/56 synthetic-context stream.

Neither ordering reproduces the reference allocation. This strengthens the conclusion that the governing context is the still-unreconstructed area-scan routine at `0x000bdd40` — the immediate binary predecessor of `UpdateTerrainObject` — whose nested scan loops and triple union-copy structure shape the compiler allocation state. Reconstructing that routine is the documented next claim.

## Real area-scan predecessor test

Compiling the object function immediately after the current best reconstruction of its true binary predecessor — the [area-scan routine](update-terrain-object-area.md) — in one translation unit raises the natural-context positional score to **42/56 with a 25-instruction exact prefix**, the best real-context result so far (versus 41/56, prefix 1, in the inverted order, and 56/56 only with synthetic predecessors). Since the area-scan probe itself is imperfect (73/183 positional), its trailing compiler state does not yet match the original; the two functions must be iterated together. This confirms the module-level coupling: exact coverage of the object function in final source depends on prior exact coverage of the area-scan routine in the same translation unit.
