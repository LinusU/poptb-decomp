# Scattered object operations

Status: **raw byte-exact**, 73/73 bytes across six functions. Names are descriptive; no historical symbol is claimed.

The family contains three small byte/flag writers and three byte predicates. `TestObjectByte12Bit10Clear` requires an unsigned-byte local result to reproduce the reference's byte-register branch form, while `TestObjectByteB2Zero` has an unsigned-byte return type. `src/reconstructed/scattered_object_operations.c` uses ordinary C object-field access with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](scattered-object-operations-byteexact-report.json). Exact object ownership, historical names, translation-unit boundaries, and final link order remain unverified.
