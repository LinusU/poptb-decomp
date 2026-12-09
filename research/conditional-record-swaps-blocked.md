# Conditional record-swap probe (`0x0017b3c0`)

Status: **blocked negative result**, not counted as byte-exact.

The 53-byte reference is an ecx-object operation with no stack arguments. It conditionally swaps record fields `+0x1c/+0x20` when field `+0x20` is nonzero and owner field `+0x4c` equals one, then conditionally swaps record fields `+0x4c/+0x50` when bit `0x800` is set in record field `+0x04`.

A readable fastcall probe reproduced the first swap almost exactly. `/G5` is important evidence: it makes MSVC load record field `+0x04` into a dword register and emit the reference's `test dh,8`; without `/G5`, MSVC uses the shorter byte-memory test. However `/G5` also preloads owner field `+0x4c` into `ebx` for the first comparison, adding a save/restore the reference does not have. `/Os` suppresses that preload but reverts the bit test to byte-memory form. Duplicated-condition and union/bitfield variants can force a full dword load without `/G5`, but then retain an extra `and` or introduce stack traffic. None of 225 small translation-unit context probes matched either.

The remaining differences are therefore compiler scheduling/allocation rather than uncertain semantics: prologue interleaving, memory-compare versus preloaded compare, dword versus byte bit test, swap temporary register order, and whether the final owner-record reload uses `ecx` or `eax`. Nonmatching source was not committed.
