# Conditional entry operation 2

Status: **raw byte-exact**, 15/15 bytes at `0x000803f0`. Names are descriptive.

`InvokeConditionalEntry2` tests bit `0x02` of the byte at `0x0089c668`. When the bit is set it tail-invokes the adjacent operation at `0x00080400`; otherwise it returns. A direct-call scan found 1 caller, beginning at RVA `0x000a4bc4`.

The reconstruction is [`conditional_entry2.cpp`](../src/reconstructed/conditional_entry2.cpp), ordinary C++ with no assembly. The downstream empty function is harness layout scaffolding only. Addressed data is represented through an extern image-data array whose harness base is `0x00402000`; the constant index therefore produces the reference's direct absolute memory encoding. The strict unmasked comparison in [the report](conditional-entry2-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](conditional-entry2-ranges.json). Historical naming, flag meaning, translation-unit membership, and final link order remain unverified.
