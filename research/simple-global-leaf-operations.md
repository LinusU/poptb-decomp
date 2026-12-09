# Simple global leaf operations

Status: **raw byte-exact**, 47/47 bytes. Names are descriptive; no historical ownership is claimed.

`TestObjectRecordBit` scales a cdecl index by 164, tests bit zero of the byte at `0x89a409+index*164`, and returns `3` when set or zero otherwise. Three direct calls support it, beginning at `0x0007e5c4`.

`StoreScaledModeByte` zero-extends global byte `0x895db4`, shifts it left nine bits, and stores the result in object dword `+0x34`. Its entry VA is embedded at `.rdata` RVA `0x001d95ac`.

The reconstruction is [`simple_global_leaf_operations.c`](../src/reconstructed/simple_global_leaf_operations.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](simple-global-leaf-byteexact-report.json) has zero unmatched bytes. Historical names, object meaning, translation-unit membership, and final link order remain unverified.
