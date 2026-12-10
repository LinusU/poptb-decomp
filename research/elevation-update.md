# Elevation update

Status: **raw byte-exact**, 36/36 bytes at `0x00045c20`. The object and wrapper names are descriptive; no historical ownership is claimed.

`UpdateElevation` reads word fields `+0x3d` and `+0x3f` from its object argument, passes them to `SampleTerrainHeight` at `0x0004e940`, stores the word result at object field `+0x41`, and clears bit `0x400` in object dword `+0x10`. A direct-call scan found 12 callers, beginning at RVA `0x00045b93`.

The reconstruction is [`elevation_update.cpp`](../src/reconstructed/elevation_update.cpp), ordinary C++ with no assembly. MSVC 4.2 naturally reproduces the object preservation, word argument pushes, result store, stack cleanup and flag mask. Harness-only volatile filler and an empty `SampleTerrainHeight` stub place that target exactly `0x8d20` bytes after the reconstructed entry, reproducing the call displacement. The filler and stub are linkage scaffolding only; the real terrain-height operation remains a separate blocked task and is not counted here.

The linked map places `UpdateElevation` at candidate RVA `0x00001000` and the target anchor at candidate RVA `0x00009d20`. The strict unmasked comparison in [the report](elevation-update-byteexact-report.json) covers only the reconstructed 36-byte wrapper and has zero unmatched bytes, with the mapping in [the range manifest](elevation-update-ranges.json). Historical naming, object ownership, final source spelling, translation-unit membership, and final whole-image link order remain unverified.
