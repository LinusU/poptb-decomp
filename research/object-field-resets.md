# Object field resets

Status: **raw byte-exact**, 24/24 bytes across three methods. Names are descriptive; no historical symbol is claimed.

- : 8 bytes at 
- : 8 bytes at 
- : 8 bytes at 

Under the observed thiscall ABI each method zeroes one object dword and returns. Exact field semantics remain unverified.  uses real C++ member functions and no assembly. The pinned MSVC 4.2  candidate is exact in [the report](object-field-resets-byteexact-report.json). Source SHA-256 ; candidate SHA-256 . Exact names, translation unit, and final link order remain unverified.
