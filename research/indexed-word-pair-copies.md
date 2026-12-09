# Indexed word-pair copies

Status: **raw byte-exact**, 117/117 bytes across three functions. Names are descriptive; no historical symbols or table ownership are claimed.

Each 39-byte function takes three stack arguments and returns with plain `ret`. No direct call references were found in the executable code scan, so the exact source-level calling convention is not established; the byte-level model is a three-argument cdecl function. The operation computes `base+index*8`, reads two zero-extended words at negative byte offsets `-0xfc` and `-0xfa` from that entry address, and stores them as dwords at output offsets `+0` and `+4`.

The references have two register-allocation shapes. `0x001279d0` computes the entry in `edx` and loads the output pointer afterward. `0x00116b80` and `0x00127a30` load the output pointer first and compute the entry in `ecx`. Their sources are:

- [`indexed_word_pair_copy.c`](../src/reconstructed/indexed_word_pair_copy.c) — `0x001279d0`
- [`indexed_word_pair_copy_duplicate.c`](../src/reconstructed/indexed_word_pair_copy_duplicate.c) — `0x00116b80`
- [`indexed_word_pair_copy_second_duplicate.c`](../src/reconstructed/indexed_word_pair_copy_second_duplicate.c) — `0x00127a30`

MSVC 4.2 allocation is translation-unit sensitive. The two early-output copies use small static codegen-context predecessors in their translation units. Those static helpers are eliminated from the emitted objects, are not counted as reconstruction coverage, and do not claim neighboring implementations; this limitation is recorded explicitly. Separate translation units are needed because repeating the same context in one file does not reproduce the early-output shape twice.

The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](indexed-word-pair-copies-byteexact-report.json) matched all 117 reference bytes with zero unmatched candidate bytes. Historical naming, table ownership, exact ABI, translation-unit boundaries, and final link order remain unverified.
