# Even-byte word expansion

Status: **raw byte-exact**, 65/65 bytes. `ExpandEvenBytesToWords` is a descriptive name; no historical symbol is claimed.

The function uses the observed `cdecl` two-argument ABI. Its first argument is a 16-bit packed value and its second is a word output pointer. A small union temporary exposes the input bytes. Both bytes are masked with `0xfe`; each masked byte is incremented, shifted into the high byte of a word, and stored to consecutive output words. The pinned MSVC 4.2 `/O2 /MT` probe reproduces the reference's byte-wise temporary layout, 16-bit increment/shift sequence, and store order exactly.

The strict unmasked comparison in [the report](even-byte-word-expansion-byteexact-report.json) matched all 65 reference bytes. Complete callers' data interpretation, historical naming, translation-unit boundaries, and final link order remain unverified.
