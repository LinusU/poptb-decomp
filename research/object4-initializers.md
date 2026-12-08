# Four-byte object initializers

Status: **raw byte-exact**, 18/18 bytes across two functions. Names are descriptive; no historical symbol is claimed.

The functions at PC RVAs `0x0007e2c0` and `0x001762a0` have identical nine-byte bodies. Each receives an object pointer in `ecx`, returns that pointer in `eax`, zeroes the dword at object offset `+0x00`, and uses a plain `ret`. This is the expected shape of small MSVC C++ constructors or constructor-like initializers.

`src/reconstructed/object4_initializers.c` models the two operations as independent four-byte C++ structs compiled with `/TP`; no assembly is used. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](object4-initializers-byteexact-report.json). Exact type identity, ownership, source spelling, translation-unit boundaries, and final link order remain unverified.
