# Circular word distance (`0x000e9b70`)

Status: **raw byte-exact**, 33/33 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x000e9b70,0x000e9b91)`. Under the observed cdecl ABI it accepts two word-sized arguments, sign-extends both, subtracts the second from the first, takes the absolute difference, and if that value exceeds `0x400` replaces it with `0x800` minus the value. The result is returned in `eax`. This is consistent with an unsigned circular distance over a `0x800`-unit domain, though the exact input units remain unverified.

`src/reconstructed/circular_word_distance.c` expresses those operations in ordinary C without assembly or machine-code stubs.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](circular-word-distance-byteexact-report.json) is exact. Source SHA-256 `27b3ed57fe5b6eb62d261f48709d8e14094f9a106fc29210cb449f80ea380b60`; candidate SHA-256 `4a6dba5721ca5e597cd6e5f36765706f2f2684278f5ff7d8b017772c42428864`. Exact names, source spelling, translation unit, and final link order remain unverified.
