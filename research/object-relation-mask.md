# Object relation mask test

Status: **raw byte-exact**, 50/50 bytes. The name is descriptive; no historical ownership is claimed.

`TestObjectRelation` at `0x00016d70` has 6 direct callers, beginning at `0x00009066`. It reads signed type bytes at `+0x2f` from two objects. If either type is `-1`, or if the types are equal, it returns `1`. Otherwise it sign-extends the right object's type, loads a byte from the mask table at VA `0x009608b6`, shifts bit `1` left by the left object's type, and returns the masked conjunction.

The reconstruction is [`object_relation_mask.c`](../src/reconstructed/object_relation_mask.c), ordinary C with no assembly. The positive `second!=first` / `else return 1` formulation is significant: it reproduces the reference's forward equality branch over the mask calculation and the two adjacent independent return-one blocks. Shared `goto invalid` evidence reproduces the common invalid-type target without merging the equality return.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. Harness padding places `relation_mask_table` at candidate VA `0x009608b6`, making the indexed memory operand byte-exact. The strict unmasked comparison in [the report](object-relation-mask-byteexact-report.json) has zero unmatched bytes. Historical names, complete object layouts, translation-unit membership, and final link order remain unverified.
