# Terrain resource shutdown and the bit-0/2 loader (0x000bd440 / 0x000bd4c0)

## ShutdownTerrainResources (0x000bd440-0x000bd4b2, 114 bytes)

Master teardown, linear sequence:

1. `mov byte [0x5d45a8], 1` — sets a shutdown-in-progress flag byte.
2. `ResourceInit_4bd4c0(0)` — tears down the bit-0/2 loader resources.
3. If flags bit 0x4: `MemFree(entity_table_9bcd90)`, `MemFree(entity_recs_9bcfd4)`, `flags &= ~4`.
4. `LightingResources_4bd700(0)`, `TerrainResources(0)` — confirms the mode-dispatched family protocol.
5. If flags bit 0x100 (tested as `test byte [0x5d45ad], 1` — byte-narrowed): `MemFree(mem_5d45bc)`, `flags &= ~0x100`.

First probe (`build/revtest/bd820/shutdownprobe.c`) reproduces structure but not byte form:
the two flag clears use memory-form `and dword [flags], imm` in the reference, while the standalone
probe emits load/and/store register form (29 vs 33 instructions).

## MSVC 4.2 RMW form selection is context-sensitive

Empirical findings (`tand.c`/`tand5.c` experiments):

- `x &= ~4` in a trivial function CAN emit memory-form `and dword [x], -5` (observed in tand3.c h3/h4),
  but the identical expression in other TUs or richer control flow emits load/and/store.
- `x |= 4` in a trivial function emits register form, yet in the real `EntityResources` context the same
  expression emits memory-form `or dword [x], 4` — matching the reference byte-exactly.
- Driver hypothesis: whether the flag value is otherwise live in a register. Byte-narrowed memory tests
  (`test byte [x], imm`) leave no register copy, enabling memory-form RMW; value reuse forces register form.
- Bitfield assignment (`struct { int b:1; }` `f.b = 0`) and volatile access also produce memory-form,
  but the plain-LONG byte-exact matches in the resource family rule those out for `terrain_flags_5d45ac`.
- Implication: RMW form is another TU-context-sensitive allocation artifact. The shutdown probe likely
  needs its real translation-unit neighbors before memory form appears.

## ResourceInit (0x000bd4c0-0x000bd646, frame 0x80) — bit-0/2 resource loader, characterized

- `sub esp, 0x80`; mode==0 branches to teardown at 0xbd610: if flags bit 1, close resource handles at
  `0x9bcfb0` and `0x9bcd98` via `0x5274f0`, clear bit 1.
- Init: if bit1 set and bit2 set and display byte bit7 set, exit early. Otherwise self-calls with mode 0
  (`push 0; call 0x4bd4c0`) — recursive teardown-then-reload idiom — then Close/Free and reopen:
  Open (`0x5001b0`) + read (`0x527380`) resource pairs from path table `0x89cd23` with name strings in the
  `0x5d4634`-`0x5d465c` range. Two variants selected by display byte bit 7: the hi-res pair sets flags bit 2
  (`or eax, 2`), the other clears it (`and eax, -3`) — bit2 records which variant loaded.
- Tail: `eax = [0x9bcfb8]; shr eax, 0xa` (a resource size / 1024), pushed with `0x5d45f0` format string and
  the 0x80-byte stack buffer into `0x55b450` — a sprintf-like size format. Then `flags |= 1`.
- Shared epilogue `add esp, 0x80; ret` at 0xbd640 used by both mode branches.

## ResourceInit probe: complete instruction shape match

`research/resource-init-probe.c` reproduces the complete 90-instruction reference stream
(positional diffs are all relocation normalization artifacts that resolve at link time).
Key source-structure discoveries:

- The mode dispatch is `if (mode != 0) { init; return; } teardown` — teardown code falls after the init return.
- The reload-needed logic is two compound guards: `if (f != 0 && disp_hires) return; if (f == 0 && !disp_hires) return;`
  where `f = terrain_flags; f &= 2` — the narrowed value stays live in `eax` across both display-byte tests.
- The hi/lo variant branches end with direct `terrain_flags |= 2` / `&= ~2` — MSVC tail-merges the two
  register-form stores into one shared `mov [flags], eax` at the merge point.
- `rescopy` values are the resource header size fields (`res[1]`) copied to `0x9bcfc4`/`0x9bcfcc`;
  the formatted size is `res_9bcfb0[2] >> 10` (unsigned shift — resource sizes are unsigned).

## ResourceInit byte-exact verification

`ResourceInit` (`0x000bd4c0`–`0x000bd646`, 391 bytes) verifies **byte-exact, 391/391 bytes**, linked jointly with
`EntityResources`, `TerrainResources` and `TerrainSetup` in the extended harness — **1153/1153 bytes exact across
four functions** in one comparison (`research/resource-init-byteexact-report.json`).

Harness techniques added:

- Packed string regions are reachable with the **single-array element idiom**: one `BYTE strings_5d45f0[0x70]`
  array covers the whole tightly-packed string region, and each string literal reference is
  `strings_5d45f0 + <offset>` — MSVC folds the constant into the displacement/immediate. The same idiom places
  the odd-aligned path table (`path_table_89cd20 + 3`). This eliminates inter-array footprint rounding problems entirely.
- When the probe compiles to the exact reference byte length, linker 16-alignment reproduces the int3 inter-function
  padding naturally — no filler needed (ResourceInit is exactly 0x187 bytes; EntityResources follows at +0x190).
- The resource handles at `0x9bcd98`/`0x9bcfb0` are exactly three dwords each, confirmed by the adjacent
  `mem_9bcda4` and `object_tail` placements.

## ShutdownTerrainResources byte-exact verification — and the memory-RMW breakthrough

`ShutdownTerrainResources` (`0x000bd440`–`0x000bd4b2`, 115 bytes) verifies **byte-exact, 115/115 bytes**,
linked jointly with the other four resource functions — **1268/1268 bytes exact across five functions**
(`research/shutdown-resources-byteexact-report.json`).

### The memory-RMW form is a TU-context artifact — and it is controllable

The register-form wall documented above is cracked. Empirical mechanism:

- `x &= ~4` compiles to memory-form `and dword [x], -5` in a trivial function ONLY when an earlier function
  in the same translation unit already used memory-RMW form (e.g. `*ptr &= -5` through a pointer, or a
  memory-form `and` on the same variable). In isolation the same expression always yields load/and/store.
- Once the TU contains a memory-RMW precedent, subsequent RMW operations use memory form whenever the value
  is not otherwise needed in a register — including the byte-narrowed tests (`test byte [flags+1], 1` for bit 8).
- This strongly implies the original translation units simply had natural preceding code using these idioms;
  no volatile, bitfields, or unusual source constructs are required.

The probe therefore carries two tiny synthetic predecessors (`pred1`/`pred2` using pointer RMW) at the top of
its TU — they only affect compiler state, and their bytes are absorbed into the harness padding before the
function. With them, the shutdown probe matches the complete 29-instruction reference stream exactly
(including both memory-form `and`s and the byte-narrowed tests), and the linked bytes compare exact.

### Harness notes added

- `trimE` quantization: when a probe compiles to exactly the reference length and the next function follows
  with zero padding in the reference, the filler must be omitted entirely — linker 16-alignment reproduces
  the adjacency naturally. The tuner now drops zero-size trim fillers (and their `frefs` entries) completely.
- `LightingResources` participates as a position-only stub at `0x000bd700` until its own reconstruction lands;
  the `mem_5d45bc` pointer slots into the flags cluster exactly between `mem_5d45b4` and `mem_5d45c0`,
  and `shutdown_flag_5d45a8` sits immediately before `terrain_flags_5d45ac`.
