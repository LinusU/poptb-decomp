# Guarded dispatch operations (3 entries)

Status: **raw byte-exact**, 92/92 bytes across three entries with direct caller evidence.

| function | range | bytes |
|---|---|---:|
| Obj28a::Obj28a | `[0x00028aa0,0x00028abf)` | 31 |
| GuardedForwardF18 | `[0x000f1800,0x000f181d)` | 29 |
| DispatchByQuery6c3 | `[0x0006c310,0x0006c330)` | 32 |

Recovered behavior:

- `Obj28a::Obj28a` is a sibling of `Obj283::Obj283` — same two-stage construction sequence (base vtable `0x58f190`, base constructor, derived vtable `0x58f188`, member initializer).
- `GuardedForwardF18` — the global at `0x005f0550` is a **pointer to an object whose member is invoked** (`this` in ecx), not a flag; the null guard skips with return 0 (byte-wide `xor al,al` — a `char`/`bool` return type).
- `DispatchByQuery6c3` queries once and dispatches the object to one of two targets by the result — note the argument reload happens before the branch in the reference, which falls out naturally.

Negative/partial results in this batch: `LockedOperation167` (lock/unlock wrapper with two backward calls to nearby targets and a tiny forward call) — displacement geometry oscillates in the harness because both backward targets lie at nearly the same distance; needs independent per-stub positioning. `ForwardScaled170` — MSVC 4.2 normalizes the ×180 index scaling into a shl-first decomposition regardless of source factor grouping or struct-array form (4 variants); the reference uses the lea-first order — same noise class as other arithmetic-decomposition mismatches.

Reconstruction notes: ordinary C++ in [`guarded_dispatch_operations.cpp`](../src/reconstructed/guarded_dispatch_operations.cpp); no assembly. See [the range manifest](guarded-dispatch-operations-ranges.json) and [the strict report](guarded-dispatch-operations-byteexact-report.json). Historical naming and ownership remain unverified.
