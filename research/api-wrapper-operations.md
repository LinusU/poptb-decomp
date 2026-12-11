# API wrapper operations (2 functions, 115 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Op12a000` at `0x0012a000` (46 bytes) — stdcall import-indirect invocation through the pointer at `0xd0c584` with `(b, a, 0, 0, &local)`; returns the output local when the call reports failure (zero) and zero otherwise — the inverted success test is reproduced by writing `if (r==0) return local; return 0` (the `(…)!=0 / return 0 / return local` form compiles to the mirror-image block order — verified negative).
- `Op12a030` at `0x0012a030` (69 bytes) — nine-argument stdcall import invocation through `0xd0c594` — a booleanize-by-restore of the third parameter (`int f=0; if (c!=0) f=1` reproducing the `cmp mem,0/je/mov ecx,1` sequence) and the constant `0xf003f` as an access mask, strongly suggesting a synchronization-object creation wrapper.

Both use the volatile-indirect idiom and needed no displacement iteration — pure leaves.

Reconstruction notes: ordinary C++ in [`api_wrapper_operations.cpp`](../src/reconstructed/api_wrapper_operations.cpp); no assembly. See [the range manifest](api-wrapper-operations-ranges.json) and [the strict report](api-wrapper-operations-byteexact-report.json). Historical naming and ownership remain unverified.
