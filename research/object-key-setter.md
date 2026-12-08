# Object key setter (`0x00176960`)

Status: **raw byte-exact**, 10/10 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00176960,0x0017696a)`. It is a thiscall virtual method with one stack argument. It stores that argument in the object's key dword at `+0x04` and returns with `ret 4`. It is vtable entry 11 in the table at RVA `0x00194c68`; no direct callers were found. The slot-6 key search compares the same field.

`src/reconstructed/object_key_setter.c` models the object as a C++ class compiled with `/TP`; eleven earlier virtual declarations establish the slot index. The body is `key_04 = key;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-key-setter-byteexact-report.json) is exact. Source SHA-256 `7282b666e179cb1aa683eef69049aa63368ac8a192d8d9336babb1fe58e576b7`; candidate SHA-256 `db3ed1eab253befbacbf8f30513ac7fd8f3247b77afd3aa66c152df8782dc03b`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.
