# Buffered byte-transfer probe (`0x0012ece0`)

Status: **blocked negative result**, not counted as byte-exact.

The 76-byte function is semantically clear. Its object argument points to an input record at `+0x1c`; it copies `min(input+0x14, object+0x10)` bytes from `input+0x10` to `object+0x0c`, advances both cursors and the object total at `+0x14`, decrements both remaining counts, and resets the input cursor from `input+0x08` when the input remaining count reaches zero.

A readable C probe reproduces the comparison, update ordering, reload pattern, and epilogue closely. The central blocker is the copy expansion: the reference uses exactly `mov ecx,edx; rep movsb`, while every tested MSVC 4.2 `memcpy` intrinsic form expands variable-count copies as dword `rep movsd` plus residual `rep movsb`. This was invariant across `/O1`, `/O2`, `/Os`, `/Oa`, `/Ow`, `/Og`, `/Ox`, `/Ob0`, `/G3` and `/G5`, altered count types, and altered memcpy prototypes. `memmove` is not an x86 intrinsic in this compiler and emits a call. Manual byte loops compile to explicit load/increment/store loops, not string instructions.

The narrow-count probes are still useful compiler evidence: casting the count to a byte sometimes reproduced the reference prologue and object/count register allocation (`push ebx; push esi; mov ebx,[esp+0xc]; push edi`), but added byte truncation and retained the dword-copy expansion. Thus the remaining problem is not only register allocation. Nonmatching source was not committed.
