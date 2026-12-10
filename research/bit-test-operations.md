# Bit test operations (2 entries)

Status: **raw byte-exact**, 76/76 bytes across two entries with direct caller evidence.

| function | range | bytes |
|---|---|---:|
| TestShiftedBits | `[0x000f3ef0,0x000f3f16)` | 38 |
| Obj12e::Operation | `[0x0012e220,0x0012e246)` | 38 |

Recovered behavior:

- `TestShiftedBits` is a branchless leaf: computes `1 << (byte[+0xc22] + 4)` and tests the mask against the byte at the second object's `+0xf`, returning the boolean via the `cmp edx,1; sbb eax,eax; inc eax` idiom. Significant codegen finding: the reference zero-extends the second byte with the `xor ecx,ecx; mov cl` pair rather than `movzx` — reproduced by an explicit **`(unsigned char)` cast** on the byte read (the plain dereference emits `movzx` instead).
- `Obj12e::Operation` is a thiscall member: forwards the argument to a `__fastcall` target, then — when the field at `+4` is non-null — passes it to **vtable slot 6** (`+0x18`) of the argument object, and finally replaces the field with the argument. The register layout (`edi`=this, `esi`=argument, virtual `ecx` reload) falls out naturally.

Reconstruction notes: ordinary C++ in [`bit_test_operations.cpp`](../src/reconstructed/bit_test_operations.cpp); no assembly. One filler iteration for the forward call displacement. See [the range manifest](bit-test-operations-ranges.json) and [the strict report](bit-test-operations-byteexact-report.json). Historical naming and ownership remain unverified.
