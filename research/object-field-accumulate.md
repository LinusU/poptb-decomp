# Object field accumulation (`0x0001a4f0`)

Status: **raw byte-exact**, 15/15 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0001a4f0,0x0001a4ff)`. Under the observed cdecl ABI it accepts an object pointer and a dword value, adds that value into the dword at object offset `+0x955`, and returns. The exact semantic meaning of the accumulated field remains unverified.

`src/reconstructed/object_field_accumulate.c` uses a packed structure modeling only the observed dword. The body is `object->accumulator_955 += value;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-field-accumulate-byteexact-report.json) is exact. Source SHA-256 `c1bf17026db776c6f97708979822ce0c78a0f19a795154ce8457521dbbfb8d7a`; candidate SHA-256 `935b45743c7dadb0e7b18176d8396fa43473b25704fd07dabb458887aa6bc0aa`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.
