# Object-list byte count probe (`0x00018da0`)

Status: **blocked negative result**, not counted as byte-exact.

The 58-byte function counts list nodes whose byte at `+0x2b` equals the low 16 bits of the second argument and whose unaligned dword at `+0x7a` has bit `0x80` set. The head is the unaligned dword at owner `+0x881` and the next link is at node `+0x08`.

A packed readable C probe now reproduces the exact loop body, branch layout, head/node register (`ecx`), byte-temporary use of `ebx`, count in `eax`, and initial null-test ordering. The only remaining difference is one register swap in the loop-invariant setup: the probe places the masked value in `edx` and constant `0x80` in `esi`, while the reference places the masked value in `esi` and constant `0x80` in `edx`.

Variant probes that force the value into `esi` disturb the node register or flag-test form; optimization flags and several translation-unit predecessor contexts did not produce the needed swap. Nonmatching source was not committed.
