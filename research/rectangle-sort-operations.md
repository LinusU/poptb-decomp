# Rectangle sort operations

Status: **raw byte-exact**, 112/112 bytes across two functions. Names are descriptive; no historical symbols are claimed.

The batch reconstructs two rectangle-ordering routines:

- `SortRectangleCoordinates` uses the observed `cdecl` one-argument ABI. It orders the first and third dword coordinates, then the second and fourth dword coordinates, using three-step xor swaps.
- `RectangleObject::SortCorners` is the equivalent observed C++ member-function form, with the object in `ecx` and no stack arguments.

The xor-swap dataflow is significant. MSVC 4.2 reproduces the reference's paired loads, comparison senses, intermediate stores, and register allocation when the swaps are written directly as compound xor assignments. The pinned `/O2 /MT /TP` probe was linked without CRT. The strict unmasked comparison in [the report](rectangle-sort-operations-byteexact-report.json) matched all 112 reference bytes. Complete object identities, historical naming, translation-unit boundaries, and final link order remain unverified.
