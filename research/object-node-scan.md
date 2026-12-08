# Object node scan

Status: **raw byte-exact**, 46/46 bytes. Names are descriptive; no historical symbols are claimed.

`ScanOwner::FindNodeByKey` uses the observed C++ member-function ABI, with the owner in `ecx` and one stack argument. It reads a null-terminated array of node pointers through owner field `+0x04`, compares each node's dword key at `+0x10` with the query key at the same offset, and stops at the first node whose key is greater than or equal to the query key. If the array ends first, the last non-null node remains selected. A selected node whose key is exactly eight is replaced with a null result.

The pinned MSVC 4.2 `/O2 /MT /TP` probe was linked without CRT. The strict unmasked comparison in [the report](object-node-scan-byteexact-report.json) matched all 46 reference bytes. Complete object identity, historical naming, translation-unit boundaries, and final link order remain unverified.
