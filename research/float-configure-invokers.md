# Float configure invokers (5 entries)

Status: **raw byte-exact**, 140/140 bytes across 5 aligned 28-byte invokers. Every entry is 16-aligned, `int3`-delimited, and referenced from `.data` handler tables; the four `0x109bxx` entries sit at stride 32 in a contiguous series cross-validating one another.

| function | range | object | call |
|---|---|---|---|
| InvokeConfigure895A0 | `[0x000895a0,0x000895bc)` | `0x0098cea8` | `Configure(13, 1.0f, 5.0f, 2.0f)` |
| InvokeConfigure109B90 | `[0x00109b90,0x00109bac)` | `0x00a69148` | `Configure(15, 1.0f, 3.0f, 0.5f)` |
| InvokeConfigure109BB0 | `[0x00109bb0,0x00109bcc)` | `0x00a69138` | `Configure(17, 1.0f, 5.0f, 1.0f)` |
| InvokeConfigure109BD0 | `[0x00109bd0,0x00109bec)` | `0x00a69120` | `Configure(22, 1.0f, 3.0f, 1.0f)` |
| InvokeConfigure109BF0 | `[0x00109bf0,0x00109c0c)` | `0x00a69110` | `Configure(11, 1.0f, 4.0f, 0.5f)` |

Recovered behavior: each wrapper invokes a four-argument configuration method (integer selector plus three floats) on a static object, using the `thiscall` convention with the object in `ecx`. All five share the downstream target `0x0016ccd0`. The float immediates are round values (0.5/1.0/2.0/3.0/4.0/5.0), consistent with hand-authored parameterization.

Reconstruction notes: ordinary C++ in [`float_configure_invokers.cpp`](../src/reconstructed/float_configure_invokers.cpp); no assembly. Objects are `image_data` addresses so the immediates match the original `.data` VAs; per-pair harness fillers reproduced the five call displacements in two iteration rounds. See [the range manifest](float-configure-invokers-ranges.json) and [the strict report](float-configure-invokers-byteexact-report.json). Historical naming and ownership remain unverified.
