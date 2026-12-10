# LockedOperation167 at `0x00167a00` (40 bytes)

Status: **raw byte-exact**, 40/40 bytes, direct caller evidence.

Recovered behavior: a scoped lock/unlock wrapper — locks slot 11, invokes the intermediate operation on the object, unlocks slot 11, and returns the operation result. The lock/unlock callees are **cdecl** (caller-side `add esp,4` cleanup after each one-argument call); the two backward targets lie 0x70 bytes apart far behind the wrapper, which is why the earlier coupled harness oscillated — placing each backward target behind its own precisely-sized filler (`0x6f` between the stubs, `0x997f` after) reproduces both displacements simultaneously, and the converged geometry independently corroborates the reference target spacing.

Notable ABI detail: the reference reloads `[esp+0xc]` for the middle call argument; this falls out when the first parameter is forwarded, not the second (verified negative result for the two-argument-forward form, which emits `[esp+0x10]`).

Reconstruction notes: ordinary C++ in [`locked_operation.cpp`](../src/reconstructed/locked_operation.cpp); no assembly. See [the range manifest](locked-operation-ranges.json) and [the strict report](locked-operation-byteexact-report.json). Historical naming and ownership remain unverified.
