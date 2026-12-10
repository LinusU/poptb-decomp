# List scan and chain operations batch (3 functions, 110 bytes)

Status: **raw byte-exact** for all three ranges, direct caller evidence each, aligned and `int3`-delimited.

- `FillAndStore2b9` at `0x0002b910` (27 bytes) — counted zero-fill of 0x5e2 dwords at `0x8979d3` (the ordinary for-loop again reproduces `rep stosd`), zero-store at `0x89d184`, forward call.
- `Chain126d` at `0x00126db0` (25 bytes) — argument-free call, then two `thiscall` member invocations on the global objects at `0xd0595c`/`0xd05940` — ecx-preloaded, the second a tail-jump. Geometric finding: the tail target precedes the middle target in the reference (`+0x57c0` vs `+0x6860`); the iteration only converged after mirroring that order in the stub layout. This is now the fourth independent confirmation that relative target order must be extracted from the displacement geometry before iterating.
- `CountMatches18da` at `0x00018da0` (58 bytes) — relocation-free leaf: walks the linked list headed at object+0x881, counting nodes whose byte +0x2b equals the word-masked key *and* whose byte +0x7a has bit 0x80 set; links at +8. `#pragma pack(1)` required — default alignment moves the head to +0x884. Notable detail: the flag test is byte-wide (`test byte [ecx+0x7a],dl` with edx preloaded to 0x80), reproduced exactly by declaring the field `unsigned char`.

Reconstruction notes: ordinary C++ in [`list_scan_operations.cpp`](../src/reconstructed/list_scan_operations.cpp); no assembly. See [the range manifest](list-scan-operations-ranges.json) and [the strict report](list-scan-operations-byteexact-report.json). Historical naming and ownership remain unverified.
