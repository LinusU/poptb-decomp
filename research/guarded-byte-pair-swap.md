# Guarded byte-pair swap (`0x0014bf10`)

Status: **raw byte-exact**, 59/59 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0014bf10,0x0014bf4b)`. Under the observed cdecl ABI it accepts an object pointer and byte-buffer pointer. If the byte at object `+0x09` is `0x10`, it computes a count by multiplying the unsigned byte at `+0x0a` by the dword at `+0x00`, then swaps that many adjacent byte pairs in place. The count expression is re-evaluated for each loop test, matching the reference. Exact object type and guard semantics remain unverified.

`src/reconstructed/guarded_byte_pair_swap.c` uses a local current pointer, index, and byte temporary. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](guarded-byte-pair-swap-byteexact-report.json) is exact. Source SHA-256 `ef41341e98111c7a8ba5728a34731aaaba775dcd51b94af951f471387bd9a773`; candidate SHA-256 `c95e5f6369e28acb8612d5d1a38ba5b8d06e2ffcef8e124ff9b2cc5f120beb60`. Exact names, source spelling, translation unit, and final link order remain unverified.
