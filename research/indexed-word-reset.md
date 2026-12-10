# Indexed word reset

Status: **raw byte-exact**, 25/25 bytes at `0x000935a0`. Names are descriptive.

`ResetIndexedWord` accepts a signed byte index. Unless the index is `-1`, it sign-extends the index, scales it by 24, and clears the word at `0x0093a7ae + index * 24`. MSVC 4.2 strength-reduces the constant multiply into the reference's exact `lea` plus scale-eight addressing sequence. A direct-call scan found one caller at RVA `0x00005482`.

The reconstruction is [`indexed_word_reset.cpp`](../src/reconstructed/indexed_word_reset.cpp), ordinary C++ with no assembly. Absolute image addresses are represented as constant pointers because this leaf needs no harness relocation scaffolding. The strict unmasked comparison in [the report](indexed-word-reset-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indexed-word-reset-ranges.json). Historical naming, table layout, translation-unit membership, and final link order remain unverified.
