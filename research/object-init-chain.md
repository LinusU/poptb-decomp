# Object init chain (1 function, 79 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpB0230` at `0x000b0230` (79 bytes, 4 refs) — object init chain returning `this` in eax: five byte-zero stores, embedded-subobject operation at +0x24 through the solved `0x129400` target, dword and five-byte zeroing, second embedded operation at +0x74, vtable-pointer store from image_data immediate `0x58f690`, backward tail thiscall. **Key decode: declaring the fields as packed struct members rather than char*-arithmetic reproduces MSVC's lea/store interleaving exactly** — the scheduler places each embedded-subobject lea after exactly two byte stores when the accesses carry struct-member dependency structure; the same statements written as pointer arithmetic hoist both leas to the top (verified negative). Mixed forward/backward triangular iteration converged in two iterations.

Reconstruction notes: ordinary C++ in [`object_init_chain.cpp`](../src/reconstructed/object_init_chain.cpp); no assembly. See [the range manifest](object-init-chain-ranges.json) and [the strict report](object-init-chain-byteexact-report.json). Historical naming and ownership remain unverified.
