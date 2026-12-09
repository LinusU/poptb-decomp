# Indexed object word store

Status: **raw byte-exact**, 35/35 bytes. The name is descriptive; no historical object ownership is claimed.

The cdecl function loads an index from object dword `+0x24` and a table pointer from `+0x20`, reads a dword at `table+index*532+0x20c`, and stores its low word at global `0x89c6dd`. The entry VA is embedded at `.rdata` RVA `0x001d85a4`. Modeling the loaded value as a dword before truncating it reproduces the reference's dword load and `dx` store; a direct word load compiles to different operand-width forms.

The reconstruction is [`indexed_object_word_store.c`](../src/reconstructed/indexed_object_word_store.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](indexed-object-word-store-byteexact-report.json) has zero unmatched bytes. Historical names, object meaning, translation-unit membership, and final link order remain unverified.
