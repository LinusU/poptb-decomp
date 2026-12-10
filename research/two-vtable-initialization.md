# Two-vtable initialization

Status: **raw byte-exact**, 24/24 bytes at `0x000e4550`. Names are descriptive.

`TwoVtableObject::Initialize` stores base vtable `0x0058f190`, preserves the object in `esi`, calls the downstream initialization operation at `0x00109440`, stores derived vtable `0x0058f860`, and returns the object. A direct-call scan found 3 callers, beginning at RVA `0x000e4541`.

The reconstruction is [`two_vtable_initialization.cpp`](../src/reconstructed/two_vtable_initialization.cpp), ordinary C++ with no assembly. Harness-only filler reproduces the forward call displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](two-vtable-initialization-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](two-vtable-initialization-ranges.json). Historical naming, class membership, vtable provenance, translation-unit membership, and final link order remain unverified.
