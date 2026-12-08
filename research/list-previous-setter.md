# Previous-link setter (`0x00178530`)

Status: **raw byte-exact**, 10/10 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00178530,0x0017853a)`. It is a thiscall virtual method with one stack argument. It stores that argument in the object's previous-link dword at `+0x18` and returns with `ret 4`. It is vtable entry 1 in the table at RVA `0x00194c68`; no direct callers were found. The adjacent slot-0 replacement method invokes this slot after installing a next link.

`src/reconstructed/list_previous_setter.c` models the object as a C++ class compiled with `/TP`; one earlier virtual declaration establishes slot 1. The body is `previous_18 = node;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](list-previous-setter-byteexact-report.json) is exact. Source SHA-256 `d4a567730780e93e220c5490d97aa288f3727bd4dec1781916fd49645a439e12`; candidate SHA-256 `47ca261e3eb000394681e5a33f64cef080ba36d6954630f6d01e077dcd6d1cc0`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.
