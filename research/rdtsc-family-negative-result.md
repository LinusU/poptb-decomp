# Frame-based rdtsc family — negative result

Status: **blocked by the no-assembly rule, do not invest further.**

Seven frame-based functions (`0x00010c00`, `0x00010c40`, `0x00010c80`, `0x00010cc0`,
`0x0007cc20`, `0x00120680`, `0x00122320`) share one template: construct a 0x24-byte
local object (`lea ecx,[ebp-0x24]`, backward thiscall), copy its `+8` field into a
pair of adjacent globals, and when nonzero also store a timestamp there. The
timestamp instruction is `0f31` — **RDTSC** — preceded by `xor eax,eax; xor edx,edx`.

MSVC 4.2 has no rdtsc intrinsic (nor any other way to emit `0f31` short of inline
assembly), so these cannot be reconstructed as byte-exact under the project rule
against assembly blocks. The most plausible origin is a timing-support library or
shared header using `__asm rdtsc`. If the project ever admits a narrowly-scoped
exception for pre-intrinsic CPU instructions, the rest of the template is plain C++
and all seven copies (57 bytes each, differing only in call displacement and global
address pair) should batch trivially.
