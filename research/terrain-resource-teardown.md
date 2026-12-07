# Terrain resource cluster at 0x000bd850-0x000bda6f

## Functions

### Resource init tail (ends 0x000bd8e6)
Reads/allocates the terrain resource chain: reads into mem_5d45c0 (0x20000
bytes at 0x89cd23 via 0x525f80), mallocs 0x10000->mem_5d45c4,
0x1000->object_base_9bcfd8, 0x400->mem_9bcda4, 0x8000->object_index_9bcfc8,
sets flags bit 0x10, calls TerrainSetup(1). Start not yet isolated.

### FreeTerrainResources (0x000bd8e7, ends 0x000bd94d) -- probe 28/29
```c
if ((flags & 0x10) != 0) {
    MemFree(mem_5d45c0); MemFree(mem_5d45c4); MemFree(object_base_9bcfd8);
    MemFree(mem_9bcda4); MemFree(object_index_9bcfc8);
    flags &= ~0x10;
}
TerrainSetup(0);
```
Probe matches every instruction except the final cleanup: reference emits
`push 0; call; add esp, 8` while any single-argument cdecl probe emits
`add esp, 4`. The same `add esp, 8` after a single visible push appears at
the init function's identical call (0x4bd8dc). Physically consistent only if
TerrainSetup at 0x000bd950 takes TWO cdecl arguments -- yet the internal
recursive call at 0x4bd990 shows `push 0; call; add esp, 4`. Unresolved;
possibly a non-prototyped/variadic declaration artifact. Probe:
build/revtest/be0b0-ctx/teardown.c.

### TerrainSetup (0x000bd950-0x000bda6b) -- object system initializer
One stack argument tested at entry; if zero, jumps mid-function to 0x4bda4b:
tests flags bit 0x20, MemFree(mem_5d45b4), clears bit 0x20, shared epilogue.
Nonzero path: if bit 0x20 already set, checks bit 0x40 and display-mode byte
0x895da7 bit 0x80 for early-out or self-recursion TerrainSetup(0); allocates
mem_5d45b4 = malloc(0x80000) in hi-color mode or malloc(0x20000) otherwise,
setting/clearing flags bit 0x40 accordingly. Then the object-system init:

```
for (i = 0; i < 0x200; i++) {
    rec = object_base + i*8;
    rec[0] = rec[1] = rec[2] = rec[3] = 0;   // bytes zeroed incl. occupancy byte +3
    *(short*)(rec+4) = i + 1;                // free-list next link
    *(short*)(rec+6) = i - 1;                // free-list prev link
}
*(short*)(object_base+6) = -1;               // head sentinel
*(short*)(object_base+0xffc) = -1;           // tail sentinel (record 0xff +6? -> 0xffc = rec 0x1ff*8+4)
object_free_head 9bcfc0 = 0;
object_free_tail/count 9bcfbc = 0x1ff;
memset32(object_index_9bcfc8, -1, 0x2000);   // rep stosd, 0x8000 bytes
flags |= 0x20;
```

KEY CORROBORATION: object records are 8 bytes, matching the object_base[8*idx]
indexing in UpdateTerrainObject; the occupancy byte incremented at +3 there is
zeroed here. The free-list links at +4/+6 explain the movzx word reads of
object records elsewhere. object_index is a 0x2000-entry short table mapping
packed cell coords to object record indices (-1 = empty).
