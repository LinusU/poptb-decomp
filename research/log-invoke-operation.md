# Log invoke operation

Status: **raw byte-exact** for the one range, direct caller evidence, aligned and `int3`-delimited.

- `LogInvoke28780` at `0x00028780` (59 bytes) — guarded logging invocation: when the flag dword at `0x0059c28c` and the parameter are both nonzero, resolves the root object through the pointer at `0x00afc2f4`, takes its member at `+0x648`, and invokes vtable slot `0x78` with the object pushed first — argument values 4, 3, the string at `0x006712d8`, the flag value, the string at `0x0065adc8`, the parameter, and 8. The typedef-indirect stdcall-shaped form reproduces the reference exactly; the true-virtual-call form is a verified negative (MSVC uses `ecx` for `this` in virtual calls and does not push the object).

Reconstruction notes: ordinary C++ in [`log_invoke_operation.cpp`](../src/reconstructed/log_invoke_operation.cpp); no assembly. See [the range manifest](log-invoke-operation-ranges.json) and [the strict report](log-invoke-operation-byteexact-report.json). Historical naming and ownership remain unverified.
