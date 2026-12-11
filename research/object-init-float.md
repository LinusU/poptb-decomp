# Object init float (1 function, 95 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op16CCF0` (`Obj16c::M`) at `0x0016ccf0` (95 bytes, 19 refs) — object initializer returning `this`: three embedded-subobject operations at +0x38/+0x50/+0x70 through the solved `0x16e6xx`/`0x16e7xx` members, then a dozen field stores in the reference's non-monotonic order — the struct-member packed-declaration technique from [`object-init-chain.md`](object-init-chain.md) reproduces the full interleave byte-perfectly on the first compile, including the `1.0f` immediate (`0x3f800000`) and the mixed constant/zero/constant ordering. Harness note: each embedded call needs a distinct stub type so the linker keeps independent displacements — the three-type form is byte-identical to a single-type form. Three forward axes converged in two iterations.

Reconstruction notes: ordinary C++ in [`object_init_float.cpp`](../src/reconstructed/object_init_float.cpp); no assembly. See [the range manifest](object-init-float-ranges.json) and [the strict report](object-init-float-byteexact-report.json). Historical naming and ownership remain unverified.
