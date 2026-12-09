# Multiply-divide operation blocker

Status: **blocked; no reconstruction committed**.

`FUNC-0001734D0` is a 13-byte three-argument multiply/divide leaf with two direct callers. The reference loads the first argument into `eax`, uses one-operand `imul` by the second argument, and immediately uses `idiv` by the third. This implements full 32×32-bit product semantics before a signed 32-bit divisor, as in Win32 `MulDiv`, rather than the truncated 32-bit intermediate result of ordinary C `a*b/c`.

MSVC 4.2 compiles ordinary C multiplication to two-operand `imul` plus `cdq`, and compiles an explicit `__int64` or `__emul` intermediate to a call to its 64-bit division helper. No pure-C formulation was found that expresses the reference's full-width product while using the single hardware `idiv` without assembly. No nonmatching source was committed.
