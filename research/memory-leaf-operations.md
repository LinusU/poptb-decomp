# Memory leaf operations

Status: **raw byte-exact**, 149/149 bytes across six functions. Names are descriptive; no historical symbols are claimed.

The batch reconstructs six small operations:

- `CopyFiveByteRecord` copies a five-byte record passed by value into observed object offset `+0x10`. The pass-by-value ABI is significant: the callee reads the record directly from its incoming stack arguments.
- `ZeroFortySixDwords` clears 46 consecutive dwords.
- `FillNegativeVolume` cubes its dimension argument and, when positive, fills that many dwords with `0xffffffff`. It uses the observed `stdcall` two-argument ABI.
- `ZeroObjectByteRange` clears 0x52 bytes at observed object offset `+0x8bf`; MSVC emits the reference's dword/store-word sequence.
- `ObjectFlagPredicate` tests bits `0x80` and `0x800` in the dword at object offset `+0x10` together with a byte argument.
- `GuardedFloatStore` converts a double argument to float, stores it at object offset `+0x28`, and sets object flag bit `0x1` when both guard and object are nonzero.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](memory-leaf-operations-byteexact-report.json) matched all 149 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.
