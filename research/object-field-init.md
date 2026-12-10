# Object field initialization

Status: **raw byte-exact**, 32/32 bytes at `0x00177820`. Names are descriptive.

`InitializeWithFields` invokes the base initialization operation at `0x00177680` with its second argument, stores the observed vtable-address constant `0x594868`, stores its first argument in the object dword at offset `+0x44`, and returns the object pointer using the observed receiver-in-`ecx` convention with two stack arguments. A direct-call scan found 1 callers, beginning at RVA `0x0170929`.

The reconstruction is [`object_field_init.cpp`](../src/reconstructed/object_field_init.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](object-field-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-field-init-ranges.json). Historical naming, inheritance, vtable ownership, object semantics, translation-unit membership, and final link order remain unverified.
