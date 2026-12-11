# Validate and dispatch operations (2 functions, 84 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `ValidateF39f0` at `0x000f39f0` (41 bytes) — pure leaf validating marker byte `0x21` at object `+0x2c`, with mode byte `+0x2d` equal to 3 short-circuiting success, mode 2 requiring the level byte at `+0xa8` above 4. Key reusable codegen fact: writing the whole test as **one boolean expression** (`if (marker==0x21 && (mode==3 || (mode==2 && level>4))) return 1; return 0;`) reproduces MSVC's short-circuit branch layout exactly — the `||` compiles to the forward `je` into the shared return-1 tail and all failure paths share one return-0 tail. Nested if/return forms compile to inverted early-return blocks instead (verified negative).
- `Dispatch14c260` at `0x0014c260` (43 bytes) — invokes the function pointer stored at object `+0x50` with object plus two arguments when present (`call edx` indirect, cdecl cleanup), otherwise falls back to a direct operation with the constant at `0x005e1588`. The fallback target lies forward at `0x00150210`; single-axis iteration converged in one round.

Reconstruction notes: ordinary C++ in [`validate_dispatch_operations.cpp`](../src/reconstructed/validate_dispatch_operations.cpp); no assembly. See [the range manifest](validate-dispatch-operations-ranges.json) and [the strict report](validate-dispatch-operations-byteexact-report.json). Historical naming and ownership remain unverified.
