# Object `+0x68` multi-field initializer

Status: **raw byte-exact**, 74/74 bytes. The name is descriptive; no historical object type is claimed.

`0x0010b6f0` is a cdecl operation with eight stack arguments. It writes dword `+0x68`, word fields `+0x70`, `+0x72`, `+0x74`, `+0x76`, and `+0x78`, byte fields `+0x7b` and `+0x7d`, and stores the sign-extended third word argument shifted left by 8 at `+0x6c`. Six direct calls support the entry: `0x00006fcf`, `0x0006397d`, `0x00063a35`, `0x00064a8b`, `0x000bc846`, and `0x000dd469`.

The reconstruction is [`object76_initializer.c`](../src/reconstructed/object76_initializer.c), ordinary C with no assembly, compiled as C++ with MSVC `/TP`. C++ compilation reproduces the reference's object/argument register allocation; the same implementation compiled as C swaps those registers. The strict unmasked comparison in [the report](object76-initializer-byteexact-report.json) matches all 74 reference bytes with zero unmatched candidate bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.
