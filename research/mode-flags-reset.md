# Mode flags reset

Status: **raw byte-exact**, 52/52 bytes at `0x00019a20`. The name is descriptive; no historical ownership is claimed.

`ResetModeFlags` accepts a byte value, clears the bytes at `0x969e99` and `0x969e98`, sets bit zero in byte `0x969e97`, clears word `0x89c6e3`, then ORs the argument byte into `0x969e97`. It finishes by setting byte `0x969e94` to one and clearing byte `0x969e9c`. A direct-call scan found six callers, beginning at RVA `0x00091b48`.

The reconstruction is [`mode_flags_reset.cpp`](../src/reconstructed/mode_flags_reset.cpp), ordinary C++ with no assembly. Volatile-qualified byte and word access macros preserve the reference's interleaving of independent memory operations under MSVC 4.2; the emitted machine instructions are ordinary byte and word stores and OR operations. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so the indexed absolute addresses encode their original values.

The linked map places `ResetModeFlags` at candidate RVA `0x00001000`. The strict unmasked comparison in [the report](mode-flags-reset-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](mode-flags-reset-ranges.json). Historical naming, global ownership, final source spelling, and final whole-image link order remain unverified.
