# Guarded byte inverter (`0x0014bee0`)

Status: **raw byte-exact**, 43/43 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0014bee0,0x0014bf0b)`. Under the observed cdecl ABI it accepts an object pointer and byte-buffer pointer. If the byte at object `+0x09` is one, the byte at `+0x08` is zero, and the count at `+0x04` is nonzero, it bitwise-inverts that many bytes in place. Exact object type and guard semantics remain unverified.

`src/reconstructed/guarded_byte_invert.c` uses a local current pointer and index. Their declaration order is significant to MSVC 4.2 register allocation: declaring the pointer before the index reproduces the reference's `ecx` pointer, `edx` index, and pre-loop pointer load. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](guarded-byte-invert-byteexact-report.json) is exact. Source SHA-256 `a26a774278e2338491c95543af4a9d61d001b757c93623bb6f956e4ee017c5a8`; candidate SHA-256 `0e3ab73252d78f5b210e4c25a55c1268d32b0df137a7a4fc97d31fc7f6e3ed62`. Exact names, source spelling, translation unit, and final link order remain unverified.
