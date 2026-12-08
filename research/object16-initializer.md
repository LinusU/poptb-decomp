# Sixteen-byte object initializer (`0x0007c6d0`)

Status: **raw byte-exact**, 16/16 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0007c6d0,0x0007c6e0)`. It receives an object pointer in `ecx`, zeroes dwords at `+0x0c`, `+0x08`, `+0x04`, and `+0x00` in that order, returns the object pointer in `eax`, and uses a plain `ret`. This is the expected shape of a no-argument MSVC C++ constructor or constructor-like initializer.

`src/reconstructed/object16_initializer.c` models the object as a small C++ class compiled with `/TP`. The constructor performs the four zero stores in the observed descending-offset order. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the constructor at RVA `0x00001000`. The strict raw comparison in [the report](object16-initializer-byteexact-report.json) is exact. Source SHA-256 `8d61880c146c9b92377ff07fd37f9293d486a6e94139921352af8a21c95f9919`; candidate SHA-256 `bea2cddda765e9771b85df1eb839160ced81124c211bb8ce0c0ba2a12894fdc1`. Exact type identity, complete semantics, names, source spelling, translation unit, and final link order remain unverified.
