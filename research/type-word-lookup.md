# Signed type word lookup

Status: **raw byte-exact**, 24/24 bytes. The name is descriptive; no historical ownership is claimed.

`LookupTypeWord` at `0x0000a0a0` has one direct caller at `0x000da646`. It zero-extends the object byte at `+0x2b`, multiplies it by the observed 76-byte record stride, sign-extends the word at `0x005a724e+76*type`, and returns it as a 32-bit signed value. Expressing the table as signed shorts makes the stride calculation `38*type` in source.

The reconstruction is [`type_word_lookup.c`](../src/reconstructed/type_word_lookup.c), ordinary C with no assembly. The natural implementation reproduced the reference's two-`lea` stride calculation immediately; the important type detail is a 32-bit signed return, which causes MSVC 4.2 to emit `movsx eax` rather than a 16-bit `mov ax`.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. Diagnostic storage padding places the word entries at candidate VA `0x005a724e`, making the indexed memory operand byte-exact; final source-level ownership and decomposition of the surrounding records remain unverified. The strict unmasked comparison in [the report](type-word-lookup-byteexact-report.json) has zero unmatched bytes.
