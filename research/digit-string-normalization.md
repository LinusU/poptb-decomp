# Digit string normalization

Status: **raw byte-exact**, 134/134 bytes across two identical 67-byte function bodies at `0x00168ab0` and `0x00168d40`. The name is descriptive; no historical symbol is claimed.

`NormalizeDigitString` uses the observed one-argument cdecl ABI. It scans a mutable NUL-terminated string, converts ASCII decimal digits in place to their numeric values, deletes each semicolon by shifting the remainder of the string one byte left, and leaves other bytes unchanged. The deletion loop is written explicitly in source.

The pinned MSVC 4.2 `/O2 /MT` probe must be compiled as C++ (`/TP`) to reproduce the reference register allocation. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](digit-string-normalization-byteexact-report.json) matched all 134 reference bytes. Historical naming, translation-unit boundaries, duplication context, and final link order remain unverified.
