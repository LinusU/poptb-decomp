# External object invocations

Status: **raw byte-exact**, 54/54 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `InvokeExternalObjectZero` at `0x000998a0` loads the object pointer at `0x599c38` into the observed C++ receiver register and invokes external member-function slot `0xd0c9ac` with zero. A direct-call scan found one caller at RVA `0x0000f9d0`.
- `InvokeExternalOctupleBoolean` at `0x0012b4b0` invokes external stdcall slot `0xd0c6d4` with the three input arguments followed by five zeros. It converts the result with the inverse boolean form: zero becomes `-1` and a positive nonzero result becomes zero. A direct-call scan found one caller at RVA `0x0012b448`.

The reconstruction is [`external_object_invocations.cpp`](../src/reconstructed/external_object_invocations.cpp), ordinary C++ with no assembly. Modeling the first operation as invocation through a pointer to a C++ member function is important: MSVC 4.2 naturally loads the object into `ecx` and calls the code pointer indirectly. This reproduces the reference exactly without a compiler-specific `__thiscall` function-pointer extension, which MSVC 4.2 does not support. The second operation's `result ? 0 : -1` expression reproduces the reference's compact `cmp`/`sbb` conversion.

The strict unmasked comparison in [the report](external-object-invocations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](external-object-invocations-ranges.json). Historical names, external table ownership, translation-unit membership, and final link order remain unverified.
