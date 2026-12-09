# Indexed word device invocation

Status: **raw byte-exact**, 83/83 bytes. Names are descriptive; no historical ownership is claimed.

`InvokeIndexedWord` first invokes virtual slot zero. If that predicate succeeds, it validates the first argument as a signed index no greater than object field `+0x04` and validates the second argument as a signed table index in `[0,0x7f]`. It then invokes external table slot `0xd0c7dc` with the object handle at `+0x0c`, the first argument, zero, and the word table entry indexed by the second argument at `0x005e4c90`. A nonzero external result maps to zero and any validation or zero external result maps to `-1`. The entry VA is embedded at `.rdata` RVA `0x00193fc0`.

The reconstruction is [`indexed_word_device_invocation.c`](../src/reconstructed/indexed_word_device_invocation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](indexed-word-device-invocation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
