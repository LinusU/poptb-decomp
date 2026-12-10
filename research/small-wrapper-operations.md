# Small wrapper operations (11 entries)

Status: **raw byte-exact**, 164/164 bytes across eleven aligned, `int3`-delimited small wrappers, all with direct caller evidence.

| function | rva | bytes |
|---|---|---:|
| Fwd2Args146 | `0x00146f10` | 19 |
| Fwd2Args14e | `0x0014e6a0` | 19 |
| Cfg1617 | `0x001617b0` | 19 |
| FwdArg14d | `0x0014df80` | 16 |
| FwdArg102 | `0x00102080` | 14 |
| CfgC910 | `0x0000c910` | 14 |
| Cfg7e4f0 | `0x0007e4f0` | 14 |
| Cfg126980 | `0x00126980` | 14 |
| Cfg12be70 | `0x0012be70` | 14 |
| InvokeIndirect167 | `0x00167570` | 13 |
| CallAndClearB26 | `0x000b26b0` | 13 |

Recovered behavior:

- `Fwd2Args146`/`Fwd2Args14e` — cdecl two-argument forwarders; the `14e6a0` copy additionally ignores a leading first argument (loads `[esp+8]`/`[esp+0xc]`).
- `Cfg1617` — invokes its target with the fixed mode pair `(0x10000, 0x30000)`.
- `FwdArg14d` — `__stdcall` one-argument forwarder (`ret 4`) around a cdecl callee.
- `FwdArg102` — cdecl one-argument backward forwarder.
- `CfgC910`/`Cfg7e4f0`/`Cfg126980`/`Cfg12be70` — four copies of the push-configuration family: each pushes a distinct embedded table address (`0x5a65f0`, `0x985a80`, `0x526990`, `0x52be80`) and tail-invokes a distinct configuration target.
- `InvokeIndirect167` — loads the object pointer at `0x00d0797c` and calls through the **stdcall** function pointer at `0x00d0c608` — the absence of caller-side `add esp,4` after the indirect call identifies the pointed-to convention as stdcall/stdcall-like rather than cdecl (verified negative result for the cdecl-pointer form, which emits the extra cleanup).
- `CallAndClearB26` — invokes its backward target, then clears bit `0x10` of the flag dword at `0x00895da8`.

Important process correction in this batch: `build/queue.tsv` proposed sizes include trailing `int3` padding and occasionally the first bytes of the next function — comparisons must use the true body length measured at the terminal `ret`, not the queue window.

Reconstruction notes: ordinary C++ in [`small_wrapper_operations.cpp`](../src/reconstructed/small_wrapper_operations.cpp); no assembly. See [the range manifest](small-wrapper-operations-ranges.json) and [the strict report](small-wrapper-operations-byteexact-report.json). Historical naming and ownership remain unverified.
