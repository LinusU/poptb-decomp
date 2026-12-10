# Deleting destructors (4 entries)

Status: **raw byte-exact**, 124/124 bytes across 4 aligned 31-byte deleting-destructor operations. Every entry is 16-aligned, `int3`-delimited, and byte-identical in shape modulo the vtable immediate and the release-target displacement.

| function | range | vtable |
|---|---|---|
| DeletableObjectA::DeleteSelf | `[0x0001fbc0,0x0001fbdf)` | `0x0058f0f8` |
| DeletableObjectB::DeleteSelf | `[0x001484d0,0x001484ef)` | `0x00591cd8` |
| DeletableObjectC::DeleteSelf | `[0x00159510,0x0015952f)` | `0x00593070` |
| DeletableObjectD::DeleteSelf | `[0x0016d460,0x0016d47f)` | `0x00593e60` |

Recovered behavior: scalar deleting destructors. The vtable pointer is first reset to the base table (the unconditional store through `ecx`), then bit 0 of the stack flags argument decides whether the object memory is passed to a downstream release operation, and the object pointer is returned in `eax`. All four release targets differ; one (`0x0016d460`) releases backward, the rest forward.

Reconstruction notes: ordinary C++ in [`deleting_destructors.cpp`](../src/reconstructed/deleting_destructors.cpp); no assembly. The vtable stores use `image_data` arithmetic so the immediates land on the original `.rdata` addresses, and harness filler arrays reproduced the four independent release displacements (two iteration rounds). See [the range manifest](deleting-destructors-ranges.json) and [the strict report](deleting-destructors-byteexact-report.json). Historical naming and ownership remain unverified.
