# State accessors

Status: **raw byte-exact**, 116/116 bytes across seven functions. Names are descriptive; no historical symbol is claimed.

The family contains two flag masks over object field `+0x596`, a word setter that ignores its first argument and writes the low word of its third argument at `+0x42`, a thiscall field setter at `+0x60`, two word-reset routines around `+0x89` and `+0x9d` (one also setting flag `0x10` at `+0x0c`), and a byte-bit extraction from `+0x7f`. `src/reconstructed/state_accessors.c` uses ordinary C++ field access, with no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](state-accessors-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.
