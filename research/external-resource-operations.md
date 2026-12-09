# External resource operations

Status: **raw byte-exact**, 185/185 bytes across four entries. Names are descriptive; no historical ownership is claimed.

| RVA | descriptive name | bytes | evidence |
|---|---|---:|---|
| `0x00177d80` | `SeekForward` | 20 | embedded VA at `.rdata` RVA `0x00194a14` plus many direct callers |
| `0x001781c0` | `SeekRelative` | 29 | embedded VA at `.rdata` RVA `0x00194b04` |
| `0x001565b0` | `ReleaseHandle` | 27 | embedded VA at `.rdata` RVA `0x00192db0` |
| `0x001752d0` | `InitializeResources` | 109 | embedded VA at `.rdata` RVA `0x0019426c` |

`SeekForward` and `SeekRelative` forward seek requests through external slot `0xd0c92c`; the relative form biases by object field `+0x08` before and after the call. `ReleaseHandle` closes a nonnegative-or-non-`-1` handle at object field `+0x24` through external slot `0xd0c7b4` and resets the field. `InitializeResources` performs a three-stage external resource creation through slots `0xd0c760`, `0xd0c738`, and `0xd0c730`, stores the results at fields `+0x0c`, `+0x10`, and `+0x08`, and invokes virtual slot `+0x10` on failure.

The reconstruction is [`external_resource_operations.c`](../src/reconstructed/external_resource_operations.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](external-resource-operations-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.
