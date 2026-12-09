# Type byte lookup

Status: **raw byte-exact**, 64/64 bytes. The name is descriptive; no historical ownership is claimed.

`LookupTypeByte` at `0x00002e30` has 9 direct callers, beginning at `0x000d349c`. It tests bit `2` of the mode flag byte at VA `0x0089d17c`. When the bit is set, it reads object byte `+0x2b`, returns `0x27` for type `7`, and otherwise reads a table byte at `0x005a7064+50*type`. When the bit is clear, it performs the same table lookup directly from the object's type byte. The two paths use different but equivalent stride calculation schedules.

The reconstruction is [`type_byte_lookup.c`](../src/reconstructed/type_byte_lookup.c), ordinary C with no assembly. The natural conditional implementation reproduced the reference's comparison layout and both stride calculations immediately. Diagnostic storage padding places the table and mode flag at the observed candidate VAs, making both absolute memory operands byte-exact; final source-level ownership and decomposition of the surrounding data remain unverified.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](type-byte-lookup-byteexact-report.json) has zero unmatched bytes.
