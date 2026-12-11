# Masked chain operation (1 function, 46 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `ObjB06::M` at `0x000b06e0` (46 bytes) — thiscall three-stage chain: a two-argument operation on the string-table constant at `0x590248` with argument 1, a one-argument intermediate (the same target `0x12a6e0` used by `OpB2540` — both callees stdcall, confirmed by absent caller cleanup), then member `M2` (at `0xb0290`, shared with `OpB2540`) on the result. The return is the unsigned clamp `(unsigned)r >= 1 ? r : 0`, which reproduces the `mov ecx,0 / cmp eax,1 / adc ecx,-1 / and ecx,eax` mask tail exactly — the adc-carry booleanize generalizes the pattern cracked in `OpB2540`.

Reconstruction notes: ordinary C++ in [`masked_chain_operation.cpp`](../src/reconstructed/masked_chain_operation.cpp); no assembly. See [the range manifest](masked-chain-operation-ranges.json) and [the strict report](masked-chain-operation-byteexact-report.json). Historical naming and ownership remain unverified.
