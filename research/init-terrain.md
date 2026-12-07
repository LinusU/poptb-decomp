# InitTerrain (0x000bd230-0x000bd437, 520 bytes)

The master terrain initialization entry point — the integrator that ties together the entire
resource-management module. Discovered while scanning backwards from `ShutdownTerrainResources`.

## Structure (from the reference instruction stream)

1. `terrain_mode_5d45a8 = 3` — the same byte the shutdown sets to 1; the renderer update path tests it for 3.
2. `ResourceInit(0)` — tears down file resources first (clean-state idiom).
3. Display-config branch on **`test byte [0x895da6], 1`** — note: a *different* byte at `0x895da6`,
   one before the display-mode byte `0x895da7` (both inside the display array region `0x895da4`):
   - bit clear: allocate entity tables if bit4 clear (0x80000/0x28000 — same sizes as `EntityResources`),
     then run **inline copies of the exact EntityResources fill loops** (0x10000 stride-8 records,
     0x4000 stride-0xa records, same -1 sentinels and register patterns) and zero `entity_count_9bcfd0`;
   - bit set: the teardown branch — free the entity tables if bit4 set (`and flags, -5` memory-form).
4. `LightingResources(1)`, `TerrainResources(1)` — init mode this time.
5. If flags bit 0x100 clear: allocate 0x10000 to `mem_5d45bc`, Close/Free/Open/Read the shade-index
   resource (name string at `0x5d45dc` — inside the strings region) into it, `flags |= 0x100`.
   This confirms the `0x5d45bc` buffer is the base shade-index table copied by `LoadTerrainLighting`.
6. `LoadTerrainLighting()`.
7. If mode byte == 3: **two sequential full-map scan double-loops** (0x81 x 0x81 cells):
   - first loop calls `0x000be230` per cell (the unexplored per-cell brightness routine, task FUNC-000BE230);
   - second loop calls `UpdateTerrainObject` per cell.
   Both use the family halved-coordinate scan idiom: byte increments of 2 per cell (`bl = 2`),
   packed union copies at frame slots, start offset `+= 0x80` per axis.
   `0x4206d0` is called after the scans, inside the mode-3 branch.
8. Tail: `0x42b1b0()`, `0x42af10()` — then `pop edi/esi/ebx; add esp, 8; ret` (frame 8 + 3 saved regs).

## Significance

- This function is the missing link documented in several notes: it proves the scan-loop inlining pattern
  of the whole family originates in real translation-unit context — the `0x000be230` per-cell routine and
  `UpdateTerrainObject` are both called through the identical scan-frame structure as the area-scan inlines.
- The inline entity-fill loops are an independent second copy of the `EntityResources` loop shapes —
  compiling this probe will cross-validate the entity loop source structure in its original context.
- `FUNC-000BE230` (the per-cell routine at `0x000be230`) is now the most valuable unexplored target
  in the terrain update module: it is the per-cell leaf of the initial brightness scan, presumably
  sharing structure with `UpdateTerrainBrightness` and the area-scan inline.
- The mode-3 full scan explains the recursion-guarded second pass in `ScanSeed` (`radius == 0x40`):
  0x81 = 129 = 2*0x40+1 — the full-map scan dimensions match exactly.

## Probe state

`research/init-terrain-probe.c` — first probe reproduces the linear sections (mode set, resource teardown,
entity-table allocation and inline fill loops, lighting/terrain init, shade-table load) at roughly 65/136
positional matches. The two full-map scan double-loops are the residual hard part: the reference uses a
packed scan-frame layout with adjacent cell/pos byte pairs (`esp+0xe/f` cell pair pushed as a full dword,
`esp+0x10/0x11` pos pair), pre-decremented loop counters before the call, and byte increments after the
call cleanup — the same family idiom as the area-scan routines. Notable reference details decoded:

- scan start advances `+= 0x80` per axis once per row (al held in a register), rows in esi, cols in edi;
- inner loop: `mov eax, [esp+0xe]; dec edi; push eax; call; add byte [esp+0x12], bl; add esp, 4` —
  the increment lands after the call and targets the byte two past the cell pair, meaning the scan state
  is a single dword-sized union with byte fields shared across cell/pos roles;
- row end: `dec esi; add byte [esp+0xf], bl; mov al, [esp+0x10]; mov [esp+0xe], al` — x resets from the
  row-start byte each row while y accumulates.

The scan-frame packing needs the same union-structure iteration as the documented area-scan wall;
the linear sections should link byte-exact once the scan loops match.

## Scan-loop breakthrough (probe now 89/136, count exact)

The scan loops match structurally with this source form:

```
union CellBytes v[2];     // adjacent words in one 4-byte frame unit — array, not two locals
rows = 0x81;
v[1].w = 0;               // v[1] = constant row start (0x80, 0x80)
v[1].b.x += 0x80;
v[1].b.y += 0x80;
v[0].w = v[1].w;          // v[0] = iterated cell
do {
    cols = 0x81;
    do {
        UpdateTerrainBrightness(v[0].w);
        cols--;              // AFTER the call in source order — this is decisive
        v[0].b.x += 2;
    } while (cols != 0);
    rows--;
    v[0].b.y += 2;
    v[0].b.x = v[1].b.x;
} while (rows != 0);
```

Key discoveries:

- **`Update(...); cols--; v[0].b.x += 2` is the original inner-loop source order**. With the decrement
  before the call, MSVC emits `dec; load; push`; with it after the call, the reference's
  `load; dec; push; call` order appears. Verified in isolation across six formulation variants.
- The scan state is a **two-element union array** (adjacent words), which is what makes MSVC's
  push of the word argument read a full dword spanning both elements (`mov eax, [cell]; push eax`).
- The scan union **shares frame bytes with `out`**: reference `lea` evidence places `out` at the same
  frame dwords as `v[1]`. Experiments show MSVC 4.2 shares slots for *sibling* disjoint scopes but not
  nested ones, and packs 4-aligned variables high / smaller-aligned variables low. The exact packing
  (scan union at frame+2) is not yet reproduced — probe slots sit 2 bytes low.
- Residual diffs are pure scheduling noise: the row-end `test esi, esi` insertion between the
  `pos.x` load and the `cell.x` store, and the `eax`/`esi` initialization order swap. These are the
  documented allocation-noise wall type that typically resolves in real translation-unit context.
