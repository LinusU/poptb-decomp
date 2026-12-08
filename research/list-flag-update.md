# List flag update

Status: **raw byte-exact**, 41/41 bytes. The name is descriptive; no historical symbol is claimed.

`UpdateListFlagBits` uses the observed one-argument cdecl ABI. The owner has a node pointer at `+0x881`; each node has a next pointer at `+0x08` and a flag byte at `+0x7a`. For every node, the function sets flag bit `0x01` when bit `0x80` is present and clears bit `0x01` otherwise, then advances through the next pointer.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](list-flag-update-byteexact-report.json) matched all 41 reference bytes. Complete object identity, historical naming, translation-unit boundaries, and final link order remain unverified.
