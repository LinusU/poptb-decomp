# Mode flag translation

Status: **raw byte-exact**, 50/50 bytes. The function name is descriptive; no historical ownership is claimed.

`TranslateModeFlags` at `0x0001645f0` has one direct caller at `0x00163e41`. It converts a small set of mode bits to integer modes: bit `0x20` returns 5, bit `0x08` returns 1, bit `0x04` returns 2, bit `0x01` returns 3, and otherwise the isolated `0x02` bit is doubled.

The reconstruction is [`mode_flag_translation.c`](../src/reconstructed/mode_flag_translation.c), ordinary C with no assembly. The natural priority-ordered `if` chain reproduces MSVC 4.2's byte tests and terminal `and`/`add` sequence exactly.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](mode-flag-translation-byteexact-report.json) has zero unmatched bytes.
