# Object field resets

Status: **raw byte-exact**, 24/24 bytes across three methods. Names are descriptive; no historical symbol is claimed.

- `ResetField10`: 8 bytes at `[0x00159e20,0x00159e28)`
- `ResetField30`: 8 bytes at `[0x00176f60,0x00176f68)`
- `ResetField38`: 8 bytes at `[0x00177720,0x00177728)`

Under the observed thiscall ABI each method zeroes one object dword and returns. Exact field semantics remain unverified. `src/reconstructed/object_field_resets.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](object-field-resets-byteexact-report.json). Source SHA-256 `c1d0ef929e9320d6052273d7b0f3fc36c56c3a23ff12be632d1c354f3687a160`; candidate SHA-256 `79823b566b81d15aa389deefe4eb20c5890fd271533497d18df6641488ceda49`. Exact names, translation unit, and final link order remain unverified.
