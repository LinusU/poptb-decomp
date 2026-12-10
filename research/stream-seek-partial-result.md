# StreamSeeker::Seek at 0x0015a2c0 — partial result, blocked on instruction selection

Status: **structure recovered, 109/157 bytes reproducible; do not commit.**

A `thiscall` stream-seek dispatch in the `56578bf1` member family, 157 bytes,
16-aligned and `int3`-delimited. Recovered semantics (high confidence):

```cpp
int StreamSeeker::Seek(int offset, int whence)  // object: inner stream ptr +4,
{                                               // size +0x10, position +0x14, base +0x18
  switch (whence) {
  case 0:  // absolute: validate 0 <= offset <= size, seek to offset+base, origin 0
  case 1:  // relative: validate position+offset within size, then forward the RAW
           // offset with origin 1 — the inner stream performs the relative seek
           // itself; the validation only pre-checks the resulting position
  case 2:  // end-relative: reject positive offsets, reject -offset > size,
           // seek to base+size+offset with origin forced to 0
  }
  // shared tail: inner->vtable slot 3 (at [vtable+0xc]) receives (absolute, origin);
  // on success subtracts base, stores to position member, returns it; else -1
}
```

The switch dispatch layout, all four outlined `return -1` blocks, the case-0/2
validation chains, and the shared virtual-call tail reproduce exactly once block
ordering falls out of positive-guard form (`if (valid) { ...; break; } return -1;`).
Two instruction-selection spots resist every tested variant (~6 source variants ×
5 flag sets, `/Ox /O2b2 /O2it /O1 /Oy-`):

1. case-1 validation compare: reference encodes `cmp [esi+0x10],eax; jae`
   (memory operand first); the harness consistently encodes the logically identical
   `cmp eax,[esi+0x10]; jbe` regardless of source operand order or casts.
2. case-2 end-position arithmetic: reference uses `add eax,ecx; add edx,eax`
   reusing the size register already loaded for validation; the harness always
   picks the `lea` reassociation (`add eax,edx; lea edx,[eax+ecx]`) even with a
   hoisted `endpos` temporary (which instead disturbed surrounding register
   allocation).

Both are the noise-sensitive register-coloring class documented in
[scan-loop-negative-result.md](scan-loop-negative-result.md): the bytes are right
in some original module context but the harness cannot reproduce the pressure.
The downstream displacement bytes all self-correct once these two selections
match — everything else is already byte-exact, so a future fix only needs these
six bytes. Probe artifacts in `build/probe-seek/`. Semantic model above is
corroborated by the family layout shared with [byte-invoker.md](byte-invoker.md)
and [guard-append.md](guard-append.md).

Next hypotheses if revisited: the original module may interleave other members
(changing register pressure), or the project used an MSVC 4.x variant with
different cmp canonicalization.
