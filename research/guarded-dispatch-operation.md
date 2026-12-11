# Guarded dispatch operation (1 function, 58 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `OpB2540` at `0x000b2540` (58 bytes) — two-stage dispatch through the shared object at `0xafc2f4` (the same object as `OpB2200`): clears the dword at `0x5cdf8c`, invokes member one with argument 1, invokes a stdcall three-argument intermediate operation `(0, 0, 1)` — identified as stdcall by the absent caller cleanup — and feeds its result into member two. The return is the unsigned booleanize `(unsigned)r >= 1 ? -1 : 0`, which reproduces the reference's `cmp eax,1 / mov eax,0 / adc eax,-1` tail exactly (the signed `r>=1` form compiles branchy — verified negative).

Reconstruction notes: ordinary C++ in [`guarded_dispatch_operation.cpp`](../src/reconstructed/guarded_dispatch_operation.cpp); no assembly. See [the range manifest](guarded-dispatch-operation-ranges.json) and [the strict report](guarded-dispatch-operation-byteexact-report.json). Historical naming and ownership remain unverified.
