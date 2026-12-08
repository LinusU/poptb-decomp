# Empty virtual method (`0x00176950`)

Status: **raw byte-exact**, 1/1 byte. Names are descriptive; no historical symbol is claimed.

The pinned function is the single `ret` byte at RVA `0x00176950`. It is a no-argument thiscall virtual method with an empty body. It is vtable entry 9 in the table at RVA `0x00194c68`; no direct callers were found.

`src/reconstructed/list_virtual_empty9.c` models the object as a C++ class compiled with `/TP`; nine earlier virtual declarations establish the slot index. The body is empty. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](list-virtual-empty9-byteexact-report.json) is exact. Source SHA-256 `d48a9db034a7d4c91eab56be86d05597e88621b34fc90a8afb47de2f9535b580`; candidate SHA-256 `876f59db55b790092150aeedb9c640df39aea18e3083d171a2f1b9ce02633e5d`. Exact semantics, names, source spelling, translation unit, and final link order remain unverified.
