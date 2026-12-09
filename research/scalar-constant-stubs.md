# Scalar constant-result stubs

Status: **raw byte-exact**, 86/86 bytes across sixteen functions. Names are descriptive; no historical symbols, object ownership, or vtable-slot identities are claimed.

The family contains six positive constant results with plain `ret` and ten zero results whose returns pop 4, 8, or 16 bytes of stack arguments. None has a direct `call` reference in the executable code scan, so the exact source-level calling convention and possible unused register arguments are not established. The reconstruction uses the smallest byte-producing ABI model: cdecl zero-argument functions for the positive constants and stdcall functions with the observed stack cleanup for the zero stubs.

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
- `0x0006c330` — return `0x18`, 6 bytes
- `0x00159fc0` — return zero, `ret 8`, 5 bytes
- `0x00054ac2` — return zero, `ret 16`, 5 bytes
- `0x00174f40` — return `1`, 6 bytes

The reconstruction is [`scalar_constant_stubs.c`](../src/reconstructed/scalar_constant_stubs.c). Duplicate bodies receive duplicate-suffixed descriptive names because the references occur at distinct addresses. The four added copies reuse the identical independently compiled bodies in the candidate mapping. Embedded data pointers reference the added entries at `0x0006c330` (from RVA `0x0018f4ac`), `0x00159fc0` (from RVA `0x00193130`), and `0x00174f40` (from RVA `0x0019430c`); `0x00054ac2` begins immediately after the terminal `ret 16` of the preceding padding-delimited leaf and is itself followed by padding. The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](scalar-constant-stubs-byteexact-report.json) matched all 86 reference bytes with zero unmatched candidate bytes. Historical naming, exact ABI ownership, translation-unit boundaries, and final link order remain unverified.
