# Buffered object copy

Status: **raw byte-exact**, 73/73 bytes. The name is descriptive; no historical symbol is claimed.

`BufferedCopyObject::CopyFromBuffer` uses the observed MSVC `thiscall` ABI and removes twelve bytes on return. The object has a data pointer at `+0x34`, current position at `+0x38`, and limit at `+0x3c`. The method computes `min(limit-position, amount)`, stores that count through the third argument, copies bytes from `data+position` to the destination using the MSVC `memcpy` intrinsic, advances `position` by the stored count, and returns whether the new position has reached the limit.

The copy is a compiler intrinsic expansion, not a linked CRT implementation or an assembly block. The pinned MSVC 4.2 `/O2 /MT` C++ probe was linked without CRT. The strict unmasked comparison in [the report](buffered-object-copy-byteexact-report.json) matched all 73 reference bytes. Complete object identity, historical naming, translation-unit boundaries, and final link order remain unverified.
