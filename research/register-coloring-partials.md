# Register-coloring partial results

Three fully-decoded pure-leaf functions whose reconstruction matches semantically and structurally but differs in MSVC's register coloring, stable across all tested source variants. Probe artifacts in `build/probe-batch27/`. Re-entry condition: a technique for biasing MSVC 4.2's register allocator (none of declaration order, computation order, temporary splitting, or loop restructuring had any effect — the output bytes were identical across all variants).

- `0x0001a40` (67 bytes) — thiscall member list search. Reference keeps the walk pointer in `esi` and the hit accumulator in `eax`; MSVC consistently swaps them. Everything else matches: partial-register unsigned-char index load, byte flag masking logic, loop rotation, `ret 8`.
- `0x0001d410` (57 bytes) — state-block initializer. Reference materializes zero in `ecx` and `0x100` in `eax`; MSVC consistently inverts. Store order, the `mov imm32` literal, and the `cdq`/`idiv` tail all match exactly.
- `0x0001b580` (64 bytes) — bitflag test-and-set with counter increment over the stride-48 table at `0x969dc6`. Reference materializes the shift mask in `eax` and uses `edx`/`esi` for the address chain; MSVC consistently uses `esi` for the mask. Signed-char index (movsx form) confirmed and reproduced.
