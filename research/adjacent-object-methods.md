# Adjacent object methods

Status: **raw byte-exact**, 89/89 bytes across six methods. Names are descriptive; no historical symbol is claimed.

The cluster comprises a `this` return, a four-field initializer, and four flagged field setters. The setters update flag bits `0x1000`, `0x2`, `0x80`, and `0x8` in object field `+0x14`, then store their argument at `+0x84`, `+0x30`, `+0x00`, and `+0x04` respectively. `src/reconstructed/adjacent_object_methods.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](adjacent-object-methods-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.
