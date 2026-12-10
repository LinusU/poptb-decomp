# Table boolean invocations

Status: **raw byte-exact**, 48/48 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `InvokeTableQuadBoolean` at `0x00176350` loads the object at outer field `+0x04`, invokes table slot `+0x30` with that object followed by `0,0,1`, and returns `-1` for a nonzero result or zero otherwise. A direct-call scan found one caller at RVA `0x0016f053`.
- `InvokeTableUnaryBoolean` at `0x00176370` loads the same field, invokes table slot `+0x48` with the object as its only explicit argument, and applies the same nonzero-to-`-1` conversion. A direct-call scan found one caller at RVA `0x0016f19c`.

The reconstruction is [`table_boolean_invocations.cpp`](../src/reconstructed/table_boolean_invocations.cpp), ordinary C++ with no assembly. The functions use explicit table structures because the object is passed as a stack argument rather than through the C++ `thiscall` receiver register. The established `result ? -1 : 0` formulation reproduces MSVC 4.2's compact `cmp`/`adc` result form exactly.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](table-boolean-invocations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](table-boolean-invocations-ranges.json). Historical names, table ownership, translation-unit membership, and final link order remain unverified.
