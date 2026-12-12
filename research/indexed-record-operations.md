# Indexed record operations

Status: **raw byte-exact**, 77/77 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `InvokeIndexedExternal` at `0x001662c0` decomposes the input into a masked high table offset and a low five-bit lane. It multiplies the lane by 36, adds 12 to a pointer loaded from the table based at `0xd0a890`, and passes the resulting pointer through external indirect slot `0xd0c680`. A direct-call scan found 11 callers, beginning at RVA `0x0015e1c3`.
- `InitializeRecord108` at `0x000b1300` zeroes a 27-dword record using the compiler's inline `rep stosd` loop form, stores `0x6c` in the first dword, and invokes explicit table slot `+0x58` with the method object followed by the record. A direct-call scan found three callers, beginning at RVA `0x000878dc`.

The reconstruction is [`indexed_record_operations.cpp`](../src/reconstructed/indexed_record_operations.cpp), ordinary C++ with no assembly. The explicit arithmetic in `InvokeIndexedExternal` reproduces MSVC 4.2's exact mask, shift, scale, and addition schedule. The record zero fill is written as a constant-bound loop, which MSVC 4.2 lowers to the reference's inline `rep stosd`; no intrinsic or assembly is used. Harness-controlled spanning-array placement gives memory operands their reference absolute addresses and is harness evidence only.

The strict unmasked comparison in [the report](indexed-record-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indexed-record-operations-ranges.json). Historical names, table ownership, translation-unit membership, and final link order remain unverified.

## Nearby open copies

Two additional probes remain uncommitted. `0x000a2920` reproduces the full `rep movsd` record copy but swaps the independent destination-immediate and source-add instructions. `0x00158b80` reproduces the guarded copy body but schedules the destination `lea` before the third-argument reload unlike the reference. These are scheduler-order differences, not semantic mysteries; they remain open rather than using assembly or byte patching.
