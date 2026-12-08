# Six-field object operations

Status: **raw byte-exact**, 113/113 bytes across three functions. `SixFieldObject`, `InitializeLeading`, `InitializeTrailing`, and `CopyFrom` are descriptive names; no historical symbols or complete object identity are claimed.

The observed methods operate on six adjacent dword fields. The first initializer stores three arguments in the leading fields and clears the trailing three; the second clears the leading fields and stores its arguments in the trailing three. Both return the object pointer. The copy method transfers all six fields from another object and returns no value. All three use the thiscall shape observed in the reference: the object pointer arrives in `ecx`, stack arguments are removed by the callee, and the initializers return `this` in `eax`.

The reconstruction in `src/reconstructed/six_field_object.c` is ordinary C++ compiled as C++ with MSVC `/TP`; it contains no assembly. The pinned MSVC 4.2 `/O2 /MT` probe placed `InitializeLeading` at candidate RVA `0x1000`, `InitializeTrailing` at `0x1030`, and `CopyFrom` at `0x1060`. The strict unmasked comparison in [the report](six-field-object-byteexact-report.json) matched all 113 reference bytes. The complete object type, historical naming, translation-unit boundaries, and final link order remain unverified.
