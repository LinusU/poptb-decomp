# Tiny object getters

Status: **raw byte-exact**, 54/54 bytes across twelve functions. Names are descriptive; no historical symbols or shared object type ownership are claimed.

Each function uses the observed fastcall-style single-argument ABI: the object pointer arrives in `ecx`, the dword result returns in `eax`, and the function uses plain `ret` with no stack cleanup. The bodies are direct dword field reads:

- `0x000f9df0` — field `+0x24`, 4 bytes
- `0x00122400` — field `+0x62c`, 7 bytes
- `0x00122410` — field `+0x1214`, 7 bytes
- `0x00156120` — field `+0x18`, 4 bytes
- `0x00159ea0` — field `+0x10`, 4 bytes
- `0x0015a0d0` — field `+0x10`, 4 bytes
- `0x0015a360` — field `+0x14`, 4 bytes
- `0x0015a370` — field `+0x10`, 4 bytes
- `0x0016f3f0` — field `+0x0c`, 4 bytes
- `0x0016fa60` — field `+0x08`, 4 bytes
- `0x00173c70` — field `+0x14`, 4 bytes
- `0x00175620` — field `+0x0c`, 4 bytes

The reconstruction is [`tiny_object_getters.c`](../src/reconstructed/tiny_object_getters.c). Duplicate bodies receive duplicate-suffixed descriptive names because the references occur at distinct addresses and their object type ownership remains unverified. The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](tiny-object-getters-byteexact-report.json) matched all 54 reference bytes with zero unmatched candidate bytes. Historical naming, object identity, translation-unit boundaries, and final link order remain unverified.
