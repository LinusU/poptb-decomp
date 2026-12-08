# Object and string leaf operations

Status: **raw byte-exact**, 108/108 bytes across four functions. Names are descriptive; no historical symbols are claimed.

The batch reconstructs four small operations:

- `IndexedObject::GetIndexedValue` uses the observed C++ member-function ABI: the object is in `ecx`, one dword index is passed on the stack, and the callee removes four bytes. It returns the indexed dword in the observed array base at object offset `+0x2014`.
- `WriteObjectByteA8AndFlag` uses the observed `cdecl` two-argument ABI. It writes the byte argument at object offset `+0xa8` and sets bit `0x10` in the byte at `+0x76`. The disjoint source-level stores are written in byte-then-flag order; MSVC 4.2 schedules the independent flag update first, matching the reference.
- `CopyStringBytes` uses the observed `cdecl` two-argument ABI and copies a NUL-terminated byte string with the MSVC `strcpy` intrinsic. The inline expansion scans the source with `repne scasb`, copies complete dwords with `rep movsd`, and copies the residual bytes with `rep movsb`.
- `InitializeHighObjectFields` uses the observed register-argument ABI represented as `fastcall`: the value is in `ecx` and the object is in `edx`. It stores the value at `+0x600`, then zeroes `+0x508`, `+0x504`, `+0x500`, and `+0x604` in that order.

The pinned MSVC 4.2 `/O2 /MT /TP` probe was linked without CRT. The string copy is a compiler intrinsic, not a linked CRT implementation or an assembly block. The strict unmasked comparison in [the report](object-string-leaf-operations-byteexact-report.json) matched all 108 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.
