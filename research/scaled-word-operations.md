# Scaled word operations (4 entries)

Status: **raw byte-exact**, 145/145 bytes across four entries with direct caller evidence.

| function | range | bytes |
|---|---|---:|
| ZeroSixFlags999 | `[0x00099930,0x00099955)` | 37 |
| RefcountOp161 | `[0x001616d0,0x001616f6)` | 38 |
| ForwardScaledWords | `[0x0001ef80,0x0001efa1)` | 33 |
| InitOnceFc9 | `[0x000fc9d0,0x000fc9f5)` | 37 |

Recovered behavior:

- `ZeroSixFlags999` zeroes the strided byte pairs at `0x0098468x`/`0x0098478x` (offsets +1/+3/+2 in that order) through the shared zero register, then tail-jumps backward — likely into a shared initialization tail.
- `RefcountOp161` performs the pair call, then compares the **low word** of the result against -1 (`cmp ax,0xffff`): equality stores -1 into the count object, otherwise increments it — refcount-release semantics.
- `ForwardScaledWords` and `InitOnceFc9` — significant convention finding: both callees are **thiscall member functions of global objects** (`ecx` = object at `0x005fe2f0`/`0x00d05e58` respectively, remaining arguments on the stack, callee-cleaned). Neither `cdecl` nor `__fastcall` declarations reproduce the byte shape — `__fastcall` puts the second argument in edx where the reference pushes it. The member-function call form matches exactly, including the no-cleanup tail.

Reconstruction notes: ordinary C++ in [`scaled_word_operations.cpp`](../src/reconstructed/scaled_word_operations.cpp); no assembly. One coupled filler iteration for four displacements. See [the range manifest](scaled-word-operations-ranges.json) and [the strict report](scaled-word-operations-byteexact-report.json). Historical naming and ownership remain unverified.
