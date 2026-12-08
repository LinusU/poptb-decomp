# Object limit setter (`0x00177600`)

Status: **raw byte-exact**, 10/10 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00177600,0x0017760a)`. It receives an object pointer in `ecx`, stores the single dword stack argument at object offset `+0x3c`, and returns with `ret 4`. This is the expected shape of an MSVC thiscall member function. Adjacent small accessors read fields `+0x34` through `+0x43`, but the exact field semantics remain unverified.

`src/reconstructed/object_limit_setter.c` models the object as a packed C++ class compiled with `/TP`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-limit-setter-byteexact-report.json) is exact. Source SHA-256 `80f1d548eaeb1ee970c5311554e883da82d007d92e03f2f1abcdafcac82bc0c1`; candidate SHA-256 `bd3fcb9a795e2dbdc1c50fbf1708d99addac49ff0d98cdf3c05dfb686f698cb2`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.
