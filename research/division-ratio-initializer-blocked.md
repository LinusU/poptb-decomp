# Division-ratio initializer probe (`0x0001d410`)

Status: **blocked negative result**, not counted as byte-exact.

The 57-byte leaf initializes the division-ratio state at data addresses
`0x5fe400` through `0x5fe428` and stores the signed quotient of
`0xffff0000` divided by the divisor at `0x5fe428`:

```text
xor ecx,ecx
mov eax,0x100
mov [0x5fe424],ecx
mov [0x5fe410],eax
mov [0x5fe400],eax
mov [0x5fe404],ecx
mov dword [0x5fe420],1
mov eax,0xffff0000
cdq
idiv dword [0x5fe428]
mov [0x5fe414],eax
ret
```

Readable MSVC 4.2 `/O2 /MT` probes reproduce the store order, the signed
`cdq; idiv` tail, and the final accumulator store. The remaining difference
is only the setup register permutation: natural probes use `eax` for zero
and `ecx` for `0x100`, while the reference uses `ecx` for zero and `eax`
for `0x100`.

Negative results preserved here:

- reversing or interleaving the local declarations did not change the
  permutation;
- deriving zero from the scale (`scale-scale`, `scale*0`, `scale&0`,
  `scale^scale`, and related forms) was constant-folded without changing
  allocation;
- deriving the stored one from the scale was likewise folded;
- declaring the numerator first or loading the divisor into a local did not
  make the accumulator live early enough to affect allocation;
- direct constant-pointer, extern-array, extern-struct, local-base, and
  indexed-base forms all folded to the same absolute-store allocation;
- `/O1`, `/O2`, `/Os`, `/Ox`, `/Og`, `/G3`, `/G5`, and `/TP` kept the same
  permutation;
- one- and two-argument `__fastcall` probes rotated `0x100` into `edx` or
  caused immediate stores, but zero still materialized in `eax`;
- one hundred varied translation-unit predecessor contexts did not produce
  the needed `xor ecx,ecx; mov eax,0x100` opening.

Nonmatching source was not committed.
