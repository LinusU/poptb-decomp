# Word equality predicate

Status: **raw byte-exact**, 17/17 bytes. The entry VA `0x00177250` is embedded at `.rdata` RVAs `0x00194688` and `0x00194620`. Names are descriptive; no historical ownership is claimed.

The operation subtracts two from its word-sized input and returns whether the result is zero. Written as the natural unsigned equality `(unsigned long)(value-2)==0`, MSVC 4.2 reproduces the reference `sbb`/`neg` predicate exactly.

The reconstruction is [`word_equality_predicate.c`](../src/reconstructed/word_equality_predicate.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](word-equality-predicate-byteexact-report.json) has zero unmatched bytes. Historical names, exact class ownership, translation-unit membership, and final link order remain unverified.
