# Terrain invalidate (`0x0004206d0`)

Status: **byte-exact** — 8/8 bytes verified raw. Evidence:
[terrain-invalidate-byteexact-report.json](terrain-invalidate-byteexact-report.json),
diagnostic source [terrain-invalidate-diagnostic.c](terrain-invalidate-diagnostic.c).

## Shape

```
void TerrainInvalidate(void)
{
    dirty_flags_64f470 |= 2;
}
```

A two-instruction dirty-flag setter — `or dword [0x64f470], 2; ret` — called at
the tail of every terrain initialization/update path (`InitTerrain`,
`UpdateTerrainObjectArea`, the mode dispatcher) before the final flush calls.
Bit 1 of the dword at `0x64f470` presumably means "terrain mesh dirty,
rebuild/reupload".

## Technique note

The isolated probe first compiled to register-form load/or/store (14 bytes).
The memory-form `or` was unlocked by the established TU-predecessor idiom
(two tiny preceding functions performing pointer-based memory RMW) — further
confirmation that the technique generalizes beyond `and` to `or` forms.
