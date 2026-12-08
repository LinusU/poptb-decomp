# Object state initializer (`0x0016e120`)

Status: **raw byte-exact**, 23/23 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0016e120,0x0016e137)`. Under the observed thiscall ABI it zeroes the word at object `+0x00` and dwords at `+0x10`, `+0x14`, `+0x04`, `+0x20`, and `+0x1c` in that order, returns the object pointer, and uses no stack arguments. Exact field semantics remain unverified.

`src/reconstructed/object_state_initialize.c` implements the method as a real C++ member function. No assembly or machine-code stubs are used. The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-state-initialize-byteexact-report.json) is exact. Source SHA-256 `fb93fbd465bb056282c84c706900c0ae3270ddff116295e81bbe69a93863aee4`; candidate SHA-256 `40190343fe6a3c5c589fe12b0cc7bb05ff90df8392b437dc66f36b43e0779d85`. Exact names, source spelling, translation unit, and final link order remain unverified.
