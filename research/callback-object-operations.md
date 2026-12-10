# Callback object operations (5 entries)

Status: **raw byte-exact**, 176/176 bytes across five entries, all with direct caller evidence (`NotifyPair` has 47, `UpdateWhenClear` has 39).

| function | range | bytes |
|---|---|---:|
| NotifyPair | `[0x00151210,0x00151235)` | 37 |
| UpdateWhenClear | `[0x00001b10,0x00001b36)` | 38 |
| FreeAndClearBa5 | `[0x000ba5d0,0x000ba5f2)` | 34 |
| ForwardPairLocal | `[0x0009d010,0x0009d031)` | 33 |
| Holder129::CloseAndClear | `[0x00129fc0,0x00129fe5)` | 37 |

Recovered behavior:

- `NotifyPair` is a sibling of `DispatchOrFallback` (same object family): invokes the callback at field `+0x40` when present, then **always** invokes the direct operation — the conditional is not an either/or.
- `UpdateWhenClear` — when bit `0x10` of byte `+0xe` is clear: invoke the first operation, store the byte argument into field `+0x2c`, invoke the second.
- `FreeAndClearBa5` frees and zeroes the global at `0x008922d8` when non-null.
- `ForwardPairLocal` copies both arguments into a local 8-byte pair and passes its address.
- `CloseAndClear` calls through the **import-style pointer slot** at `0x00d0c588` — significant finding: the callee is `__stdcall` (no caller cleanup in the reference), and failure returns -1 without clearing the field.

Negative result: the stream byte-read at `0x00160a00` (18 callers, a CRT-style `--cnt >= 0 ? *ptr++ : slow` shape) is structurally solved but the reference places the object in `edx` and the buffer pointer in `ecx` — MSVC in the harness deterministically inverts them across three source formulations (if-form, locals-form, ternary-form). Same register-coloring noise class as the scan-loop family; documented in the probe artifacts.

Reconstruction notes: ordinary C++ in [`callback_object_operations.cpp`](../src/reconstructed/callback_object_operations.cpp); no assembly. One coupled filler iteration for five displacements. See [the range manifest](callback-object-operations-ranges.json) and [the strict report](callback-object-operations-byteexact-report.json). Historical naming and ownership remain unverified.
