# Bounded buffer position setter probe (`0x00159530`)

Status: **blocked negative result**, not counted as byte-exact.

The 49-byte reference at `[0x00159530,0x00159561)` is a thiscall-style bounded position setter. It loads capacity from `+0x0c` into `eax`, the argument into `edx`, forms a pointer to `+0x04` in `esi`, clamps the stored position, records status zero/one at `+0x10`, writes a zero byte through the buffer pointer at `+0x08`, and returns with `ret 4`.

A readable C++ member-function probe using an explicit pointer to `position_04` reproduced the operation stream and most of the byte sequence under MSVC 4.2 `/TP /O1`: correct registers, branches, clamping, final `ecx` use, and epilogue. The residual mismatch is only instruction scheduling near the entry: the probe emits `lea esi,[ecx+4]` before loading the argument, while the reference emits the argument load first. `/O2` instead permutes the capacity/argument registers. Tested source variations included direct member access, explicit pointer/reference forms, local capacity/request temporaries, inverted comparison spelling, a result-bearing signature, and `/O1`/`/O2` combinations. None reproduced both the reference register allocation and entry scheduling.

The nonmatching probe source was not committed. This note preserves the negative result so future work can test translation-unit context or additional MSVC 4.2 optimization controls rather than repeating the same isolated-probe variants.
