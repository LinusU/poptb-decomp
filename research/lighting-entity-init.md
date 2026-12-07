# Lighting and entity resource initializers (0x000bd650-0x000bd813)

Two more mode-dispatched resource functions in the cluster preceding
TerrainResources, same unified-branch idiom (mode!=0 init / mode==0 teardown
sharing one epilogue).

## LightingResources (0x000bd700-0x000bd813) -- probe 63/67

Allocates five lighting tables (0x100000->5d45b0, 0x48000->5d45c8,
0x2000->5d45cc, 0x10000->5d45d0, 0x900->5d45b8), then fills the 0x900-byte
halfword table at 5d45b8 BACKWARDS from byte offset 0x8fe with a lighting ramp:
offsets < 0x100 get 0x140, offsets > 0x2d4 get 0x400, the middle gets a ramp
value starting at 0xd3d decreasing by 3 per step. Sets flags bit 0x8.
Teardown frees the five tables and clears bit 0x8.

Probe state (research/lighting-resources-probe.c): 63/67 positional matches, exact count.
The loop must be written as a for with combined increment clause
`for (v = 0xd3d; off >= 0; off -= 2, v -= 3)`; declaration order
`int off; short v;` reproduces the reference dx=v/ecx=off allocation.
Residual 4-instruction tail: reference emits a dead `movsx edx, dx` before
`sub dx, 3` (a promotion artifact MSVC normally optimizes away) and uses the
sub flags directly with jns while the probe emits test+jge. Variants tried
without effect: v=v-3, (short) casts, int temp, unsigned short, v as int,
comma order swap, do-while forms. The movsx may be TU-context-sensitive.

## EntityResources (0x000bd650-0x000bd6fe) -- probe 42/47

Allocates entity tables (0x80000->9bcd90: 0x10000 stride-8 records,
0x28000->9bcfd4: 0x4000 stride-0xa records), sets flags bit 0x4. The fill loops
run UNCONDITIONALLY (outside the bit-4 guard): table 9bcd90 gets -1 at offset
+4 of each 8-byte record; table 9bcfd4 gets -1 at +0/+4 and a zero halfword at
+8 of each 0xa-byte record; count 9bcfd0 zeroed. Teardown frees both.
Probe (research/entity-resources-probe.c): COMPLETE 47/47 instruction shape
match. The loop-2 register permutation (reference ecx=pointer/eax=counter,
inverted from loop 1) cracked under a 24-permutation declaration-order sweep:
orders p,n,m,q / p,m,q,n / p,m,n,q / m,q,p,n / m,p,q,n all reproduce the
reference exactly -- the pointer-or-counter-first declaration order controls
MSVC's per-loop register assignment. This is the second confirmation after
TerrainSetup that declaration order is the lever for permutation walls.

## Negative results added this session

- Compiling entity+lighting probes together in binary order in one TU does NOT
  shift either allocation (entity 40/47 unchanged).
- Lighting movsx tail: insensitive to dummy locals, comma order, and all
  tested decrement formulations. Hypothesis: a promotion artifact of the
  original surrounding TU context.

## Linking plan (next)

Both probes are shape-exact or near-exact and share the object-cluster data
layout with the bd820 harness. The cluster harness should be extended with
entity tables (9bcd90/9bcfd0/9bcfd4 interleaved before 9bcda4) and the
lighting tables (5d45b0/b8 in the flags cluster gap, c8/cc/d0 after c4).


## EntityResources byte-exact verification (follow-up)

`EntityResources` (`0x000bd650`–`0x000bd6ff`, 176 bytes) now verifies **byte-exact, 176/176 bytes**,
linked jointly with `TerrainResources` and `TerrainSetup` in the extended `build/revtest/bd820` harness —
**762/762 bytes exact across the three functions** in a single comparison
(`research/entity-resources-byteexact-report.json`, diagnostic source `research/entity-resources-diagnostic.c`,
tuner `research/entity-resources-diagnostic-tune.py`).

Key linker discovery: the MSVC 4.2 linker **omits unreferenced functions from explicitly-listed object files**
— `EntityResources` was silently absent from the map (while `trimE` from the same object was kept) until
the harness referenced it in the `frefs` array. The reference must be compiled in: `void *frefs[] = { ..., (void*)EntityResources };`
This affects every future multi-object diagnostic harness.

The entity data cluster interleaves with the object cluster exactly as the reference layout requires:
`entity_table` at `0x9bcd90`, `entity_count`/`entity_recs` at `0x9bcfd0`/`0x9bcfd4` immediately before
`object_base` at `0x9bcfd8`, placed analytically with the dword-alignment padding rules.
