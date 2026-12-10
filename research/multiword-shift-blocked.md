# Multiword shift blocker

The adjacent leaf operations at `0x0016a800` and `0x0016a840` implement 96-bit little-endian left and right shifts. Readable C reproduces the multiword operation order, register allocation, doubling forms, carry propagation, and epilogues closely, but not byte-exactly.

The remaining systematic difference is carry extraction. The reference materializes an apparently redundant mask before shifting the carry into position:

- left shift: `and value,0x80000000` followed by `shr value,31`;
- right shift: `and value,1` followed by `shl value,31`.

MSVC 4.2's optimizer recognizes those combined expressions and removes the redundant mask in every tested formulation, including explicit temporaries, separate mutation statements, bitfields, multiplication/division formulations, and inline helper functions. Disabling global optimization preserves too much additional frame and memory traffic to be useful. The tasks are therefore blocked on readable-code codegen control rather than uncertain semantics. No assembly or byte patching was used.
