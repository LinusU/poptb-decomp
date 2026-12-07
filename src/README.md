# Source layout

This directory reserves the reconstruction workspace. Historical file boundaries belong in the target split map only after review. Work that requires a provisional translation unit should use a descriptive name. Keep the candidate historical filename in the evidence record until PC inputs support the association.

Prioritize declarations, packing, calling conventions, section placement and translation-unit order that can be demonstrated. Shared layout declarations are reviewed centrally. Build probes and repository tooling live under `tools/`.

`reconstructed/constant_true_predicate.c` reconstructs the 3-byte leaf at PC RVA `0x00002e20` as an `unsigned char` function returning 1. The linked MSVC 4.2 probe is raw byte-exact over `[0x00002e20,0x00002e23)`; evidence is in `research/constant-true-predicate.md`. Its descriptive name and source-file placement are provisional, so no historical split is claimed.

`reconstructed/advance_cell_pair.c` reconstructs the 35-byte two-word coordinate update at PC RVA `0x00005090`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00005090,0x000050b3)`; evidence is in `research/advance-cell-pair.md`. The `CellPair` layout is supported by the instruction widths and caller pattern, while the historical names and split remain unclaimed.

`reconstructed/byte_field_equals.c` reconstructs the 24-byte predicate at PC RVA `0x000f2460`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f2460,0x000f2478)`; evidence is in `research/byte-field-equals.md`. Adjacent getter/setter routines support the unsigned-byte field at `+0xaf`; historical names and the split remain unclaimed.

`reconstructed/terrain_height.c` contains the semantic reconstruction of `SampleTerrainHeight` at PC RVA `0x0004e940`. It is deliberately not presented as a matching implementation: the pinned compiler probe is still 145/168 normalized instruction positions. Its evidence and reproducible compiler invocation are in `research/sample-terrain-height.md`.

`reconstructed/terrain_object_area.c` contains the two-scan-loop reconstruction of `UpdateTerrainObjectArea` at PC RVA `0x000bdd40`, including the final terrain-flush call. Its isolated probe is 184 instructions versus 186 reference instructions; the linked raw comparison and unresolved spans are in `research/update-terrain-object-area.md`. Neither file counts as final implementation coverage.

The adjacent diagnostic exact sources remain in `research/`; their synthetic data and predecessors are not final source-layout evidence.
