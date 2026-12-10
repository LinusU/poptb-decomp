# List scan operation (1 function, 58 bytes)

Status: **raw byte-exact**, direct caller evidence, aligned and `int3`-delimited.

- `CountMatches18da` at `0x00018da0` (58 bytes) — relocation-free leaf: walks the linked list headed at object+0x881, counting nodes whose byte +0x2b equals the word-masked key *and* whose byte +0x7a has bit 0x80 set; links at +8. `#pragma pack(1)` required — default alignment moves the head to +0x884. Notable detail: the flag test is byte-wide (`test byte [ecx+0x7a],dl` with edx preloaded to 0x80), reproduced exactly by declaring the field `unsigned char`.

Process note: this batch initially also probed `0x0002b910` and `0x00126db0`, both of which matched — but they were already reconstructed in `member_forward_operations.cpp` (`InitPair126` and the fill operation). The duplicated ranges were trimmed from this manifest; always run the manifest-overlap check for every candidate before probing, including manually selected ones. The probe bytes confirmed the existing reconstructions are consistent.

Reconstruction notes: ordinary C++ in [`list_scan_operations.cpp`](../src/reconstructed/list_scan_operations.cpp); no assembly. See [the range manifest](list-scan-operations-ranges.json) and [the strict report](list-scan-operations-byteexact-report.json). Historical naming and ownership remain unverified.
