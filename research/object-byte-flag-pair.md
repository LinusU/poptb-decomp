# Object byte and paired flag update (`0x0000cb90`)

Status: **raw byte-exact**, 32/32 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0000cb90,0x0000cbb0)`. Under the observed cdecl ABI it accepts an object pointer and byte value. It stores the byte at object offset `+0x70`, sets bit `0x400` in the word at `+0x35`, then clears bit `0x800` in that word. The reference loads the word once into a register and stores it after each update.

`src/reconstructed/object_byte_flag_pair.c` uses a packed structure modeling only the observed fields. The local flag value is ORed before the byte store in source but stored afterward; MSVC 4.2 reproduces the reference ordering from that form. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-byte-flag-pair-byteexact-report.json) is exact. Source SHA-256 `a04fdf6f5726af63601e53a1d203e8bc438522802e685b3d42b3f5900db423f7`; candidate SHA-256 `8e62a20732d55df959c8f147c0726f0c62d9805a924dc42f648530c437199b75`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.
