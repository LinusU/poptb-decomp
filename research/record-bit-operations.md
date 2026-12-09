# Record bit operations

Status: **raw byte-exact**, 101/101 bytes across two functions. Names are descriptive; no historical ownership is claimed.

`ClearRecordBits` at `0x00008e50` has one direct caller at `0x0009161f`. It computes a 56-byte record offset, forms `~(1<<bit)`, and clears that bit in three unaligned dword fields at `0x0096070e`, `0x00960716`, and `0x00960712` relative to the indexed record. Writing the complement expression at the uses is significant: MSVC 4.2 then chooses the reference's `eax` mask and `edx` record-offset allocation.

`SetRecordBit` at `0x00008e90` has one direct caller at `0x000fb0a4`. It forms `1<<bit` and sets the bit in either the `+0x16` or `+0x12` dword field depending on byte argument `use_last`. A 56-byte stride model reproduces the reference's `7*index` then scale-8 calculation.

The reconstruction is [`record_bit_operations.c`](../src/reconstructed/record_bit_operations.c), ordinary C with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](record-bit-operations-byteexact-report.json) has zero unmatched bytes. Historical record ownership and the surrounding table layout remain unverified.
