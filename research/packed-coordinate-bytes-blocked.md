# Packed coordinate-byte probe (`0x0017b8c0`)

Status: **blocked negative result**, not counted as byte-exact.

The 64-byte reference at `[0x0017b8c0,0x0017b900)` has a four-argument fastcall shape: two register arguments, two stack arguments, and `ret 8`. It performs three dependent negative-coordinate adjustments, masks the first three adjusted values to eight bits, shifts the fourth value left by eight, and then left-packs the pieces with repeated shift/or steps.

A readable mutating-parameter probe reproduced the dependent adjustment sequence and most of the packing logic. The closest isolated object was 62 bytes rather than the reference's 64 bytes. Principal remaining differences were:

- the reference saves `edi` and keeps the first stack argument there, while MSVC 4.2 reuses `ecx` after copying the first register argument to `eax`;
- MSVC schedules the fourth value's `shl` before the first two masks, while the reference performs those masks first;
- MSVC pops `esi` in the middle of the final packing chain because only one callee-saved register is live in the probe.

Tested variations included direct and accumulated mutation, separate result/temporary variables, C and C++ modes, signed and unsigned types, multiplication/algebraic packing forms, reference/pointer forms, shift-count variables, register hints, optimization-flag variations, and 195 small translation-unit predecessor/data-context combinations. Some variants changed allocation to `ebx` or reversed the two callee-saved registers, but none produced the reference's `edi`/`esi` assignment and packing schedule. The nonmatching probe source was not committed.
