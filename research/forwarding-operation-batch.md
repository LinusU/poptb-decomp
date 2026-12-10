# Forwarding operation batch (6 entries)

Status: **raw byte-exact**, 156/156 bytes across six aligned, `int3`-delimited functions, all with direct caller evidence.

| function | rva | bytes |
|---|---|---:|
| Fwd3Args60 | `0x0014df60` | 23 |
| Fwd3ArgsB0 | `0x0014dfb0` | 23 |
| Obj178::Obj178 | `0x00178260` | 27 |
| UseObject16e3 | `0x0016e300` | 27 |
| TestAndOr14b | `0x0014bec0` | 29 |
| ConfigurePair59c | `0x00059ce0` | 27 |

Recovered behavior:

- `Fwd3Args60`/`Fwd3ArgsB0` — `__stdcall` three-argument forwarders (`ret 0xc`) around cdecl callees, byte-identical in shape with distinct targets.
- `ConfigurePair59c` — invokes **one shared configuration target twice** with adjacent embedded table pointers `0x749d30`/`0x749d50`. Key geometric evidence: the two reference displacements differ by exactly the inter-call-site distance (13 bytes), proving both calls resolve to the same function — the earlier two-stub layout could not converge because no such pair of distinct adjacent stubs exists.
- `UseObject16e3` — a five-argument `__stdcall` operation that queries the object passed as the *third* argument and conditionally invokes a second member — the `[esp+0x10]` load offset identifies the argument position.
- `Obj178::Obj178` — constructor: `__fastcall` base initialization backward call, vtable store `0x594b90`, the constructor argument into field `+0x34`, return `this`.
- `TestAndOr14b` — pure leaf: if the byte at object `+0x11b` is nonzero, ORs bit 2 into the flags dword at `+0x68` and returns 7, else returns 1.

Negative results this batch: `0x00108fe0` (word flag set + call) — MSVC collapses `flags |= 0x40` into a byte-wide memory-or regardless of volatile/width variations, while the reference round-trips through `ax` with interleaved argument pushes; `0x00117760` (clamped query) — the reference uses the branchless `adc`-and idiom, but MSVC 4.2 in the harness insists on a compare/branch hybrid across three source variants.

Reconstruction notes: ordinary C++ in [`forwarding_operation_batch.cpp`](../src/reconstructed/forwarding_operation_batch.cpp); no assembly. See [the range manifest](forwarding-operation-batch-ranges.json) and [the strict report](forwarding-operation-batch-byteexact-report.json). Historical naming and ownership remain unverified.
