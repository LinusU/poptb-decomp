# Init sequence (1 function, 58 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op7FE90` at `0x0007fe90` (58 bytes, 1 ref) — straight-line six-operation init sequence: gate operation with 0x7d, two no-arg operations, word/dword global stores at `0x89c6bf`/`0x89c699`, three more operations, zero return. **Store-form decode: writing the dword store before the word store in source reproduces the reference exactly** — MSVC evaluates the dword param first (eax before ecx) then reorders the independent memory writes back into address order, choosing the long form for the word store (`mov [imm],cx`) and the moffs form for the dword (`mov [imm],eax`); writing them in memory order instead produces the opposite forms (verified negative). First use of the six-axis mixed triangular runner — converged in two iterations.

Reconstruction notes: ordinary C++ in [`init_sequence.cpp`](../src/reconstructed/init_sequence.cpp); no assembly. See [the range manifest](init-sequence-ranges.json) and [the strict report](init-sequence-byteexact-report.json). Historical naming and ownership remain unverified.
