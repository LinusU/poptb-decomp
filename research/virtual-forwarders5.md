# Virtual dispatch forwarders, 5-argument family (4 copies)

Status: **raw byte-exact**, 192/192 bytes across 4 byte-identical copies of the 5-argument sibling of [the 3-argument virtual forwarders](virtual-forwarders.md). Each entry is 16-aligned, `int3`-delimited, and referenced from a distinct vtable in `.data` (`0x001919c0`, `0x00191a00`, `0x00191a40`, `0x00191a80`).

| function | range | bytes |
|---|---|---:|
| copy 0 | `[0x00131660,0x00131690)` | 48 |
| copy 1 | `[0x00134e90,0x00134ec0)` | 48 |
| copy 2 | `[0x0013a5b0,0x0013a5e0)` | 48 |
| copy 3 | `[0x0013fd00,0x0013fd30)` | 48 |

Recovered behavior: member function taking five stack arguments. When bit `0x4` of the byte at `0x00d05b14` is set it forwards to vtable slot 5 (`call [eax+0x14]`); otherwise to slot 6 (`call [eax+0x18]`). Unmerged `ret 0x14` epilogues in both branches, same as the 3-argument family. The staggered argument reload sequence (each reload accounting for the pushes already performed) is reproduced naturally once the calling convention and slot indices are correct.

Reconstruction notes: ordinary C++ in [`virtual_forwarders5.cpp`](../src/reconstructed/virtual_forwarders5.cpp); no assembly and no harness filler. See [the range manifest](virtual-forwarders5-ranges.json) and [the strict report](virtual-forwarders5-byteexact-report.json). Historical naming and ownership remain unverified.
