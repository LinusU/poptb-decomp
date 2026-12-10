# Scaled index operations (3 entries)

Status: **raw byte-exact**, 81/81 bytes across three thiscall members sharing the stride-148 scaled-index shape, all with direct caller evidence.

| function | rva | bytes |
|---|---|---:|
| ObjB10::ForwardScaled | `0x00170b10` | 25 |
| ObjB30::ForwardScaled | `0x00170b30` | 25 |
| ObjCF0::TestScaled | `0x00170cf0` | 31 |

Recovered behavior: all three compute `items + index*148` through the identical strength-reduced chain — `lea edx,[eax+eax*8]` (×9), `lea edx,[eax+edx*4]` (×37), `shl edx,2` (×148) — add the object head pointer, move the resulting item pointer into ecx as a thiscall object, and invoke a member operation. `TestScaled` additionally normalizes the integer result to 0/1 through the `cmp eax,1; sbb eax,eax; inc eax` idiom (`return result != 0`).

**Key codegen fact, solving a previously timeboxed negative result:** MSVC 4.2's choice between the `lea`-first decomposition (reference) and the `shl`-first decomposition (all earlier probe forms) is driven by whether the item pointer is **extracted into a named local** before the member call. With `Item *it = base + scaled; it->Operation()` the intermediate computation is register-allocated into edx exactly as the reference; direct-call forms (`((Item *)expr)->Operation()`) instead produce `lea eax` with the shl-first ordering. The factored form `(index + (index + index*8)*4) * 4` matches the reference lea-pair structure — `index*9` then `index + that*4` — suggesting the original source spelled the stride decomposition in roughly this shape.

`0x00170b30` was previously documented as timeboxed in the batch12 negative results; it is now byte-exact, along with its two siblings.

Reconstruction notes: ordinary C++ in [`scaled_index_operations.cpp`](../src/reconstructed/scaled_index_operations.cpp); no assembly. See [the range manifest](scaled-index-operations-ranges.json) and [the strict report](scaled-index-operations-byteexact-report.json). Historical naming and ownership remain unverified.
