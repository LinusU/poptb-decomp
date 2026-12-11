# Scoped member operation (1 function, 119 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op12DEC0` (`Host12e::M2`) at `0x0012dec0` (119 bytes) — member operation with scoped object: constructs the shared three-field local with `(this+0xf0, 1)`, conditionally invokes an unsolved member with a string-global argument when the field at `this+0xe0` is nonzero (setting `this+0xe4` to 1), then the explicit release operation and scope exit. Byte-perfect on first compile. **Runner lesson: filler seeds must start large (4096) and stub ordering must match the reference's actual target distance ordering** — wrong ordering floor-locks the triangular iteration because the required filler goes negative (documented failure mode: identical constant positive errs across two axes).

Reconstruction notes: ordinary C++ in [`scoped_member_operation.cpp`](../src/reconstructed/scoped_member_operation.cpp); no assembly. See [the range manifest](scoped-member-operation-ranges.json) and [the strict report](scoped-member-operation-byteexact-report.json). Historical naming and ownership remain unverified.
