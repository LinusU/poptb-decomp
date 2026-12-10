# Static initialization thunks (2 entries)

Status: **raw byte-exact**, 48/48 bytes across 2 aligned 24-byte static initialization thunks. Both entries are 16-aligned and `int3`-delimited; they sit 48 bytes apart in a contiguous init region.

| function | range | object | registered pointer |
|---|---|---|---|
| StaticInitializeA | `[0x0005d810,0x0005d828)` | `0x00749e50` | `0x0045d830` |
| StaticInitializeB | `[0x0005d840,0x0005d858)` | `0x00749e88` | `0x0045d860` |

Recovered behavior: construct a static object (`thiscall`/`fastcall` shape, object in `ecx`, shared constructor at `0x00025200`) and then pass a pointer into the `.rdata` region to a shared registration operation at `0x0015bbc0` — the classic constructor-plus-cleanup-registration pair emitted for static objects with non-trivial destruction. The registered pointers are 0x30 apart, consistent with adjacent function or object records.

Key toolchain fact: the registration callee is `cdecl` — when the probe stub was incorrectly declared `__stdcall` the `add esp,4` cleanup vanished from the emitted bytes. Calling-convention mismatch is a reliable early signal in harness comparisons.

Reconstruction notes: ordinary C++ in [`static_init_thunks.cpp`](../src/reconstructed/static_init_thunks.cpp); no assembly. Objects use `image_data` arithmetic; two independent filler pairs reproduced both displacements per entry in two iteration rounds. See [the range manifest](static-init-thunks-ranges.json) and [the strict report](static-init-thunks-byteexact-report.json). Historical naming and ownership remain unverified.
