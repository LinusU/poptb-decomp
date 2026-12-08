# Conditional object flag clear (`0x0000cbf0`)

Status: **raw byte-exact**, 23/23 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0000cbf0,0x0000cc07)`. Under the observed cdecl ABI it accepts one object pointer and loads the word at object offset `+0x35`. If bit `0x1000` is clear, it clears bit `0x400` in the same word and stores the result. If bit `0x1000` is set, the word is unchanged.

`src/reconstructed/object_conditional_flag_clear.c` uses a packed structure modeling only the observed word. It keeps the loaded value in a local before conditionally clearing and storing it, matching the reference register reuse. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-conditional-flag-clear-byteexact-report.json) is exact. Source SHA-256 `08c30c2b377f143b29b1f7d7ed5dea9e2a2470e1750ec0a21090cc24c2ec192b`; candidate SHA-256 `7a38bcbd217470be6010a66ad4b33cef6b002b86b4fd62ba19b791507737d017`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.
