# Indexed mask bit result

Status: **raw byte-exact**, 27/27 bytes. The name is descriptive; no historical ownership is claimed.

The cdecl function takes a byte shift count, tests the corresponding bit in global dword `0x96aa82`, and returns `4` when set or zero otherwise. A direct `call rel32` at `0x0009e88a` supports the entry.

The reconstruction is [`indexed_mask_bit_result.c`](../src/reconstructed/indexed_mask_bit_result.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](indexed-mask-bit-result-byteexact-report.json) has zero unmatched bytes. Historical names, bit meaning, translation-unit membership, and final link order remain unverified.
