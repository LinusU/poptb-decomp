# Inverted range index (`0x00059e60`)

Status: **raw byte-exact**, 10/10 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00059e60,0x00059e6a)`. Under the observed cdecl ABI it accepts one dword integer and returns `0x3f` minus that value. The exact input domain is not established by the leaf itself; the descriptive index interpretation is provisional.

`src/reconstructed/inverted_range_index.c` contains the direct subtraction. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](inverted-range-index-byteexact-report.json) is exact. Source SHA-256 `97d76a17041de49a24473d0bbbf1b816e47e227953a588e9da0606a45aaf1624`; candidate SHA-256 `8f256d85103e5fe06bd2f66f377d51ea28edd1e0434c2e9d02ac26d11628f184`. Exact semantics, names, source spelling, translation unit, and final link order remain unverified.
