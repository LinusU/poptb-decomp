# Source layout

This directory reserves the reconstruction workspace. Historical file boundaries belong in the target split map only after review. Work that requires a provisional translation unit should use a descriptive name. Keep the candidate historical filename in the evidence record until PC inputs support the association.

Prioritize declarations, packing, calling conventions, section placement and translation-unit order that can be demonstrated. Shared layout declarations are reviewed centrally. Build probes and repository tooling live under `tools/`.

`reconstructed/terrain_height.c` contains the semantic reconstruction of `SampleTerrainHeight` at PC RVA `0x0004e940`. It is deliberately not presented as a matching implementation: the pinned compiler probe is still 145/168 normalized instruction positions. Its evidence and reproducible compiler invocation are in `research/sample-terrain-height.md`. The adjacent diagnostic exact source remains in `research/object-terrain-height-diagnostic.c`; its synthetic data and predecessor are not final source-layout evidence.
