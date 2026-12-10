# Small byte operations

Status: **raw byte-exact**, 90/90 bytes across three functions. The names are descriptive; no historical ownership is claimed.

- `TestPairedByteMode` at `0x0009cfc0` returns one when byte `0x88f000` is two and byte `0x96ead4` is nonzero; otherwise it returns zero. A direct-call scan found one caller at RVA `0x000a4792`. The positive conditional formulation reproduces the reference's two-branch boolean layout exactly.
- `LookupHighNibble` at `0x000c2ae0` computes `index*56`, reads a byte relative to the second argument plus `0x96071e`, and returns its high nibble. A direct-call scan found two callers, beginning at RVA `0x0001c3da`. The natural stride expression reproduces MSVC 4.2's `8x-x` then scale-8 address form exactly.
- `IncrementWrappingByte` at `0x000f0f60` increments byte field `+0x39`, sign-extends byte global `0x5a9f45`, and clears the field when the incremented value reaches that signed limit. A direct-call scan found three callers, beginning at RVA `0x00003486`.

The reconstruction is [`small_byte_operations.c`](../src/reconstructed/small_byte_operations.c), ordinary C with no assembly. Harness-controlled spanning-array placement gives globals their reference absolute addresses; that placement is harness evidence only. The strict unmasked comparison in [the report](small-byte-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](small-byte-operations-ranges.json). Historical names, table ownership, translation-unit membership, and final link order remain unverified.

## Nearby blocked store

The separate 21-byte store at `0x000c2fc0` remains blocked on register selection rather than semantics. It stores immediate one to dword `0x5d4678`, then stores its argument to dword `0x5d467c` using `ecx`. Readable probes consistently use the shorter `eax`/opcode-`a3` absolute-store form instead. Volatile, comma-expression, register-local, nested-expression, and lower-optimization variants either made the same choice or disturbed the frame/body. No assembly or byte patching was used.
