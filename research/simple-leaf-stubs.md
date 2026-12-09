# Simple leaf stubs

Status: **raw byte-exact**, 47/47 bytes across 41 directly called leaf functions. Names are descriptive. Thirty-eight functions are empty one-byte `ret` leaves; three are zero-return leaves (`xor eax,eax; ret`). Each entry is independently supported by at least one direct `call rel32` reference and by padding or adjacent-entry boundaries. The reconstruction is [`simple_leaf_stubs.c`](../src/reconstructed/simple_leaf_stubs.c), ordinary C with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate and strict unmasked comparison are recorded in [the report](simple-leaf-stubs-byteexact-report.json), with mappings in [the range manifest](simple-leaf-stubs-ranges.json). Historical names, class ownership, translation-unit membership, and final link order remain unverified.

| RVA | Bytes | Symbol |
|---|---:|---|
