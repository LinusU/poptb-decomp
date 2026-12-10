# Vector and slot operations (2 functions, 100 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each, aligned and `int3`-delimited.

- `Append251` at `0x00025140` (63 bytes) — `thiscall` vector push-back: when count reaches capacity, shifts the array down by one element with a three-argument move helper `(data, data+4, capacity*4-4)` and decrements the count, then stores the new element and updates count and the mirror field at +8. Notable: the move size is pure capacity arithmetic (`lea eax,[eax*4-4]`), not a pointer difference — writing it as a byte *count* reproduces the reference exactly.
- `ZeroSlot1b520` at `0x0001b520` (37 bytes) — zero-fills the 48-byte table slot selected by the byte index (movsx — the parameter is a signed `char`; the unsigned form emits `xor+mov al` instead), calls a helper, and stores its result at `0x969dc2`. The `rep stosd` again falls out of the counted for-loop.

Reconstruction notes: ordinary C++ in [`vector_operations.cpp`](../src/reconstructed/vector_operations.cpp); no assembly. See [the range manifest](vector-operations-ranges.json) and [the strict report](vector-operations-byteexact-report.json). Historical naming and ownership remain unverified.
