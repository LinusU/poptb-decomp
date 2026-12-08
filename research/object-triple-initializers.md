# Object triple initializers

Status: **raw byte-exact**, 63/63 bytes across three methods. Names are descriptive; no historical symbol is claimed.

- `InitializeTriple`: 25 bytes at `[0x0016e710,0x0016e729)`
- `ZeroTriple`: 13 bytes at `[0x0016e780,0x0016e78d)`
- `InitializeTripleAgain`: 25 bytes at `[0x0016e790,0x0016e7a9)`

Under the observed thiscall ABI each method initializes three adjacent object dwords and returns the object pointer. The first and third methods accept the three values as arguments; the middle method zeroes them. `src/reconstructed/object_triple_initializers.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](object-triple-initializers-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.
