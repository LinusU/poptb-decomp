# Linked bit-clear operations

Status: **raw byte-exact**, 120/120 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `ClearLinkedLowBits` at `0x000f7660` scans the linked list beginning at global `0x890324`. For nodes whose byte mode at `+0x2a` is four, it clears bit `object->shift+3` in the node dword at `+0x92`. A direct-call scan found one caller at RVA `0x000cb382`.
- `ClearLinkedHighBits` at `0x000f76a0` performs the same scan but clears bit `object->shift+10`. A direct-call scan found one caller at RVA `0x000ca9fe`.

The reconstruction is [`linked_bit_clears.cpp`](../src/reconstructed/linked_bit_clears.cpp), ordinary C++ with no assembly. The natural linked-list loop reproduces MSVC 4.2's preserved `ebx/esi` allocation, byte-mode comparison against a materialized constant four, variable-count shift through `cl`, masked update, and latch order exactly. The strict unmasked comparison in [the report](linked-bit-clears-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](linked-bit-clears-ranges.json). Historical naming, list ownership, and final link order remain unverified.
