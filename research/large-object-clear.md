# Large object clear

Status: **raw byte-exact**, 18/18 bytes. `LargeDataObject::ClearData` clears 0x440 consecutive dwords starting at observed object offset `+0xbc`. It is a real C++ member function compiled with pinned MSVC 4.2 `/O2 /MT /TP`; MSVC emits the reference's `rep stosd` sequence. The strict unmasked comparison is in [the report](large-object-clear-byteexact-report.json). The name is descriptive; complete layout, historical naming, translation-unit boundaries, and final link order remain unverified.
