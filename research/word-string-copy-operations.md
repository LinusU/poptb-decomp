# Word string copy operations

Status: **raw byte-exact**, 83/83 bytes across two functions. `AppendWordString` and `CopyWordString` are descriptive names; no historical symbols are claimed.

Both functions operate on zero-terminated 16-bit strings and return the original destination pointer. `AppendWordString` first scans the destination for its terminator; both then copy the source word-for-word including the terminator. The reconstruction in `src/reconstructed/word_string_copy_operations.c` is ordinary C with no assembly. Explicit output cursors preserve the MSVC 4.2 postincrement/temporary register allocation seen in the reference; otherwise the compiler folds the store into an address-with-displacement form.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. `AppendWordString` mapped to candidate RVA `0x1000`, `CopyWordString` to `0x1040`, and the strict unmasked comparison in [the report](word-string-copy-operations-byteexact-report.json) matched all 83 reference bytes. Historical naming, translation-unit boundaries, and final link order remain unverified.
