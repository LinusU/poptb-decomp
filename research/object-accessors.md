# Object accessors

Status: **raw byte-exact**, 180/180 bytes across thirteen functions. Names are descriptive; no historical symbol is claimed.

The family contains byte, dword, and flag-bit accessors plus matching setters around object fields `+0x14`, `+0x27`, `+0x7f`, `+0xa2`, `+0xaf`, `+0x596`, `+0x5b2`, `+0x5b7`, `+0x5b8`, and `+0x89d`. Several byte getters return `int` in the reconstruction because that source type reproduces the reference's explicit zeroing of `eax` before loading `al`. `GetSecondObjectByte27` has an unused leading argument and reads the object from its second argument. `src/reconstructed/object_accessors.c` uses ordinary C++ field access, with no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](object-accessors-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.
