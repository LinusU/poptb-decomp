# Five embedded constructor (1 function, 93 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op16E070` (`Obj16e0::Obj16e0`) at `0x0016e070` (93 bytes, 6 refs) — the richest non-EH constructor yet: five embedded subobject operations — one at +0x10 through the solved `0x16ccc0`, an array-like triple at +0x34/+0x4c/+0x64 through the solved `0x16e630` (spacing 0x18, reproduced by three adjacent same-type members), one at +0x7c through the solved `0x16e780` — then a dozen field stores in non-monotonic order including a 10-initial field, a 100-initial field, and a `1.0f` field. Struct-member layout with the embedded sizes chosen so fields land on exact offsets; byte-perfect on first compile. Mixed iteration: one backward axis plus shared-target degenerate forward triple plus one far forward axis.

Reconstruction notes: ordinary C++ in [`five_embedded_constructor.cpp`](../src/reconstructed/five_embedded_constructor.cpp); no assembly. See [the range manifest](five-embedded-constructor-ranges.json) and [the strict report](five-embedded-constructor-byteexact-report.json). Historical naming and ownership remain unverified.
