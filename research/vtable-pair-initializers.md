# Vtable-pair object initializers

Status: **raw byte-exact**, 32/32 bytes across two methods. Names are descriptive; no historical class or vtable identity is claimed.

The two 16-byte methods are contiguous constructor-like thiscall leaves. Each returns the object in `eax`, stores a constant dword at object offset 0, stores zero at offset 4, and returns:

- `0x0012e0f0` stores constant `0x591b80`
- `0x0014e320` stores constant `0x591db8`

Direct `call rel32` references support both entries. The scan found references to `0x0012e0f0` at `0x0012739e`, `0x00128d45`, `0x00128e71`, `0x00128f33`, `0x0012a9a1`, and `0x00156a9b`; it found references to `0x0014e320` at `0x0012e29a`, `0x0012e2ba`, and `0x0014dd63`. The byte sequence uses `ecx` as the object without reading a stack argument and is consistent with the observed thiscall-shaped fastcall model used elsewhere in the project.

The reconstruction is [`vtable_pair_initializers.c`](../src/reconstructed/vtable_pair_initializers.c), ordinary C with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate places `InitializeVtable591b80Object` at candidate RVA `0x00001000` and `InitializeVtable591db8Object` at `0x00001010`. The strict unmasked comparison in [the report](vtable-pair-initializers-byteexact-report.json) matches all 32 reference bytes with zero unmatched candidate bytes. Historical names, class ownership, vtable identity, translation-unit membership, and final link order remain unverified.
