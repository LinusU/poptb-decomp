# Ascending strided fills

Status: **raw byte-exact**, 49/49 bytes across two operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

The pair writes increasing induction values into sparse byte and word arrays:

- `0x0002c150` starts at `0x89ddea`, stores the low byte of a counter beginning at zero, advances by `0xc65`, increments the counter, and continues while the cursor is below `0x8a0f7e`. Size: 23 bytes. A direct call at `0x000a512f` supports the entry.
- `0x000ed880` starts at `0x8e0428`, stores the low word of a counter beginning at zero at cursor offset `+0x24`, advances by `0xb3`, increments the counter, and stops after `0x7d0` iterations. Size: 26 bytes. A direct call at `0x000a512a` supports the entry.

These are ascending fills, not zeroing loops: each store uses the low bits of the induction variable before the increment. The reconstruction is [`ascending_strided_fills.c`](../src/reconstructed/ascending_strided_fills.c), ordinary C with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate maps the two functions to candidate RVAs `0x00001000` and `0x00001020`. The strict unmasked comparison in [the report](ascending-strided-fills-byteexact-report.json) matches all 49 reference bytes with zero unmatched candidate bytes.

The absolute addresses and strides are exact instruction evidence only. Buffer meaning, ownership, historical names, translation-unit membership, and final link order remain unverified.
