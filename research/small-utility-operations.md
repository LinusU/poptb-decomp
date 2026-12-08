# Small utility operations

Status: **raw byte-exact**, 97/97 bytes across three newly claimed functions. `InitializeZero`, `ThreeDwordsAreZero`, and `StoreDecimalTwoDigits` are descriptive names; no historical symbols are claimed.

`SixFieldObject::InitializeZero` clears all six object fields and returns the object pointer. `ThreeDwordsAreZero` checks three adjacent dword slots and returns `1` only when all are zero. `StoreDecimalTwoDigits` writes the tens and ones decimal digits for a signed dword and returns the output position after both digits. The decimal function independently recomputes division for the quotient and remainder expressions, matching the reference’s two `idiv` operations without using assembly.

The reconstructions are ordinary C/C++ in `src/reconstructed/six_field_object.c`, `src/reconstructed/zero_man_operations.c`, and `src/reconstructed/decimal_digit_store.c`. The pinned MSVC 4.2 `/O2 /MT` probe used `/TP` only where C++ member-function ABI was required. The strict unmasked comparison in [the report](small-utility-operations-byteexact-report.json) matched all 97 newly claimed bytes. As a regression check it also included the three previously certified six-field methods, for 210/210 matched bytes in the linked probe. Complete object layout, historical naming, translation-unit boundaries, and final link order remain unverified.
