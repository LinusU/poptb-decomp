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


## Diagnostic byte-exact candidate

A diagnostic independently written probe is preserved in [object-terrain-height-diagnostic.c](object-terrain-height-diagnostic.c). It uses one synthetic predecessor function to reproduce MSVC 4.2 translation-unit register allocation, a contiguous diagnostic byte area to place the data operands at the reference absolute addresses, and a two-instruction `SampleTerrainHeight` stub to reproduce the adjacent-call displacement. Those are harness devices, not final source-layout or leaf implementation claims. No assembly is used.

Build and comparison inputs from the local probe:

```sh
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT linkobjh.c
wibo local/MSVC420/bin/LINK.EXE /nologo /subsystem:console /incremental:no \
  /nodefaultlib /entry:ObjectTerrainHeight /map:linkobjh.map \
  /out:linkobjh.exe linkobjh.obj
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/revtest/linkobjh.exe \
  --ranges build/revtest/objh-candidate-ranges.json --require-exact
```

The comparison report is preserved in [object-terrain-height-byteexact-report.json](object-terrain-height-byteexact-report.json). It reports status `exact` for all **220/220 bytes** in `[0x0004e860, 0x0004e93c)`, with zero unmatched reference or candidate bytes. The diagnostic source SHA-256 was `3f0dcc80a465589c81d9f912e38532e11bf80a75462188a82a200f79ff1d0d57`; the linked candidate SHA-256 was `9934f869a5ba0aa35843b690b9953b205bbea2558e78461629275621093665d5`.

This establishes that the reconstructed operation stream can produce the reference bytes exactly under a suitable MSVC 4.2 translation-unit context and memory layout. It does not yet count as final implementation coverage because the predecessor context, contiguous memory padding, and leaf stub are diagnostic devices.

## Reconstruction significance

This function is a useful independent probe for the shared map-element and object layouts, but its immediate value is translation-unit context. It ends at a four-byte aligned boundary immediately before `SampleTerrainHeight`; reconstructing it first should reproduce the compiler allocation state needed by the leaf more faithfully than synthetic padding functions.

The diagnostic raw-byte comparison is exact as described above. No final implementation coverage is claimed because the exact bytes currently depend on the diagnostic harness layout.
