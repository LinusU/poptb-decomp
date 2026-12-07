# TerrainResources (0x000bd820-0x000bd94d) -- resource init/teardown in ONE function

## Shape match: 75/75 instructions, exact count, zero mismatches (first probe)

The key structural discovery: the code at 0x000bd8e7 previously hypothesized as a
separate "FreeTerrainResources" function is the mode==0 branch of a single
resource orchestrator at 0x000bd820. Evidence:

- Entry `sub esp, 4` (one dword local) then `cmp dword [esp+8], 0; je 0x4bd8e7`.
- Both branches share the epilogue; the final call cleanup `add esp, 8` merges
  the TerrainSetup argument (4) with the frame cleanup (4). This resolves the
  mystery documented in terrain-resource-teardown.md: a standalone teardown
  probe matched 28/29 with exactly that one-byte difference.
- With the unified form the probe matches the complete 75-instruction
  reference stream with zero positional mismatches (relocation displacements
  aside).

## Reconstructed structure

```c
void TerrainResources(int mode)   // 0x000bd820
{
    int local;                    // frame dword; read-result out-param
    if (mode != 0) {
        if ((terrain_flags & 0x10) == 0) {
            mem_5d45c0 = MemAlloc(0x20000);
            ResourceClose();      // 0x4a3200
            ResourceFree();       // 0x4a3d20
            ResourceOpen((const char *)0x89cd23, (void *)0x5d4664);  // 0x5001b0
            ResourceRead((const char *)0x89cd23, mem_5d45c0, 0x20000, &local);  // 0x525f80
            mem_5d45c4      = MemAlloc(0x10000);
            object_base     = MemAlloc(0x1000);   // 0x200 records x 8 bytes
            mem_9bcda4      = MemAlloc(0x400);
            object_index    = MemAlloc(0x8000);   // 0x2000 shorts
            terrain_flags |= 0x10;
        }
        TerrainSetup(1);          // 0x000bd950
    } else {
        if ((terrain_flags & 0x10) != 0) {
            MemFree(mem_5d45c0); MemFree(mem_5d45c4); MemFree(object_base);
            MemFree(mem_9bcda4); MemFree(object_index);
            terrain_flags &= ~0x10;
        }
        TerrainSetup(0);
    }
}
```

Notable ABI details:
- The same name pointer 0x89cd23 is passed to BOTH open and read; the read
  takes (name, dest, size, &out) with no visible handle -- the open result in
  eax is immediately clobbered by the &local lea. The resource layer is
  apparently stateful (single current file).
- `lea eax, [esp+8]` for &local is emitted BEFORE the `add esp, 8` open-arg
  cleanup, a characteristic MSVC 4.2 scheduling artifact the probe reproduces.
- Flags bit semantics accumulated so far: 0x8 lighting tables loaded,
  0x10 terrain resources allocated, 0x20 object system initialized,
  0x40 hi-color depth of the TerrainSetup backing buffer.

Probe: build/revtest/bd820/resprobe.c (75/75 shape).
Link diagnostic: build/revtest/bd820/tune.py.
