# Signed-byte word expansion

Status: **raw byte-exact**, 30/30 bytes. The name is descriptive; no historical symbol is claimed.

The range is `[0x0009a670,0x0009a68e)`. The next two bytes are `int3` padding. The entry uses the observed two-argument cdecl ABI: the first stack argument is the destination word pointer and the second is the source signed-byte pointer. The function copies bytes from the source into 16-bit destination words with sign extension, including the terminating zero byte/word. It advances the source by one byte and the destination by two bytes per iteration, tests the sign-extended value just stored, and returns the advanced source pointer in `eax`.

The reconstruction is [`signed_byte_word_expansion.c`](../src/reconstructed/signed_byte_word_expansion.c). Its explicit `current` output temporary and returned input pointer preserve the operation ordering and MSVC 4.2 register allocation: source in `eax`, walking destination in `esi`, current destination in `edx`, and the sign-extended value in `cx`. Removing the source-pointer result or simplifying the post-increment expressions lets the compiler use the shorter folded-address form and does not reproduce the reference.

The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The candidate function was linked at RVA `0x00001000`; the strict unmasked comparison in [the report](signed-byte-word-expansion-byteexact-report.json) matched all 30 reference bytes with zero unmatched candidate bytes. Historical naming, translation-unit boundaries, caller use of the returned pointer, and final link order remain unverified.
