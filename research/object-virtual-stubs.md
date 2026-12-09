# Object virtual stub family (`0x00171240`–`0x00171347`)

Status: **raw byte-exact**, 124/124 bytes across 18 methods. Names are descriptive; no historical symbol is claimed.

The aligned family occupies consecutive 16-byte slots beginning at `0x00171230`; the first entry is a zero-return method outside the original aligned 16-byte family. Most methods return `-1`; two are empty void methods and one returns zero. Their observed thiscall-shaped arities are inferred from the callee stack cleanup immediates. Exact interface semantics remain unverified.

`src/reconstructed/object_virtual_stubs.c` implements the methods as real C++ member functions, with no assembly or machine-code stubs. The pinned MSVC 4.2 `/TP /O2 /MT` candidate places them at RVAs `0x00001000` through `0x00001100`, preserving the original 16-byte spacing and `int3` padding. The strict raw comparison in [the report](object-virtual-stubs-byteexact-report.json) is exact. Source SHA-256 `dc30fe5a7eac244e25dbf842bbcb6a8980b1ae8b12bbb5564678aeab63800edf`; candidate SHA-256 `710357dc4454aa23524bf2197373126b0e341ae8eedef839bb0167433fd5a702`. Exact names, source spelling, translation unit, and final link order remain unverified.
