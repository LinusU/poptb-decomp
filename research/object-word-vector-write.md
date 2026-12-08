# Object word-vector writer (`0x00025290`)

Status: **raw byte-exact**, 38/38 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00025290,0x000252b6)`. It receives an object pointer in `ecx` and four word-sized arguments on the stack. It stores them in order at object offsets `+0x00`, `+0x02`, `+0x04`, and `+0x06`, then returns with `ret 0x10`. This is the expected shape of an MSVC thiscall member function.

`src/reconstructed/object_word_vector_write.c` models the object as a packed C++ class compiled with `/TP`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-word-vector-write-byteexact-report.json) is exact. Source SHA-256 `9a6f2fdc99befc0594f6de4057a833ea9a6ec87ac0a73e92982bf582f5057add`; candidate SHA-256 `24e2e4723cd71858b694342ef67dfc7b933e8e59fecec15efe7c2f7455c83f04`. Exact type identity, field semantics, complete layout, names, source spelling, translation unit, and final link order remain unverified.
