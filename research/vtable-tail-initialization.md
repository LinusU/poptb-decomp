# Vtable tail initialization

Status: **raw byte-exact**, 11/11 bytes at `0x00011620`. Names are descriptive.

`VtableTailObject::Initialize` stores vtable value `0x0058f0c0` in the first object field and tail-calls the downstream initialization operation at `0x00127320` with the object still in `ecx`. The entry is inventory lead `0x00011620`, aligned after `int3` padding; a direct-call scan found no direct callers, consistent with virtual or indirect use. The downstream operation is layout evidence only and is not claimed by this reconstruction.

The reconstruction is [`vtable_tail_initialization.cpp`](../src/reconstructed/vtable_tail_initialization.cpp), ordinary C++ with no assembly. A fastcall downstream declaration reproduces MSVC 4.2's exact tail jump. Harness-only filler reproduces the long forward displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](vtable-tail-initialization-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](vtable-tail-initialization-ranges.json). Historical naming, class membership, vtable provenance, translation-unit membership, and final link order remain unverified.
