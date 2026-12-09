# Strided byte-addition probe (`0x00182b80`)

Status: **blocked negative result**, not counted as byte-exact.

The 110-byte fastcall-like leaf expands an 8-by-8 sparse byte matrix. It forms the source pointer from the two register arguments, multiplies the first stack argument by eight as the input row stride, and uses the second stack argument as output. For each of eight rows it reads source bytes at offsets `0,4,...,28`, adds the low byte of the third stack argument, and writes output bytes at row offsets `2,6,...,30`; the output row advances by 32. The function returns with `ret 0xc`.

A readable manually unrolled C probe reproduces the exact dataflow, loop trip structure, store displacements, and most instruction scheduling. The closest form differs primarily in register allocation:

- reference: source `eax`, delta `cl`, byte temporary `dl`, input stride `ebp`, output cursor `esi`, row count `edi`;
- probe: source `eax`, delta `dl`, byte temporary `bl`, input stride `edi`, output cursor `ecx`, row count `esi`.

Consequently the probe saves `ebx` and uses `shl` for the stride, while the reference uses no `ebx`, uses `ebp` for the scaled stride, and forms that stride with scaled-index `lea`. Natural positive-offset stores, negative-offset cursor forms, statement-order permutations, parameter/local type variations, `register` hints, return-value variants, `/O1`, `/O2`, `/Os`, `/Ox`, `/G3`, `/G5`, `/Oa`, `/Ow`, `/Ob*`, `/Og`, C++ compilation, and assorted translation-unit predecessor contexts all preserved the wrong allocation or moved further away. Nonmatching source was not committed.
