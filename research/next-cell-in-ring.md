# FUNC-0009A3F0 · NextCellInRing reference check

The GOG Direct3D target passed the full executable SHA-256 and PE identity checks. The proposed function interval is `[0x0049a3f0, 0x0049a5be)`, 462 bytes. The [pilot notes](pilot-001.md) record 135 reachable instructions, ten in-range HIGHLOW operands, one exit through VA `0x0049a449`, and the four-entry side dispatch table immediately after the code interval. The table targets are `0x0049a45b`, `0x0049a468`, `0x0049a477`, and `0x0049a488`.

| Reference property | Value |
|---|---|
| Code size | 462 bytes |
| Raw range SHA-256 | `321ef7cf2915b1b48472cf67f601e50dfdec4dbbc5dd4a85c133f458ba087ef2` |
| Entry ABI | Three stack arguments: byte handle, two 32-bit output pointers |
| Result | Byte success flag consumed through `AL` |

## Reconstruction evidence

A local independent MSVC 4.2 `/O2 /MT` probe now reproduces the control-flow shape and most operation sequences. It has not been promoted to implementation source because register allocation remains translation-unit sensitive and no linked candidate exists.

The probe supports this shared slot layout, corroborated independently by `BeginCellRing`:

| Offset | Observed use |
|---:|---|
| +0 | byte active flag |
| +1 | byte iterator type/mode |
| +2 | byte current radius |
| +3 | byte maximum radius |
| +4/+5 | type 1: byte ring and side; type 2: signed word angle at +4 |
| +6 | signed word position |
| +8 | signed word end step |
| +10 | signed word current step |

Observed behavior:

1. The entry initializes a byte success flag to one, multiplies the byte handle by 12 with `lea ecx,[eax+2*eax]` followed by scaled indexing, and uses it directly as a slot index. No validation is visible.
2. Type 1 iterates square perimeters. The side byte dispatches through the four-entry jump table. The four sides produce `(position-ring, ring)`, `(ring, ring-position)`, `(ring-position, -ring)`, and `(-ring, position-ring)` in the first and second output slots, up to the output ordering in the C probe.
3. Type 1 increments the word position. When the doubled ring is not greater than the position, position resets to zero and the side advances. After side four, the ring advances; completion past the maximum radius clears the success byte.
4. Type 2 uses the current step as an index into a signed-byte pair table, producing the two 32-bit outputs with sign extension.
5. Type 2 increments position first. If it has not passed the second word of the stride-four ring table entry, step advances by two; when end is not greater than step, step wraps to the first word of the ring entry.
6. If position passes the second table word, radius increments. If maximum radius is not below the new radius, position resets to zero and end/step are recomputed with the same signed division-by-2048 expression seen in `BeginCellRing`; otherwise success clears.
7. The reference uses the ring table as pairs of signed 16-bit words at stride four. This corroborates the structure-array formulation documented in [begin-cell-ring.md](begin-cell-ring.md), rather than a flat `short` pointer.
8. The reference uses several translation-unit-sensitive allocation choices: `EBP` for a second zero-extended radius copy, a compiler temporary dword in the eight-byte local frame, a temporary pointer for the position word, `ECX`/`EBX` for the first/second outputs, and jump-table case register allocation. Isolated probes instead commonly use a four-byte frame, omit `EBP`, direct-index the position word, and reverse some output registers.
9. Inverting the type-2 radius-overflow test so the non-overflow step-advance path is the fallthrough reproduces the reference branch layout. Likewise, testing maximum radius with the successful reset path as fallthrough places the failure block at the end, as in the reference.

The strongest combined translation-unit probe now has **135 normalized instructions**, the same count as the reference. In object-file normalized text, **121 of 135 positions** compare equal; ten further positional differences are expected object-file displacement artifacts rather than instruction-shape differences. The remaining substantive mismatch is confined to the type-2 position update at reference instructions 91–96. The probe reproduces the reference's table-pair loads before the position update and reproduces the complete type-2 radius/branch tail instruction-for-instruction, but emits a direct `mov/inc/movsx/store` position sequence where the reference uses `lea eax,[esi+6]` followed by 16-bit `di` load/increment/store. The probe source uses a short position temporary converted through an int local and casts the comparison back to `SHORT`; this formulation was necessary to reproduce the reference table-load scheduling. Isolated statement-order variants otherwise place the position increment before the byte-pair table loads.

Optimization-flag probes are useful negative evidence: `/Ow` preserves more source memory ordering but disrupts the otherwise exact type-1 allocation and drops the radius temporary; `/O1` and `/Og-` are substantially worse. `/G3`, `/G4` and `/G6` do not change the critical ordering, while `/G5` introduces an additional branch-layout difference. These results continue to indicate ordinary `/O2` generation with translation-unit-sensitive allocation, not a different processor or aliasing flag.

Additional negative probes narrowed the position-pointer problem. Moving the `posp` assignment within the type-2 block does not stop MSVC from scalar-replacing it. Seventy-two synthetic translation-unit contexts also left the natural `SHORT *posp` form unchanged. Making the pointed-to position volatile preserves table-first ordering but incorrectly collapses the update to a single memory `inc`; making the pointer variable itself volatile does materialize `lea`, but also spills and reloads the pointer through the stack. Volatile-qualified cast expressions without a volatile object are optimized away and do not affect the output.

The 135-instruction probe remains a reconstruction heuristic. Relocation operands and compiler register allocation mean it is not a normalized or raw match claim.

## Comparison status

The strict comparison remains `not_compared`; there is no independently linked candidate PE or mapped 462-byte candidate interval. Running the pilot strict comparison without a candidate exits with status **2**, as expected. Once a candidate exists, compare the complete raw interval with `tools/compare_image_ranges --require-exact`, including the HIGHLOW operands and accounting for the out-of-range jump table separately.
