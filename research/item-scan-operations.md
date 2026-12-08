# Item scan operations

Status: **raw byte-exact**, 87/87 bytes across two functions. Names are descriptive; no historical symbols are claimed.

`CountMatchingScanItems` scans ten packed `0x52`-byte items starting at observed object offset `+0x74`. It counts entries whose low flag bit is set and whose byte at item offset `+0x11` equals the argument. The reconstruction uses the original countdown/pointer-increment shape.

`WidthScalingObject::ScaleByWidth` reads a width byte from the observed table at object offset `+0x10` using a four-byte stride, then computes `(((1 << width) - 1) * scale + 0x7f) / 0xff` with signed division. It is a real C++ member function compiled with MSVC `/TP`, matching the observed thiscall ABI.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](item-scan-operations-byteexact-report.json) matched all 87 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.

The claimed object-list byte search at RVA `0x000f5240` is not included: its loop body matches, but the isolated probe uses `test edx,edx` for the first null check where the reference uses `cmp edx,eax`. That task remains open rather than counted as exact.
