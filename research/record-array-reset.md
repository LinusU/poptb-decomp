# Record array reset

Status: **raw byte-exact**, 74/74 bytes at `0x00001040`. The name is descriptive; no historical ownership is claimed.

`ResetRecordArray` stores byte constants `0x1c`, `0x0f` and `0x20` at `0x937aae` through `0x937ab0`, stores word constant `0x93` at `0x937aa8`, `0x937aac` and `0x937aaa`, then calls the downstream operation at `0x00001790`. It clears `0xbea` bytes beginning at `0x937c46` — consistent with 50 stride-61 records — and clears word `0x96aa7c`. The constant-bound byte loop is naturally emitted by MSVC 4.2 as `rep stosd` for `0x2fa` dwords followed by one `stosw`; no intrinsic or assembly is used. A direct-call scan found four callers, beginning at RVA `0x0002b581`.

The reconstruction is [`record_array_reset.cpp`](../src/reconstructed/record_array_reset.cpp), ordinary C++. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`. Harness-only volatile filler and an empty downstream stub place that stub exactly `0x750` bytes after the reconstructed entry, reproducing the call displacement. The filler and stub are linkage scaffolding only, not claims about the downstream operation.

The linked map places `ResetRecordArray` at candidate RVA `0x00001000` and the layout-anchor target at candidate RVA `0x00001750`. The strict unmasked comparison in [the report](record-array-reset-byteexact-report.json) covers only the reconstructed 74-byte entry and has zero unmatched bytes, with the mapping in [the range manifest](record-array-reset-ranges.json). Historical naming, downstream semantics, array ownership, translation-unit membership, and final whole-image link order remain unverified.
