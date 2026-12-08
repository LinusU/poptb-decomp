# Packed bit operations

Status: **raw byte-exact**, 87/87 bytes across three functions. Names are descriptive; no historical symbols are claimed.

`IndexedRecord` computes a 148-byte-strided record address from the object's base pointer. `MakePackedDword` masks two arguments to seven bits, places them at bit offsets 8 and 16, combines them with the base argument, and sets bits `0x82`. `SplitBitPosition` writes the signed quotient `value/8` and corresponding remainder through two output pointers. The reconstructions are ordinary C/C++ in `src/reconstructed/indexed_record_address.c`, `src/reconstructed/packed_dword_composition.c`, and `src/reconstructed/bit_position_split.c`, with no assembly.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](packed-bit-operations-byteexact-report.json) matched all 87 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.
