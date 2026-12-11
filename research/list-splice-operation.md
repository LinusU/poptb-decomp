# List splice operation (1 function, 39 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `Op158b80` at `0x00158b80` (39 bytes, 8 caller references) — guarded record splice: when both the first and second arguments are nonzero, copies a packed five-byte record (dword plus byte) from the third argument to offset `+0x44` of the second, then sets flag bit 2 in the dword at `+8` — the `or dword` bit-set was distinguished from an add by the modrm reg field. The five-byte copy with its `lea` destination materialization and `esi`/`cl` scratch registers is reproduced exactly by assigning through a `#pragma pack(1)` five-byte struct rather than writing the dword and byte copies manually (verified negative).

Reconstruction notes: ordinary C++ in [`list_splice_operation.cpp`](../src/reconstructed/list_splice_operation.cpp); no assembly. See [the range manifest](list-splice-operation-ranges.json) and [the strict report](list-splice-operation-byteexact-report.json). Historical naming and ownership remain unverified.
