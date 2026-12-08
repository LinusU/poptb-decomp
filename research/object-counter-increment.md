# Object counter increment (`0x00060880`)

Status: **raw byte-exact**, 8/8 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00060880,0x00060888)`. It receives an object pointer in `ecx`, increments the dword at `+0x08`, leaves the incremented value in `eax`, and returns with a plain `ret`. This is a no-argument MSVC thiscall member-function shape with a dword result. Exact counter semantics remain unverified.

`src/reconstructed/object_counter_increment.c` models the observed field in a packed C++ class compiled with `/TP`. The result-bearing signature is significant: a `void` formulation lets MSVC use the shorter memory-`inc` form, while returning the incremented value reproduces the reference load/increment/store sequence. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-counter-increment-byteexact-report.json) is exact. Source SHA-256 `249efd5dcf52691feae406327ebc11cb1c31cafc407537083015d88342325aea`; candidate SHA-256 `c19ca7e7cdb6ff7532dd2611c1bbf92edd8734d943efd4af280b542b5274a712`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.
