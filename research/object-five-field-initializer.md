# Five-field object initializer (`0x00087360`)

Status: **raw byte-exact**, 20/20 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00087360,0x00087374)`. It receives an object pointer in `ecx`, zeroes dwords at `+0x20`, `+0x2c`, `+0x30`, `+0x34`, and `+0x50` in that order, returns the object pointer in `eax`, and uses a plain `ret`. This is the expected shape of a no-argument MSVC C++ constructor or constructor-like initializer.

`src/reconstructed/object_five_field_initializer.c` models the object as a packed C++ class compiled with `/TP`. The constructor performs the five zero stores in the observed order. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the constructor at RVA `0x00001000`. The strict raw comparison in [the report](object-five-field-initializer-byteexact-report.json) is exact. Source SHA-256 `50fd3cb3aa2a7ea09fe173ad33e81688c3d8ce2e5bceecb0fce628da700f1c87`; candidate SHA-256 `8eec4b6e8f80c00a75b231254d89e1c0050ba104f54742fe4f5daba9cdbac82d`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.
