# Next-link setter (`0x00178540`)

Status: **raw byte-exact**, 10/10 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00178540,0x0017854a)`. It is a thiscall virtual method with one stack argument. It stores that argument in the object's next-link dword at `+0x14` and returns with `ret 4`. It is vtable entry 2 in the table at RVA `0x00194c68`; no direct callers were found.

`src/reconstructed/list_next_setter.c` models the object as a C++ class compiled with `/TP`; two earlier virtual declarations establish slot 2. The body is `next_14 = node;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](list-next-setter-byteexact-report.json) is exact. Source SHA-256 `ce8ad5f15a7b3b5738f074f9ffdeafba7ab090f8e59e390af9ed459f67994544`; candidate SHA-256 `234f8e4a2a615c298b22d56e7d10c59b338782ffb090ad7aea76306c1bd27ede`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.
