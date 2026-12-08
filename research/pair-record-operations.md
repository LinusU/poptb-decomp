# Pair record operations

Status: **raw byte-exact**, 65/65 bytes across two functions. Names are descriptive; no historical symbol is claimed.

`StoreFourFields` writes four dword arguments into consecutive output fields. `StoreZeroedPairCopy` zeroes the first pair of output dwords and copies a pair from the input into the following two fields. `src/reconstructed/pair_record_operations.c` uses ordinary C array access with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](pair-record-operations-byteexact-report.json). Exact record ownership, historical names, translation-unit boundaries, and final link order remain unverified.
