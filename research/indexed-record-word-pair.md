# Indexed record word-pair copy

Status: **raw byte-exact**, 50/50 bytes. The name is descriptive; no historical symbol or table ownership is claimed.

`CopyIndexedRecordWords` at RVA `0x000296b0` takes three stack arguments and returns with plain `ret`. It subtracts 32 from the element index, loads a pointer from the dword table at object field `+4`, and copies two zero-extended words at byte offsets `+4` and `+6` in that record into output dwords `+0` and `+4`.

The important high-level detail is that `index` itself is reduced before both accesses. Writing `index-32` separately in each expression makes MSVC 4.2 fold the bias into both addressing modes. The in-place reduction reproduces the reference's `sub edi,0x20`, including the transition from `[eax+edi*4-0x80]` before the store to `[eax+edi*4]` afterward. Repeating the complete expression also preserves the reference's reload of object field `+4` after the first output store, which is required because the output may alias the object or table storage.

The source is [`indexed_record_word_pair.c`](../src/reconstructed/indexed_record_word_pair.c). The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](indexed-record-word-pair-byteexact-report.json) matched all 50 reference bytes with zero unmatched candidate bytes. Historical naming, table ownership, exact ABI, original translation-unit membership, and final link order remain unverified.
