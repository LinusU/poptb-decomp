# Scaled mode byte calculation

Status: **raw byte-exact**, 90/90 bytes. The name is descriptive; no historical ownership is claimed.

`CalculateScaledModeByte` at `0x000174b0` has one direct caller at `0x0007a454`. It multiplies the signed dword at `0x005ca850` by 3, divides by 4 with signed truncation, clears bit 0, stores the byte at `0x0089d172`, clamps it to the signed range 8 through `0x20`, optionally scales it by 256 and divides it by the dword at `0x0089c6a9` when bit `0x10` of `0x0089c66b` is set, and returns the final sign-extended byte.

The reconstruction is [`scaled_mode_byte.c`](../src/reconstructed/scaled_mode_byte.c), ordinary C with no assembly. The natural signed-division implementation reproduces MSVC 4.2's `cdq/and/add/sar` sequence. A 32-bit signed return is significant: it produces the reference's terminal `movsx eax`, while a byte return produces the shorter `mov al` form. Diagnostic packed storage places the four globals at their observed candidate VAs; final ownership of that surrounding data remains unverified.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](scaled-mode-byte-byteexact-report.json) has zero unmatched bytes.
