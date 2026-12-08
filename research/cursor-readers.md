# Cursor readers

Status: **raw byte-exact**, 88/88 bytes across five functions. Names are descriptive; no historical symbol is claimed.

The family contains dword, qword, and word readers that advance a pointer stored through a cursor argument before reading the newly skipped value. The dword and qword forms are duplicated at PC RVAs `0x00161780` and `0x00161790`; those duplicates receive independent descriptive source names because exact historical identity is unproven. The pinned export labels the first group `get_int_arg`, `get_int64_arg`, and `get_short_arg`, but those labels are not promoted to historical names here.

`src/reconstructed/cursor_readers.c` uses ordinary C pointer arithmetic and MSVC 4.2 `__int64`, with no assembly. The pinned `/O2 /MT` candidate is exact in [the report](cursor-readers-byteexact-report.json). The dead-looking final qword `sub` is compiler codegen for the observed formulation and is preserved by byte identity rather than source-level explanation. Exact type ownership, translation-unit boundaries, and final link order remain unverified.
