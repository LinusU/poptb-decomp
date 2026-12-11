# Hook guard operation (1 function, 59 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `Op89e10` at `0x00089e10` (59 bytes) — re-entrancy guard around a hook dispatch: invokes an operation; on success (nonzero) and when the flag dword at `0x5ae2f4` is clear, sets it to 1 and — when the object pointer at `0x89ce75` is nonzero — tail-jumps into a thiscall member on that object (the terminal `jmp` reproduced naturally by the call in tail position of the nested void path). On operation failure the flag is zeroed instead. The forward-jump layout with the shared zero-store tail is reproduced by the positive-nesting if/else form; the early-return formulation inverts the first test (verified negative).

Reconstruction notes: ordinary C++ in [`hook_guard_operation.cpp`](../src/reconstructed/hook_guard_operation.cpp); no assembly. See [the range manifest](hook-guard-operation-ranges.json) and [the strict report](hook-guard-operation-byteexact-report.json). Historical naming and ownership remain unverified.
