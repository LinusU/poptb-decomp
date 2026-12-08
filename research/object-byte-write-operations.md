# Object byte-write operations

Status: **raw byte-exact**, 82/82 bytes across two functions. Names are descriptive; no historical symbols are claimed.

`WriteBigEndianWordToByteStream` writes the high byte of a word-sized value at the stream's current position, advances the position, writes the low byte, and advances the position again. The reconstruction uses named stream fields at observed offsets `+0x08` and `+0x14`.

`WriteObjectPackedBytePair` packs the low bytes of two arguments into the high half of a four-byte union temporary, sets object flag `0x20`, and stores the packed pair at observed object offset `+0x5a4`. The union layout is required to reproduce the compiler's observed stack placement; the reconstruction uses no assembly.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](object-byte-write-operations-byteexact-report.json) matched all 82 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.
