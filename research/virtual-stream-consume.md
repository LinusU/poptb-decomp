# Virtual stream consume

Status: **raw byte-exact**, 56/56 bytes. The name is descriptive; no historical class or method ownership is claimed.

`ConsumeVirtualStream` caps its requested amount at the remaining byte count `end-position`, writes the consumed amount through its output pointer, invokes the object's virtual slot `+0x6c` with the source pointer and consumed count, advances `position`, and returns whether the stream is exhausted. Its entry VA is embedded at `.rdata` RVAs `0x00194ab0` and `0x00194b28`.

The reconstruction is [`virtual_stream_consume.c`](../src/reconstructed/virtual_stream_consume.c), ordinary C++ with no assembly. Direct virtual dispatch and the conditional-expression minimum reproduce MSVC 4.2's exact comparison direction, argument schedule, and boolean form. The strict unmasked comparison in [the report](virtual-stream-consume-byteexact-report.json) has zero unmatched bytes. Historical names, class layout, translation-unit membership, and final link order remain unverified.
