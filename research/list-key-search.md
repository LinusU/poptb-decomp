# Linked-list key search (`0x00178600`)

Status: **raw byte-exact**, 35/35 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00178600,0x00178623)`. It is a thiscall virtual method with one stack argument. If the dword key field at object offset `+0x04` equals the argument it returns the current object. Otherwise, when the next-link field at `+0x14` is nonzero, it returns the result of forwarding the key to virtual slot 6 (`+0x18`). If there is no next node it returns zero. It is vtable entry 6 in the table at RVA `0x00194c68`; no direct callers were found.

`src/reconstructed/list_key_search.c` models the object as a C++ class compiled with `/TP`; six earlier virtual declarations establish the slot index. The method body is the direct key equality test, recursive virtual forward, and null fallback. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](list-key-search-byteexact-report.json) is exact. Source SHA-256 `531fa53dad9d337e3aede5e55aab00c8cd7a05a72f92df7e49e8a4ee063a1233`; candidate SHA-256 `58cee75b0eb02ef3ecab2dbd9ec3efd3d20192739a84cf15ac5874024f28c18c`. Complete semantics, layout, names, source spelling, translation unit, and final link order remain unverified.
