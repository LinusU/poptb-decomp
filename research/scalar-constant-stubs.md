# Scalar constant-result stubs

Status: **raw byte-exact**, 64/64 bytes across twelve functions. Names are descriptive; no historical symbols, object ownership, or vtable-slot identities are claimed.

The family contains four positive constant results with plain `ret` and eight zero results whose returns pop 4, 8, or 16 bytes of stack arguments. None has a direct `call` reference in the executable code scan, so the exact source-level calling convention and possible unused register arguments are not established. The reconstruction uses the smallest byte-producing ABI model: cdecl zero-argument functions for the positive constants and stdcall functions with the observed stack cleanup for the zero stubs.

The reconstructed entries are:

- `0x00029150` — return `0x24`, 6 bytes
- `0x000527c0` — return `0x18`, 6 bytes
- `0x0008b000` — return zero, `ret 8`, 5 bytes
- `0x000a9c30` — return `1`, 6 bytes
- `0x000f9460` — return `0xa0`, 6 bytes
- `0x00156b60` — return zero, `ret 4`, 5 bytes
- `0x0015a280` — return zero, `ret 8`, 5 bytes
- `0x0016f660` — return zero, `ret 4`, 5 bytes
- `0x00174320` — return zero, `ret 16`, 5 bytes
- `0x00174520` — return zero, `ret 4`, 5 bytes
- `0x00177dd0` — return zero, `ret 8`, 5 bytes
- `0x00177de0` — return zero, `ret 4`, 5 bytes

The reconstruction is [`scalar_constant_stubs.c`](../src/reconstructed/scalar_constant_stubs.c). Duplicate bodies receive duplicate-suffixed descriptive names because the references occur at distinct addresses. The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](scalar-constant-stubs-byteexact-report.json) matched all 64 reference bytes with zero unmatched candidate bytes. Historical naming, exact ABI ownership, translation-unit boundaries, and final link order remain unverified.
