# Object-aware terrain height (`0x0004e860`)

Status: new characterization; no candidate compiled yet. This is the immediately preceding translation-unit neighbor of `SampleTerrainHeight` and is important because MSVC 4.2 register allocation is function-order sensitive.

## Reference evidence

The pinned GOG Direct3D executable contains a contiguous 220-byte interval at RVA `0x0004e860` through RVA `0x0004e93b` inclusive (VA `0x0044e860` through `0x0044e93b`). Four `int3` padding bytes follow before `SampleTerrainHeight` at `0x0004e940`. The interval has 66 executable instructions plus four padding instructions in linear disassembly.

Observed ABI and entry:

- At least two 16-bit packed-coordinate arguments are passed on the stack.
- The first original argument is captured in `bx`; the second is first loaded through dword-aligned stack access into `eax`.
- The function pushes the second value and then the first value and directly calls `SampleTerrainHeight` at VA `0x0044e940`. It removes both outgoing arguments with `add esp, 8`.
- The leaf result in `ax` is retained in `cx` as a 16-bit accumulator and returned through `ax`; upper bits are not meaningful.

## Control-flow facts

1. After the leaf terrain-height call, the wrapper reconstructs a packed cell coordinate from the input bytes, masks coordinates with `0xfe00` and `0xfe`, doubles the low coordinate contribution, combines the parts with `or`, and forms a map-element lookup as `4 * index + 0x8a03e4`.
2. It loads a word at map-element offset `+8`, masks it with `0x3ff`, and tests map-element byte `+1` for bit `0x2`. If both tests pass, the masked value indexes a dword pointer table at `0x890390`; that object pointer becomes the selected object directly.
3. Otherwise it loads a signed word at element offset `+6`, uses it as an index into the same pointer table at `0x890390`, and walks a linked list through object word offset `+0x20`, again through the pointer table.
4. Each list object is tested with byte offset `+0x2a` against five. Objects with type five also require byte offset `+0x2b` to select a stride-24 table row (`index * 3`, then scaled by eight) whose dword at `0x5a79c4` contains bit `0x10000`.
5. The first object failing that type-five/flag exclusion is selected. If the list ends without a candidate, no object adjustment is applied.
6. If an object is selected, signed word offset `+0x33` is multiplied by 54 using `x*3`, doubling, then `x+x*8`. It indexes a byte-offset `+0x28` halfword in a table whose base is the dword at `0x895ec1`.
7. That signed halfword is halved with the signed division-by-two correction sequence `cdq; sub eax,edx; sar eax,1` and added to the terrain result in `cx`.

## Reconstruction significance

This function is a useful independent probe for the shared map-element and object layouts, but its immediate value is translation-unit context. It ends at a four-byte aligned boundary immediately before `SampleTerrainHeight`; reconstructing it first should reproduce the compiler allocation state needed by the leaf more faithfully than synthetic padding functions.

No normalized or raw match is claimed. No candidate source has been compiled for this interval yet.
