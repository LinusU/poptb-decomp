# Graphics object initialization

Status: **raw byte-exact**, 42/42 bytes at `0x00177030`. Names are descriptive.

`InitializeGraphicsObject` invokes the base initialization operation at `0x00176d00`, stores the observed vtable-address constant `0x594580`, clears dword fields at object offsets `+0x3c40` and `+0x3c3c`, stores the IEEE-754 bit pattern `0x3f800000` at offset `+0x3c44`, and returns the object pointer. A direct-call scan found 1 callers, beginning at RVA `0x01703c3`.

The reconstruction is [`graphics_object_init.cpp`](../src/reconstructed/graphics_object_init.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the backward call displacement; filler and the empty downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](graphics-object-init-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](graphics-object-init-ranges.json). Historical naming, inheritance, vtable ownership, object semantics, translation-unit membership, and final link order remain unverified.
