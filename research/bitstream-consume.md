# Bitstream consume operation

Status: **raw byte-exact**, 60/60 bytes. The structure and function names are descriptive; no historical symbol is claimed.

`ConsumeBits` at RVA `0x00178860` is a two-argument `stdcall` operation returning with `ret 8`. Its object layout has a byte cursor at `+0`, a bit accumulator at `+4`, and a signed available-bit count at `+8`. The operation shifts the accumulator right by the requested count, subtracts that count from the available-bit count, and stores both results. If fewer than eight bits remain, it reads one byte through the cursor, advances the cursor, shifts the byte left by the remaining count, ORs it into the accumulator, and adds eight to the available-bit count.

The source is [`bitstream_consume.c`](../src/reconstructed/bitstream_consume.c). Written as the natural compound operations shown there, pinned MSVC 4.2 `/O2 /MT` reproduces the reference instruction order and register allocation exactly, including the compiler's use of `ebx` for the zero-extended byte and `esi` for the shifted accumulator. The probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code.

The strict unmasked comparison in [the report](bitstream-consume-byteexact-report.json) matched all 60 reference bytes with zero unmatched candidate bytes. Historical naming, exact bitstream semantics, original translation-unit membership, and final link order remain unverified.
