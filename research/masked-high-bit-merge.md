# Masked high-bit field merge

Status: **raw byte-exact**, 33/33 bytes. The name is descriptive; no historical object type is claimed.

`0x00176910` receives an object in `ecx` and one used stack argument. It masks object dword `+0x24` with the global mask at `0x5eb5bc`, masks the argument to 16 bits, multiplies that value by `0x4000000` (compiled as a left shift by 26), stores the masked old field, then stores the sum back to `+0x24`. One direct call at `0x0017017d` supports the entry.

The reconstruction is [`masked_high_bit_merge.c`](../src/reconstructed/masked_high_bit_merge.c), ordinary C with no assembly, compiled as C++ with MSVC `/TP`. The separate argument masking statement is significant: it reproduces the reference's retained redundant `and edx,0xffff` before the strength-reduced shift. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim about the original data layout.

The strict unmasked comparison in [the report](masked-high-bit-merge-byteexact-report.json) matches all 33 reference bytes with zero unmatched candidate bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.
