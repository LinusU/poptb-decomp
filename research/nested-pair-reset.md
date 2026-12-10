# ResetNestedPair at 0x00063190

Status: **raw byte-exact**, 32/32 bytes. The entry is 16-aligned and `int3`-delimited. No direct callers found; indirect or table use remains plausible (embedded-pointer scan: ['0x18ddc8']).

Recovered behavior: `__fastcall` operation on an object with a pointer-to-pointer member at offset `0x58`. When both the outer link and the inner node are present it clears the node's dword at offset 4, then clears the node pointer itself. Always returns zero.

Key codegen fact: the member at `0x58` is reloaded after the store through the node pointer, because the store may alias the member. The nested-if form reproduces the reference's shared `xor eax,eax; ret` exit, while the early-return form does not (verified negative result in the probe artifacts).

Reconstruction notes: ordinary C++ in [`nested_pair_reset.cpp`](../src/reconstructed/nested_pair_reset.cpp); no assembly and no harness filler. See [the range manifest](nested-pair-reset-ranges.json) and [the strict report](nested-pair-reset-byteexact-report.json). Historical naming and ownership remain unverified.
