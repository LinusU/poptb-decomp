# Flagged object field setters

Status: **raw byte-exact**, 81/81 bytes across five methods. Names are descriptive; no historical symbol is claimed.

Each thiscall-shaped method sets a flag bit in object field `+0x14` and stores its dword argument into another object field. The flag/destination pairs are `0x2000/+0x20`, `0x8000/+0x24`, `0x800/+0x88`, `0x10000/+0x8c`, and `0x40/+0x80`. `src/reconstructed/flagged_field_setters.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](flagged-field-setters-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.
