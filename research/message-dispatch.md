# Message dispatch (1 function, 77 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op151BE0` at `0x00151be0` (77 bytes, 3 refs) — flag-gated message dispatch: the double bit-test `!(f&1) || !(f&4)` reproduces MSVC's `test al,1 / jz` / `test al,4 / jnz` diamond exactly, with the both-bits-set path jumping directly into the shared continuation. First backward operation receives the global at `0x5e1940` through the image_data immediate idiom; early return inside the guard when the second parameter is zero; unconditional `|= 0x18` memory-op on the flag field; second gated backward operation with the `0x5e1924` global; unconditional final backward call. Three backward axes into the solved `0x1512xx` family — converged in two iterations with chained sign-inverted residuals.

Reconstruction notes: ordinary C++ in [`message_dispatch.cpp`](../src/reconstructed/message_dispatch.cpp); no assembly. See [the range manifest](message-dispatch-ranges.json) and [the strict report](message-dispatch-byteexact-report.json). Historical naming and ownership remain unverified.
