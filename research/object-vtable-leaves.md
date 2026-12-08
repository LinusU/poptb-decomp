# Remaining object vtable leaves

Status: **raw byte-exact**, 45/45 bytes across seven methods. Names are descriptive; no historical symbol is claimed.

The family comprises a pointer-target zero store, three no-argument `-1` methods, two empty void methods, and an object field `+0x30` getter. Observed arities are inferred from callee stack cleanup. `src/reconstructed/object_vtable_leaves.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](object-vtable-leaves-byteexact-report.json). Exact interface semantics, names, translation unit, and final link order remain unverified.
