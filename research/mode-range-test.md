# Mode range test

Status: **raw byte-exact**, 38/38 bytes at `0x00099970`. The name is descriptive; no historical ownership is claimed.

`TestModeRange` returns one when the signed word at `0x89c6dd` is greater than five and less than eleven, and when bit one is clear in byte `0x895dab`; otherwise it returns zero. A direct-call scan found one caller at RVA `0x0001ab7f`.

The reconstruction is [`mode_range_test.cpp`](../src/reconstructed/mode_range_test.cpp), ordinary C++ with no assembly. A volatile-qualified word access preserves the reference's two independent memory comparisons instead of caching the word in a register. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so the global operands encode their original absolute addresses.

The linked map places `TestModeRange` at candidate RVA `0x00001000`. The strict unmasked comparison in [the report](mode-range-test-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](mode-range-test-ranges.json). Historical naming, mode ownership, translation-unit membership, and final whole-image link order remain unverified.
