# Object copy initialization

Status: **raw byte-exact**, 36/36 bytes at `0x00177330`. Names are descriptive.

`InitializeFromFields` invokes the base initialization operation at `0x001771c0`, stores the observed vtable-address constant `0x594658`, copies dword fields `+0x20` and `+0x24` from its argument into object fields `+0x34` and `+0x38`, and returns the object pointer. A direct-call scan found 1 callers, beginning at RVA `0x017033b`.

The reconstruction is [`object_copy_init.cpp`](../src/reconstructed/object_copy_init.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](object-copy-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-copy-init-ranges.json). Historical naming, inheritance, vtable ownership, object semantics, translation-unit membership, and final link order remain unverified.
