# Math and object initialization operations

Status: **raw byte-exact**, 149/149 bytes across four functions. Names are descriptive; no historical symbol is claimed.

The family contains a three-argument object mode initializer, a stdcall packed-coordinate clamp, a pointer-addition overflow helper, and a thiscall range-record initializer. The range-record method returns the output record pointer; that return value is required to reproduce the reference register allocation. Its class also declares three adjacent evidence-based operations whose implementations remain pending; the complete class interface is needed to reproduce MSVC 4.2's comparison operand order.

`src/reconstructed/math_object_operations.c` uses ordinary C++ compiled with MSVC `/TP` and no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](math-object-operations-byteexact-report.json). Exact object ownership, the meaning of constants `0x54c2c0` and `0x591b38`, historical names, translation-unit boundaries, and final link order remain unverified.
