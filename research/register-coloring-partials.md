# Register-coloring partial results

Three fully-decoded pure-leaf functions whose reconstruction matches semantically and structurally but differs in MSVC's register coloring, stable across all tested source variants. Probe artifacts in `build/probe-batch27/`. Re-entry condition: a technique for biasing MSVC 4.2's register allocator (none of declaration order, computation order, temporary splitting, or loop restructuring had any effect — the output bytes were identical across all variants).

- `0x0001a40` (67 bytes) — thiscall member list search. Reference keeps the walk pointer in `esi` and the hit accumulator in `eax`; MSVC consistently swaps them. Everything else matches: partial-register unsigned-char index load, byte flag masking logic, loop rotation, `ret 8`.
- `0x0001d410` (57 bytes) — state-block initializer. Reference materializes zero in `ecx` and `0x100` in `eax`; MSVC consistently inverts. Store order, the `mov imm32` literal, and the `cdq`/`idiv` tail all match exactly.
- `0x0001b580` (64 bytes) — bitflag test-and-set with counter increment over the stride-48 table at `0x969dc6`. Reference materializes the shift mask in `eax` and uses `edx`/`esi` for the address chain; MSVC consistently uses `esi` for the mask. Signed-char index (movsx form) confirmed and reproduced.

## Additional partials from probe-batch32 (`build/probe-batch32/`)

- `0x00030f30` (49 bytes) — scale-chain table leaf. Everything matches except MSVC materializes the shared `i5*9` multiply as a common subexpression before both uses, while the reference folds `ecx+8*ecx` independently into each instruction's addressing mode (the two uses have different displacements so no CSE applies there). No tested source form prevented the CSE.
- `0x00032da0` (67 bytes) — movsx word pair tolerance test. Reference uses the `cdq; xor; sub` branchless absolute-value idiom; the `if (d<0) d=-d` source form compiles to branchy `jns/neg` code. Needs a source form that produces the cdq idiom (possibly `abs()`-like bitwise expressions); untried.
- `0x0000e440` (66 bytes) — entry-array cleanup loop, displacement converged. Same callee-save register permutation blocker as the other coloring partials: reference uses edi=obj/ebx=entries/esi=index, MSVC consistently picks esi/edi/ebx across for/while/restructured variants.
- `0x000306a0` (37 bytes) — member-call-on-local plus the `inc/cmp/sbb` booleanize idiom (the `r==-1` source form reproduces the tail exactly). Remaining diff: the local object address — reference passes `esp+0xb` (top byte of the 4-byte frame slot), candidate `esp+8` — suggests a 1-byte object placed at the top of the slot; the `char data[1]` variant was compiled but not verified before the iteration was stopped.
- Harness iteration note: probes whose displacement is tiny (e.g. `0x00035730` targets +0x2c forward) can never converge in a multi-probe link because the stub cannot be closer than the other probe bodies — such probes must link LAST or in their own link.
