# Stream leaf operations

Status: **raw byte-exact**, 47/47 bytes. Names are descriptive; no historical ownership is claimed.

`StreamObject::Consume` caps its requested amount at the remaining byte count `end-position`, writes the consumed amount through its output pointer, advances `position`, and returns whether the stream is exhausted. `MaskLowBit` returns bit zero of its argument. Their entry VAs are embedded at adjacent `.rdata` locations: `0x001948f0`/`0x00194958` for the stream operation and `0x00194900`/`0x00194968` for the mask predicate.

The reconstruction is [`stream_leaf_operations.c`](../src/reconstructed/stream_leaf_operations.c), ordinary C++-compiled member/procedural source with no assembly. The conditional-expression form `count=count<amount?count:amount` is significant because MSVC 4.2 uses it to select the reference comparison direction and unsigned branch. The strict unmasked comparison in [the report](stream-leaf-operations-byteexact-report.json) has zero unmatched bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.
