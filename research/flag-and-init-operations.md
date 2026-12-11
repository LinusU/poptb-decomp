# Flag, init, and invoke operations (3 functions, 140 bytes)

Status: **raw byte-exact** for all three ranges, direct caller evidence each, aligned and `int3`-delimited.

- `SetFlag2cd90` at `0x0002cd90` (49 bytes) — byte-parameter mode switch: ors or ands bit `0x8000` of the flags dword at `0x00895da8` and calls the same notification target with argument zero on both paths. The unsigned-char parameter reproduces the byte-wide compare at `[esp+4]`.
- `Init2d0f0` at `0x0002d0f0` (63 bytes) — `thiscall` four-field initializer: stores the four arguments interleaved with the evaluation of a four-argument cdecl call whose parameter order is `(a,c,d,b)` — push order is strictly right-to-left but the stores interleave. Clears the dword at `0x00d1c004` and stores `0xff` in the byte at `0x00d1c008` afterwards.
- `Invoke287c0` at `0x000287c0` (28 bytes) — sibling of the `0x00028780` logger: loads the root object through the pointer at `0x00afc2f4`, takes its member at `+0x648`, and invokes vtable slot `0x5c` with the object pushed as the first argument (stdcall-shaped indirect call). Notably this typedef-indirect form reproduced exactly with no filler iteration — the same form is the correct structural family for `0x00028780`, whose remaining diff is register coloring only.

Reconstruction notes: ordinary C++ in [`flag_and_init_operations.cpp`](../src/reconstructed/flag_and_init_operations.cpp); no assembly. See [the range manifest](flag-and-init-operations-ranges.json) and [the strict report](flag-and-init-operations-byteexact-report.json). Historical naming and ownership remain unverified.
