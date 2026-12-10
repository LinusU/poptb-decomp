# Mode byte select

Status: **raw byte-exact**, 31/31 bytes at `0x000527d0`. The name is descriptive; no historical ownership is claimed.

`SelectModeByte` compares the low word of its argument with `0x100` using unsigned ordering. It loads the byte mode at `0x6a9900`; when the argument is below `0x100` and the mode is `0x0c`, it returns seven. Otherwise it returns the zero-extended mode byte. A direct-call scan found 43 callers, beginning at RVA `0x00015b2b`.

The reconstruction is [`mode_byte_select.cpp`](../src/reconstructed/mode_byte_select.cpp), ordinary C++ with no assembly. A volatile-qualified read preserves the reference's single early mode load in `cl`; all operations are ordinary byte comparisons and moves. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so the global byte operand encodes its original absolute address.

The linked map places `SelectModeByte` at candidate RVA `0x00001000`. The strict unmasked comparison in [the report](mode-byte-select-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](mode-byte-select-ranges.json). Historical naming, mode ownership, argument meaning, translation-unit membership, and final whole-image link order remain unverified.
