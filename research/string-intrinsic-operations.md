# String intrinsic operations

Status: **raw byte-exact**, 108/108 bytes across two functions. Names are descriptive; no historical symbols are claimed.

The batch reconstructs two `stdcall` string operations:

- `CopyStringStdcall` copies a NUL-terminated string with the MSVC `strcpy` intrinsic and returns the destination pointer.
- `ConcatenateStringStdcall` appends a NUL-terminated string with the MSVC `strcat` intrinsic and returns the original destination pointer.

Both use the observed two-argument `stdcall` ABI and remove eight bytes on return. The pinned MSVC 4.2 `/O2 /MT /TP` probe was linked without CRT; these are compiler intrinsic expansions rather than linked CRT implementations or assembly blocks. The strict unmasked comparison in [the report](string-intrinsic-operations-byteexact-report.json) matched all 108 reference bytes. Historical naming, translation-unit boundaries, and final link order remain unverified.
