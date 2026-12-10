# Triple word initialization

Status: **raw byte-exact**, 28/28 bytes at `0x00001090`. The name is descriptive; no historical ownership is claimed.

`InitializeTripleWords` stores constant `0x93` in words `0x937aa8`, `0x937aac` and `0x937aaa`, then tail-dispatches the downstream operation at `0x00001790`. A direct-call scan found five callers, beginning at RVA `0x00084e8d`.

The reconstruction is [`triple_word_initialization.cpp`](../src/reconstructed/triple_word_initialization.cpp), ordinary C++ with no assembly. The natural trailing call is tail-optimized by MSVC 4.2 into the reference direct jump. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`; the filler object's initialized byte count was adjusted so that placement remained exact. Harness-only volatile filler and an empty downstream stub place that stub exactly `0x700` bytes after the reconstructed entry, reproducing the tail-jump displacement. The filler and stub are linkage scaffolding only, not claims about the downstream operation.

The linked map places `InitializeTripleWords` at candidate RVA `0x00001000` and the layout-anchor target at candidate RVA `0x00001700`. The strict unmasked comparison in [the report](triple-word-initialization-byteexact-report.json) covers only the reconstructed 28-byte entry and has zero unmatched bytes, with the mapping in [the range manifest](triple-word-initialization-ranges.json). Historical naming, downstream semantics, translation-unit membership, and final whole-image link order remain unverified.
