# Conditional object operations (7 entries)

Status: **raw byte-exact**, 203/203 bytes across seven functions, all with direct caller evidence.

| function | rva | bytes |
|---|---|---:|
| ClearFlagAndForward | `0x000f1b90` | 24 |
| ConditionalConfigure151 | `0x00151390` | 31 |
| CallAndDecrement | `0x001594f0` | 31 |
| Obj159::StoreForward | `0x00159fa0` | 31 |
| Obj174f::CloseAndClear | `0x00174f20` | 31 |
| ForwardWordPair6e | `0x0006e910` | 29 |
| Obj176d::ReleaseForward | `0x00176db0` | 31 |

Recovered behavior:

- `ClearFlagAndForward` — clears bit `0x10000` of the dword at object `+0x93d` and forwards the object. Notably `+0x93d` is **not dword-aligned**, reproduced with byte-pointer arithmetic rather than a struct member (MSVC would align a natural member to `+0x940`).
- `ConditionalConfigure151` — when the first argument is nonzero, invokes the target with two embedded table pointers `0x5e2480`/`0x5e1734` bracketing the second argument.
- `CallAndDecrement` — conditionally forwards the object, then unconditionally decrements the counter at `0x5e22f8` and returns 1 (`__stdcall`).
- `Obj159::StoreForward` — member storing the argument at `+0x10`, forwarding it, writing the result to both `+0x14` and `+0x18`, returning 0.
- `Obj174f::CloseAndClear` — member closing the sub-object at `+0xc` through a thiscall member and zeroing both `+0xc` and `+0x10` when present.
- `ForwardWordPair6e` — sign-extends the shorts at `0x89c6d1`/`0x89c6cf` and forwards them as the trailing pair of a four-argument call `(0, 0, w2, w1)`.
- `Obj176d::ReleaseForward` — member: virtual call slot 3 on the sub-object at `+0x2c`, nulls the field, then an unconditional member forward — the branch skips only the release pair.

Negative result: `0x000998e0` (call-then-clear-bit-2) — MSVC 4.2 **always** uses the imm8 sign-extended encoding `83 25 xx fb` for the mask `0xfffffffb` across six source variants (int/unsigned widths, explicit casts, temporaries, bitfield member), while the reference uses the imm32 form `81 25 xx ff ff ff fb` — a pure encoding-width artifact likely belonging to a differently-optimized original translation unit. Documented; not reconstructable in the harness as-is.

Reconstruction notes: ordinary C++ in [`conditional_object_operations.cpp`](../src/reconstructed/conditional_object_operations.cpp); no assembly. See [the range manifest](conditional-object-operations-ranges.json) and [the strict report](conditional-object-operations-byteexact-report.json). Historical naming and ownership remain unverified.
