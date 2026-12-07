# Terrain mode dispatcher (`0x000bcef0`)

Status: characterized; no probe yet. This is the master mode-dispatched twin of
`ReloadTerrain` (`0x000bd170`) and `InitTerrain` (`0x000bd230`).

## Structure

```
mode = mode_byte_5d45a8;
if (mode == 2) { ...mode-2 body... }        // 0x4bcf12–0x4bcfcd
else if (mode == 3) { ...mode-3 body... }   // 0x4bcfce–0x4bd160
// else return
```

- The **mode-2 branch is instruction-for-instruction the same logic as
  `ReloadTerrain`** (entity teardown, `LightingResources(1)`, `TerrainResources(0)`,
  `ResourceInit(1)`, shade-table reload guarded by flags bit `0x100`,
  `fn_42af10`), but with register/scheduling differences — an independent
  compilation of the same source logic inside the dispatcher.
- The **mode-3 branch is the same logic as `InitTerrain`** — and carries one
  piece of evidence InitTerrain lacks: at `0x4bcfdf` it tests
  `byte [0x895da6] & 1` (display-mode array element 2). If SET it jumps to the
  `EntityResources(0)` call at `0x4bd060`; if CLEAR it inline-allocates the
  entity tables (`0x80000`/`0x28000` — note: different size than TerrainSetup's
  0x20000 variant!) and inline-fills them with the same loops as
  `EntityResources`/`InitTerrain`. This is strong evidence the original source
  shares an inline-able static helper or macro-expanded entity setup.
- The scan double-loop (`0x81×0x81` cells calling `UpdateTerrainObject`) matches
  InitTerrain's second scan loop instruction shapes — a second independent
  compilation for cross-validation when iterating the scan-loop packing wall.
- Note `mov esi, 0x100` is hoisted in the mode-2 branch here (`0x4bcf4f`) while
  the standalone `ReloadTerrain` uses an immediate `push` form — allocation
  differences useful as lever evidence.

## Neighbors

- `0x000bceb4`–`0x000bcee1`: a small entity-teardown fragment — `test flags,4`,
  free both tables, memory-form `and flags,-5`, `pop esi; ret`. Either the
  mode-0 tail of a preceding function or a standalone teardown helper; its
  `pop esi` without matching push in view implies shared entry further back.
- `0x000bce??`–`0x000bceb3` (before it): a function ending with the entity-recs
  fill loop (`0x4000` iterations, stride 0xa) writing to `entity_recs` directly,
  ending `entity_count = 0; pop esi; ret`. Probably the body of
  `EntityResources` mode-1... no — `EntityResources` is byte-exact at
  `0x000bd650`. This is ANOTHER duplicate — perhaps the mode-1 branch of a
  larger entity setup function. Needs full characterization.

## Implication

The original translation unit contains at least three copies of the entity-fill
loops and two copies of the scan loops. The dispatcher is the best-documented
integrator and the natural next big probe target; its mode-2/mode-3 branches
cross-validate every idiom in the already byte-exact cluster.
