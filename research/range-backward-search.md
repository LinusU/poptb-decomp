# Backward byte search

Status: **raw byte-exact**, 61/61 bytes. `RangeRecordObject::FindByteBackward` is a descriptive name; no historical symbol is claimed.

The thiscall method searches backward through a bounded byte range for the first byte of the input byte string. It rejects a zero needle or empty range, clamps the initial zero-based index to the supplied limit, scans backward while the cursor remains inside the range, and returns the found index or `-1`. The exact comparison orientation comes from the empty-`if` form `if(limit>index){}else index=limit`, which reflects the compiler-visible branch shape rather than a redundant runtime operation.

The reconstruction in `src/reconstructed/range_backward_search.c` is ordinary C++ compiled with MSVC `/TP` and no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](range-backward-search-byteexact-report.json). Exact object ownership, historical naming, translation-unit boundaries, and final link order remain unverified.
