# Guarded object word result (`0x000043f0`)

Status: **raw byte-exact**, 39/39 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x000043f0,0x00004417)`. Under the observed cdecl ABI it accepts two object pointers. The normal result is the sign-extended word at first-object offset `+0x41`. If the zero-extended byte at `+0x9e` is in the inclusive signed range 13 through 14 and the second object's byte at `+0x06` has bit `0x80` set, the result is replaced by zero.

`src/reconstructed/object_guarded_word_result.c` uses packed structures modeling only observed fields. The range variable is signed while the byte field is unsigned, reproducing MSVC's zero extension followed by signed comparisons. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-guarded-word-result-byteexact-report.json) is exact. Source SHA-256 `1e9aa6d1f355a6a8f08fc042da4e7a2e4bab9744fdfe1c87011e3c37cda6c368`; candidate SHA-256 `b4105122f5e8495a49ee0b3e61591b3200a1680f1c17497ebe090b8790cdd65f`. Exact semantics, complete layouts, names, source spelling, translation unit, and final link order remain unverified.
