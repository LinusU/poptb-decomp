# Flagged dispatch operations (2 functions, 80 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Op8eab0` at `0x0008eab0` (40 bytes) — invokes an operation with constant 2, then when the global byte at `0x6841e7` is not `0xff` passes the byte and the argument to a second operation.
- `Op8eae0` at `0x0008eae0` (40 bytes) — identical twin with constant 3.

Reconstruction notes: ordinary C++ in [`flagged_dispatch_operations.cpp`](../src/reconstructed/flagged_dispatch_operations.cpp); no assembly. The second callee's parameter order was pinned by the push sequence: the byte goes on the stack top, making it the first parameter — and its `unsigned char` type reproduces the bare `mov cl` partial-register load (the int-parameter form compiles to `mov al` through eax, verified negative). Both backward axes share targets across the twins; each converged in 3 iterations. See [the range manifest](flagged-dispatch-operations-ranges.json) and [the strict report](flagged-dispatch-operations-byteexact-report.json). Historical naming and ownership remain unverified.
