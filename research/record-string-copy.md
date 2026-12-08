# Record string copy

Status: **raw byte-exact**, 108/108 bytes. The name is descriptive; no historical symbol is claimed.

`CopyRecordWithString` uses the observed two-argument `stdcall` ABI and removes eight bytes on return. It copies a record in a fixed order: source dword `+0x20` to destination `+0x00`, source `+0x00` to destination `+0x04`, then eight-byte fields from source offsets `+0x14`, `+0x0c`, and `+0x04` to destination offsets `+0x08`, `+0x10`, and `+0x18`. Finally it copies the NUL-terminated string at source `+0x2c` through the destination pointer stored at destination `+0x20`.

The eight-byte field copies use the MSVC `memcpy` intrinsic, while the string copy uses the `strcpy` intrinsic. These are compiler intrinsic expansions, not linked CRT implementations or assembly blocks. The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](record-string-copy-byteexact-report.json) matched all 108 reference bytes. Complete object identity, historical naming, translation-unit boundaries, and final link order remain unverified.
