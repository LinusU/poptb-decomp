# Virtual slot ten predicate forwarder (`0x001785b0`)

Status: **raw byte-exact**, 32/32 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x001785b0,0x001785d2)`. It is a thiscall virtual method. If the next-link field at `+0x14` is nonzero it forwards one stack argument through virtual slot 10 (`+0x28`). A nonzero forwarded result produces `-1`; otherwise, including an absent next link, it produces zero. It is vtable entry 10 in the table at RVA `0x00194c68`; no direct callers were found.

`src/reconstructed/list_virtual_forward10.c` models the object as a C++ class compiled with `/TP`; ten earlier virtual declarations establish the slot index. The body is `if (next_14 && next_14->ForwardVirtualSlot10(value)) return -1; return 0;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](list-virtual-forward10-byteexact-report.json) is exact. Source SHA-256 `faf9420b90a9fc653605b39c810984d52a3f958f1284ad470e7cdd35ae45d076`; candidate SHA-256 `629ce0321f9c5c4e7ef9a2098a0bbef9e01c6b77b82c952036d86b4ebdca4f6a`. Complete semantics, layout, names, source spelling, translation unit, and final link order remain unverified.
