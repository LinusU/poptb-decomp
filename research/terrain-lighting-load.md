# LoadTerrainLighting (`0x000bda70`)

Status: diagnostic byte-exact candidate; final implementation coverage still blocked by the harness filler layout.

## Reference evidence

The pinned GOG Direct3D executable contains a contiguous **223-byte** interval at RVA `0x000bda70` through `0x000bdb4e` inclusive (VA `0x004bda70`–`0x004bdb4e`), immediately before the [fade-ramp generator](palette-lighting-init.md), with one `int3` padding byte after `ret`. It contains **54 executable instructions** and a four-byte frame.

The routine is the terrain lighting resource loader:

1. If bit `0x8` of the dword flags at `0x5d45ac` is clear, all loading is skipped — but the trailing shade-update test still runs.
2. Otherwise it performs three identical resource-load blocks. Each block calls the close/release helper `0x4a3200` and the free helper `0x4a3d20`, then opens a resource through `0x5001b0` with first argument the constant buffer address `0x89cd23` and second a name constant (`0x892853`, `0x892873`, `0x892893` for the three blocks), then reads through `0x525f80` with arguments `(0x89cd23, table, size, &local)` into the three lighting tables: `0x48000` bytes into the pointer at `0x5d45c8`, `0x2000` into `0x5d45cc`, and `0x10000` into `0x5d45d0` — the palette, marking-index, and shade-index tables consumed by the fade generator and shade table pass.
3. It then calls the [fade-ramp generator](palette-lighting-init.md).
4. Finally, if bit `0x10` of the flags is set, it writes `1` to the dword at `0x5d45d8` and calls [UpdateShadeTable](shade-table-update.md).

ABI details: the flags global is a **dword** — the reference loads it with `mov eax, dword` and tests the low byte, a typing detail that decides two instructions. The local is a single dword whose address is passed as the read-count output.

## Diagnostic byte-exact candidate

The independently written C probe is [terrain-lighting-load-probe.c](terrain-lighting-load-probe.c); it uses no assembly. It matched the complete reference instruction stream **54/54** essentially on first writing, with only the flags typing correction needed — the linear call structure has no register-allocation puzzle.

The diagnostic source is preserved in [terrain-lighting-load-diagnostic.c](terrain-lighting-load-diagnostic.c). The comparison report is [terrain-lighting-load-byteexact-report.json](terrain-lighting-load-byteexact-report.json): status `exact` for all **223/223 bytes** in `[0x000bda70, 0x000bdb4f)` with zero unmatched bytes.

The harness uses the multi-object filler technique from the [fade generator diagnostic](palette-lighting-init.md): stubs of all six callees placed at the reference relative distances (`Close`/`Free` before the function, fade/shade/open/read after), with chained call-padding fillers tuned iteratively and the data globals at their reference absolute addresses. One subtlety worth recording: the call displacements are measured from each call site, but since the candidate and reference function layouts are byte-identical, per-function-start anchoring suffices — with correct hex arithmetic (`0x4bda70 - 0x4a3200 = 0x1a870`, not `0xa870` — an error that cost one tuning round). Those are harness devices, not final source-layout claims. No final implementation coverage is claimed.

## Neighbors

Immediately before the loader, at `0x000bda4b`–`0x000bda6b`, sits a small teardown routine: if bit `0x20` of the same flags dword is set, it calls `0x526650` with the dword at `0x5d45b4` and clears the bit — the lighting resource release path, a natural next probe target. Before that, a routine ending at `0x000bda4a` stores through a `rep stosd`-adjacent path and sets flags bit `0x20` — presumably the allocation half of the pair.
