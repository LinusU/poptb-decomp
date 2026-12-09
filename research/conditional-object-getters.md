# Conditional object getters

Status: **raw byte-exact**, 43/43 bytes. Names are descriptive; no historical class or method ownership is claimed.

- `SelectObjectField` returns field `+0x14` when nonzero, otherwise field `+0x2c`. Its entry VA is embedded at `.rdata` RVAs `0x00194568` and `0x001945e0`.
- `GetSelectedField18` returns `-1` when the child pointer at `+0x04` is null, otherwise field `+0x18`. Its entry VA is embedded at `.rdata` RVA `0x00192d1c`.
- `GetTableCountChecked` returns `-1` when the table pointer at `+0x08` is null, otherwise the first table dword. Its entry VA is embedded at `.rdata` RVA `0x0019432c`.

The reconstruction is [`conditional_object_getters.c`](../src/reconstructed/conditional_object_getters.c), ordinary C++ with no assembly. The conditional-expression and early-return forms reproduce the three distinct MSVC 4.2 branch layouts exactly. The strict unmasked comparison in [the report](conditional-object-getters-byteexact-report.json) has zero unmatched bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.
