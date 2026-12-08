# Range remainder record initializer

Status: **raw byte-exact**, 43/43 bytes. `RangeRecordObject::InitializeRemainderRecord` is a descriptive name; no historical symbol is claimed.

The thiscall method fills the same three-field record shape as the adjacent bounded initializer. Unlike that method, it consumes only the smaller of the object count and supplied limit: output field one receives the unconsumed remainder, and output field two receives the object base advanced by the consumed amount. The exact MSVC 4.2 instruction schedule is reproduced by the ordinary conditional-expression form `used=remaining<limit?remaining:limit`; writing the same minimum through structured branches changes the comparison/copy ordering.

The reconstruction in `src/reconstructed/range_remainder_record.c` is ordinary C++ compiled with MSVC `/TP` and no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](range-remainder-record-byteexact-report.json). Exact object ownership, the meaning of constant `0x591b38`, historical naming, translation-unit boundaries, and final link order remain unverified.
