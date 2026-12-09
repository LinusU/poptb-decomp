# Miscellaneous leaf methods

Status: **raw byte-exact**, 18/18 bytes across six methods. Names are descriptive; no historical ownership is claimed.

The batch contains two independently embedded empty one-argument methods, one empty three-argument method, and three independently embedded zero-result methods. Entry evidence includes `.rdata` RVAs `0x00191b3c`, `0x00192cf8`, `0x001930b0`, the repeated zero-result entries at `0x00194210`/`0x00194214`, and `0x001942ac`/`0x00194364`.

The reconstruction is [`miscellaneous_leaf_methods.c`](../src/reconstructed/miscellaneous_leaf_methods.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](miscellaneous-leaf-methods-byteexact-report.json) has zero unmatched bytes. Historical names, class ownership, translation-unit membership, and final link order remain unverified.
