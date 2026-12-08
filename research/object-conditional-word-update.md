# Conditional object word update (`0x00001ae0`)

Status: **raw byte-exact**, 48/48 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00001ae0,0x00001b10)`. Under the observed cdecl ABI it accepts an object pointer and a 16-bit value. If bit `0x80` is set in the dword at `+0x0c`, it writes the value at `+0x57`. It always writes the value at `+0x5d`. If bit `0x8000` is set in the same flags dword, it adds `0x400` and masks the value to 11 bits before writing it at `+0x26`; otherwise it writes the original value there. The resulting 16-bit value is returned in `ax`. The accumulator-shaped arithmetic and absent final reload are important evidence that the original function had a word result rather than a void result.

`src/reconstructed/object_conditional_word_update.c` uses a packed structure modeling only observed fields and returns the adjusted value. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-conditional-word-update-byteexact-report.json) is exact. Source SHA-256 `e20c65d4c4b4b9ddb55c6f154467c6eb17f7432c1dc21c2c23561982d2e58e86`; candidate SHA-256 `e3dcd2bfbad56a2ca6f31963dc9a77e19b61527192c4acfc4f2bff570cfe4afa`. Exact field semantics, complete layout, names, source spelling, translation unit, and final link order remain unverified.
