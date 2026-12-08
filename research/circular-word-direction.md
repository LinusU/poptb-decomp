# Circular word direction (`0x000e9ba0`)

Status: **raw byte-exact**, 63/63 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x000e9ba0,0x000e9bdf)`. Under the observed cdecl ABI it accepts two word-sized arguments, sign-extends both, subtracts the second from the first, wraps differences whose magnitude exceeds half the `0x800`-unit domain, and returns a word result of `-1`, zero, or one according to the wrapped sign. This is consistent with a circular direction or turn-side calculation; exact input units remain unverified.

`src/reconstructed/circular_word_direction.c` expresses the calculation in ordinary C. The positive and negative magnitude assignments are written as separate branches, matching the reference compiler shape without assembly or machine-code stubs.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](circular-word-direction-byteexact-report.json) is exact. Source SHA-256 `06aa07ce58a4ac5eabeae855068e07c220108fbb9675d4ad1518c14ecade3628`; candidate SHA-256 `de9d7260065269d2cd282d040bbfde2f3c6323eb439741776d696be996ec9eed`. Exact names, source spelling, translation unit, and final link order remain unverified.
