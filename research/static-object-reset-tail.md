# Static object reset tail call

Status: **raw byte-exact**, 20/20 bytes at `0x00029070`. Names are descriptive.

`ResetAndInvokeStaticObject` clears dword `0x0059c294`, places static object address `0x0065ca38` in `ecx`, and tail-calls the downstream operation at `0x00060890`. A direct-call scan found one caller at RVA `0x0001fb80`.

The reconstruction is [`static_object_reset_tail.cpp`](../src/reconstructed/static_object_reset_tail.cpp), ordinary C++ with no assembly. This task also establishes a useful harness refinement for long forward displacements: `image_data` can be allocated in `.text` with MSVC 4.2 `#pragma data_seg` / `__declspec(allocate)`, so the reference image-data base remains exactly `0x00402000` even when large filler makes the candidate text section too long for the normal data-section layout. Harness-only filler reproduces the forward displacement; filler and the downstream stub are layout scaffolding only.

The strict unmasked comparison in [the report](static-object-reset-tail-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](static-object-reset-tail-ranges.json). Historical naming, object ownership, translation-unit membership, and final link order remain unverified.
