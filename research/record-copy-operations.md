# Record copy operations

Status: **raw byte-exact**, 142/142 bytes across three functions. Names are descriptive; no historical symbols are claimed.

The batch reconstructs three related record copies:

- `IndexedCopyObject::CopyIndexedRecord` uses the observed C++ member-function ABI. The object is in `ecx`; the output pointer and index are stack arguments. It computes a 148-byte indexed slot in the record base stored at object offset `+0x00`, copies six dwords from slot offset `+0x28`, and returns the output pointer.
- `CopyFortyByteRecord` uses the observed `cdecl` two-argument ABI. It copies ten dwords from input offset `+0x18` to the output and returns the output pointer. The first four dword copies are distinct source-level copies; the trailing six-dword record copy lets MSVC emit the reference's `rep movsd` tail.
- `RecordCopyObject::InitializeCopy` uses the observed C++ member-function ABI. It zeroes object fields `+0x20` and `+0x24`, performs the same forty-byte copy into the object, and returns the object pointer. Modeling the destination as the function result is significant: it preserves the reference register allocation without synthetic code.

The pinned MSVC 4.2 `/O2 /MT /TP` probe was linked without CRT. The strict unmasked comparison in [the report](record-copy-operations-byteexact-report.json) matched all 142 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.
