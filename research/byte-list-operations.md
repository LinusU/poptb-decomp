# Byte list operations

Status: **raw byte-exact**, 97/97 bytes across three functions. Names are descriptive; no historical symbol is claimed.

`ByteTypeIsAvailable` recognizes unavailable byte-type values 0, 6 and 0x13. `ClearMatchingByte` scans the first three bytes for a target and clears the match. `FindSpecialByte` scans the same fixed-size list and returns the first byte whose zero-extended value is 6 or 0x13, reloading the byte on the taken path as in the reference. All three use ordinary C and no assembly.

`FindSpecialByte` is placed in `src/reconstructed/byte_in_range.c` after the previously reconstructed `ByteInRange`. This ordering reproduces MSVC 4.2's byte-address operand selection. The two other operations are in `src/reconstructed/byte_list_operations.c`. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](byte-list-operations-byteexact-report.json). Exact object ownership, historical names, translation-unit boundaries, and final link order remain unverified.
