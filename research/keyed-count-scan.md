# Keyed count scan (1 function, 58 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `Op18DA0` at `0x00018da0` (58 bytes) — counted list scan: walks the chain whose head sits at the unaligned object field `+0x881`, counting nodes whose packed byte key at `+0x2b` matches the argument's low word **and** whose flag byte at `+0x7a` has bit `0x80` set. The conjunction order in source (key equality first, flag test second) reproduces the reference's nested forward-skip layout; the `(unsigned short)` cast reproduces the word mask on the parameter exactly. Pure leaf — no rel32 iteration needed.

Reconstruction notes: ordinary C++ in [`keyed_count_scan.cpp`](../src/reconstructed/keyed_count_scan.cpp); no assembly. See [the range manifest](keyed-count-scan-ranges.json) and [the strict report](keyed-count-scan-byteexact-report.json). Historical naming and ownership remain unverified.
