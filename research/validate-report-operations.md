# Validate and report operations (2 functions, 101 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Op9e7d0` at `0x0009e7d0` (40 bytes) — validation chain guarding a single operation: when the object fields at `+0x10` and `+0x4f` are nonzero and the byte at `+0x5a` is not 4, invokes an operation on the field at `+0x63` and stores its char result into the global byte at `0x5cae78`. Written as one boolean expression — the established forward-jump sharing layout.
- `OpEb70` at `0x0000eb70` (61 bytes) — error-report guard: when the argument is zero and the first word of the global object at `0x5d8c9c` is zero, passes the object, a string constant at `0x59994c` and `0x1d97` to a report operation, then conditionally closes the object when a second operation returns nonzero. Three forward axes converged in 4 iterations despite the coupling oscillation.

Reconstruction notes: ordinary C++ in [`validate_report_operations.cpp`](../src/reconstructed/validate_report_operations.cpp); no assembly. See [the range manifest](validate-report-operations-ranges.json) and [the strict report](validate-report-operations-byteexact-report.json). Historical naming and ownership remain unverified.
