# Object mode initialization

Status: **raw byte-exact**, 44/44 bytes at `0x000d3e00`. Names are descriptive.

`ConfigureModeObject` invokes the downstream object initialization operation at `0x000ea460`, stores its 16-bit mode argument at object offset `0x57`, and then sets flag bits `0x80` and `0x1000` in the dword at offset `0x0c`. A direct-call scan found one caller at RVA `0x000d37ef`.

The reconstruction is [`object_mode_initialize.cpp`](../src/reconstructed/object_mode_initialize.cpp), ordinary C++ with no assembly. Keeping the updated flags value in a local between the two bit-setting operations reproduces MSVC 4.2's exact register allocation: the mode argument is loaded and stored through `cx`, while the cumulative flags value remains in `eax`. Harness-only filler reproduces the forward call displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](object-mode-initialize-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](object-mode-initialize-ranges.json). Historical naming, object layout, translation-unit membership, and final link order remain unverified.
