# Indexed record bit test

Status: **raw byte-exact**, 25/25 bytes. The name is descriptive; no historical record ownership is claimed.

The cdecl function scales its index by 30, reads a zero-extended word at `0x5a219c+index*30`, and returns the isolated `0x100` bit. Twenty-five direct `call rel32` sites support the entry, beginning at `0x0003114e`.

The reconstruction is [`indexed_record_bit_test.c`](../src/reconstructed/indexed_record_bit_test.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](indexed-record-bit-test-byteexact-report.json) has zero unmatched bytes. Historical names, record meaning, translation-unit membership, and final link order remain unverified.
