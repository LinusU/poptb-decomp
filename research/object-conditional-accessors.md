# Object conditional accessors

Status: **raw byte-exact**, 38/38 bytes across three methods. Names are descriptive; no historical symbol is claimed.

- `Method12d450`: 8 bytes, an unsigned nonzero predicate over object field `+0x1c`.
- `Method174dc0`: 14 bytes, a guarded dword load through object field `+0x0c`.
- `Method175420`: 16 bytes, a guarded first-dword load through object field `+0x08`, returning `-1` when absent.

`src/reconstructed/object_conditional_accessors.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](object-conditional-accessors-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.
