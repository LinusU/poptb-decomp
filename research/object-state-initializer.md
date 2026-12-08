# Object state initializer (`0x00060890`)

Status: **raw byte-exact**, 15/15 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00060890,0x0006089f)`. It receives an object pointer in `ecx`, stores zero at `+0x10`, stores one at `+0x04`, and returns with a plain `ret`. This is a no-argument MSVC thiscall member-function shape.

`src/reconstructed/object_state_initializer.c` models the object as a packed C++ class compiled with `/TP`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-state-initializer-byteexact-report.json) is exact. Source SHA-256 `3fbf492764187285ffcc09b30871c61ab5be39baf74682a987bbb1b65218752d`; candidate SHA-256 `07150fa4bccd18ff0275baf14a3c0b3ea0acca198cf4a1d80f7804d1675ee25e`. Exact type identity, field semantics, complete layout, names, source spelling, translation unit, and final link order remain unverified.
