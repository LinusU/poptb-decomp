# Member init operations (2 functions, 136 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Obj176::M` at `0x00176460` (66 bytes) — object initialization member: invokes an operation on `this`, runs an embedded-member operation at `+0x28`, stores the constant `0x594388` (an address in the original image, reproduced through the image_data absolute-address store idiom), zeroes six dword fields plus one byte field, writes `0x64` at `+0x70`, and passes `this+0x78` to a stdcall import through `0xd0c6f4`, returning `this`. Written as a member function rather than a constructor — byte identity does not distinguish them.
- `Obj16e::M` at `0x0016e5e0` (70 bytes) — guarded device-style operation: returns `0x190` when the word at field `+0` is zero, otherwise runs member `N`, invokes a four-argument stdcall import through `0xd0c8f0` with the zero-extended word, `0x808` and two zeroes, returns `0x193` on failure, and on success clears field `+0xc` and masks `+0x10` with `-3` before returning 0. The zero-extension `xor eax,eax / mov ax,[esi]` is reproduced by casting through `unsigned short` to `int` — the sign-extend and unsigned-short-parameter forms are verified negatives.

Reconstruction notes: ordinary C++ in [`member_init_operations.cpp`](../src/reconstructed/member_init_operations.cpp); no assembly. See [the range manifest](member-init-operations-ranges.json) and [the strict report](member-init-operations-byteexact-report.json). Historical naming and ownership remain unverified.
