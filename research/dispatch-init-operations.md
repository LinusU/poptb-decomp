# Dispatch and init operations (2 functions, 71 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `OpB0840` at `0x000b0840` (34 bytes) — stdcall four-argument forwarder: loads the object pointer from the global at `0x98ed34` into ecx and tail-dispatches a thiscall member with all four arguments — reproduced by invoking through a member call on the casted global. The forward target lies only 48 bytes ahead; converged in one iteration.
- `Obj7c6::M` at `0x0007c6a0` (37 bytes) — object initialization member: zeroes five byte fields in the reference's order (`+0x37` before `+0x34`/`+0x35`/`+0x36`/`+0x38`), runs an embedded-member operation at `+0x3c`, then zeroes the dword at `+0x70` — the store landing after the call is literal source ordering — and returns `this`.

Reconstruction notes: ordinary C++ in [`dispatch_init_operations.cpp`](../src/reconstructed/dispatch_init_operations.cpp); no assembly. See [the range manifest](dispatch-init-operations-ranges.json) and [the strict report](dispatch-init-operations-byteexact-report.json). Historical naming and ownership remain unverified.
