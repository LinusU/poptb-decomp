# Direct global leaf operations

Status: **raw byte-exact**, 88/88 bytes across five operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

These functions use absolute data addresses directly rather than cursor-register forms. The reconstruction therefore uses the same spanning byte-array layout model as the earlier global-memory diagnostic: `dta_58f150` is an implementation-layout model, not a claim that the original source had one array. The local link harness positions that model so relocated symbolic operands equal the original absolute data addresses.

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x000513d0` | sign-extend the word at `0x89ce7a` into `eax` | 8 | six sites including `0x0005dba7` and `0x00086b71` |
| `0x000c24e0` | store `0xff` to byte `0x89ce81` | 8 | `0x000a51a1` |
| `0x000a5eb0` | clear bit 0 in dword `0x96a860` | 8 | `0x0002c9f0`, `0x0008e343` |
| `0x001231e0` | clear byte `0x895fb0`, decrement byte `0x895fb1` when nonzero, then clear word `0x98db2c` | 32 | `0x0001ebf7` |
| `0x0002bea0` | scan stride-`0x12` records from `0x5a8868` for bit 0 and store the count at `0x895de1` | 32 | `0x000a5179` |

The reconstruction is [`direct_global_leaf_operations.c`](../src/reconstructed/direct_global_leaf_operations.c), ordinary C with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate maps the functions to candidate RVAs `0x00001000` through `0x00001050`. The strict unmasked comparison in [the report](direct-global-leaf-operations-byteexact-report.json) matches all 88 reference bytes with zero unmatched candidate bytes. Buffer meanings, historical names, translation-unit membership, and final link order remain unverified.
