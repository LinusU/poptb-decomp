# Low-bit population count probe (`0x0017bb00`)

Status: **blocked negative result**, not counted as byte-exact.

The 27-byte leaf at RVA `0x0017bb00` counts set bits in bit positions 0
through 30 of the fastcall-style `ecx` input. The pinned image bytes decode
as:

```text
mov edx,ecx
xor eax,eax
push esi
xor ecx,ecx
0x0017bb07:
mov esi,1
shl esi,cl
test edx,esi
je 0x0017bb13
inc eax
0x0017bb13:
inc ecx
cmp ecx,0x1f
jl 0x0017bb07
pop esi
ret
```

A natural readable implementation reproduces the entire loop, register
allocation, comparison, branch offsets, epilogue, and total size under both
MSVC 4.2 `/O1 /MT` and `/O2 /MT`:

```c
int __fastcall CountLowBits(int value)
{
    int count = 0;
    int bit;

    for (bit = 0; bit < 31; bit++) {
        if (value & (1 << bit))
            count++;
    }
    return count;
}
```

The remaining mismatch is only the ordering of the four-instruction setup.
The probe emits `push esi; mov edx,ecx; xor eax,eax; xor ecx,ecx`, while
the reference emits `mov edx,ecx; xor eax,eax; push esi; xor ecx,ecx`.

Negative results preserved here:

- `for`, `while`, and do/while forms all canonicalized to the same loop and
  the same prologue order;
- explicit input copies, split/combined initialization, declaration-order
  permutations, mask temporary forms, and count-increment spelling
  permutations did not move the push;
- identity operations and dead reassignment forms were optimized away
  before they could affect scheduling;
- input-dependent count biases did sometimes move a real `lea`/`mov`
  computation before `push esi`, demonstrating that the compiler can
  schedule across the callee-save push, but the necessary algebraically
  cancelling forms either kept extra arithmetic or collapsed back to the
  same probe order;
- conditional-expression opaque-zero forms, `goto`/label block-shape
  probes, extra unused fastcall parameters, C++ compilation, and sibling
  `CountLowZeroBits` translation-unit ordering did not help;
- `/O1`, `/O2`, `/Os`, `/Ot`, `/Ox`, `/Og`, `/Ow`, `/Ob0` through `/Ob2`,
  `/G3` through `/G5`, `/GB`, `/Oy`, fastcall/stdcall default-convention
  switches, and debug-info flags did not change the order;
- 150 varied translation-unit predecessor probes and 180 generated syntax
  permutations produced no hit.

Nonmatching source was not committed.
