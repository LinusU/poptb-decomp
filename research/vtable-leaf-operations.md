# Vtable leaf operations

Status: **raw byte-exact**, 25/25 bytes. Names are descriptive; no historical class or method ownership is claimed.

These four adjacent vtable entries are embedded at `.rdata` RVAs `0x00193108`, `0x0019310c`, `0x00193148`, and `0x00193130`:

- `TailInner10` replaces its receiver with the inner object at outer `+0x04` and tail-jumps to that object's virtual slot `+0x10`.
- `GetObjectField10` returns outer dword `+0x10`.
- `GetConstantObjectAddress` returns constant VA `0x593120`.
- `ReturnZero8` returns zero and cleans two stack arguments.

The reconstruction is [`vtable_leaf_operations.c`](../src/reconstructed/vtable_leaf_operations.c), ordinary C++ with no assembly. Modeling the tail target as a no-argument virtual method reproduces the reference tail jump; this is an ABI-level model because the bytes themselves do not expose the downstream method's logical parameter list. `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](vtable-leaf-operations-byteexact-report.json) has zero unmatched bytes. Historical names, class layouts, translation-unit membership, and final link order remain unverified.
