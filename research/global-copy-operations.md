# Global copy operations (4 entries)

Status: **raw byte-exact**, 113/113 bytes across four functions, all with direct caller evidence.

| function | rva | bytes |
|---|---|---:|
| ForwardGlobal5d | `0x0005d8b0` | 15 |
| Fwd4ArgsD0 | `0x0014dfd0` | 31 |
| CopyPairGlobals | `0x0002cea0` | 33 |
| TestClearForward | `0x00039550` | 34 |

Recovered behavior:

- `ForwardGlobal5d` — forwards the object pointer at `0x00749ec0` to its target.
- `Fwd4ArgsD0` — `__stdcall` four-argument forwarder (`ret 0x10`) around a cdecl callee. MSVC reloads `[esp+8]` after the first push as a scheduling artifact of the forwarding chain; the plain in-order source reproduces it exactly.
- `CopyPairGlobals` — two initialization calls, then copies the pointer pair at `0x00749df4`/`0x00749df8` into the pair at `0x005fc9e0`/`0x005fc9e4` (through eax/ecx respectively).
- `TestClearForward` — tests bit `0x10` of the **word** at object `+0x76`; when set, clears it and forwards the object; always returns 0 as a byte-wide result (`xor al,al`). The `66`-prefixed 16-bit load/and/store confirm the field width.

Negative results this batch: `0x00170b50` (scaled-index + argument sibling of the ×148 family) — the reference interleaves the argument push ahead of the final item lea with the items pointer held in ecx from entry, but MSVC 4.2 consistently emits its own scheduling (eax-based base, late arg load) across three source variants; `0x0012bed0` (indirect+direct invoke pair) — the second field reload lands in eax/eax or esi/esi in the harness but eax-then-ecx in the reference — same register-coloring noise class as other near-misses. Both documented in build artifacts for future revisits.

Reconstruction notes: ordinary C++ in [`global_copy_operations.cpp`](../src/reconstructed/global_copy_operations.cpp); no assembly. See [the range manifest](global-copy-operations-ranges.json) and [the strict report](global-copy-operations-byteexact-report.json). Historical naming and ownership remain unverified.
