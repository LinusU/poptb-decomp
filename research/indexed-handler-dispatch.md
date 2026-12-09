# Indexed handler dispatch

Status: **raw byte-exact**, 21/21 bytes. The names are descriptive; no historical ownership is claimed.

`DispatchIndexedHandler` at `0x000c3970` loads index dword `0x749cd8`, selects the first dword of the corresponding 32-byte record based at `0x5d9ca4`, and tail-jumps to that handler when nonzero. A direct-call scan found three callers, beginning at RVA `0x00010708`.

The reconstruction is [`indexed_handler_dispatch.c`](../src/reconstructed/indexed_handler_dispatch.c), ordinary C with no assembly. The harness uses controlled spanning-array placement for the index dword and record table; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](indexed-handler-dispatch-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indexed-handler-dispatch-ranges.json). Historical names, table ownership, translation-unit membership, and final link order remain unverified.
