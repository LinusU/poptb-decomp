# Framed indexed invocation

Status: **raw byte-exact**, 23/23 bytes. The names are descriptive; no historical ownership is claimed.

`InvokeFramedIndexed` at `0x0015e080` indexes the pointer table based at `0x5e26c8`, passes the selected pointer through external indirect slot `0xd0c680`, and returns the downstream result. A direct-call scan found 48 callers, beginning at RVA `0x0015be12`.

The reconstruction is [`framed_indexed_invocation.c`](../src/reconstructed/framed_indexed_invocation.c), ordinary C with no assembly. Unlike the usual frameless `/O2` probes, this translation unit was compiled `/O2 /MT /Oy-`; disabling frame-pointer omission reproduces the reference’s otherwise unused `ebp` frame exactly. This suggests the original translation unit, or at least this function family, was compiled with frame pointers enabled, but that broader build-system conclusion remains unverified.

The harness uses controlled spanning-array placement for the table and indirect slot; that placement is harness evidence only. The strict unmasked comparison in [the report](framed-indexed-invocation-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](framed-indexed-invocation-ranges.json). Historical names, table ownership, translation-unit membership, and final link order remain unverified.
