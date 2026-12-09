# Global word initializers

Status: **raw byte-exact**, 103/103 bytes across four operations. Names are descriptive; no historical subsystem or buffer ownership is claimed.

These functions write absolute word and byte locations. As with the direct-global leaf batch, `dta_58f150` is an implementation-layout model used to reproduce relocated absolute operands, not a claim that the original source had one array.

| Reference RVA | Operation | Size | Direct call evidence |
|---|---|---:|---|
| `0x00043980` | store `0x100` at word `0x895dce`, copy byte `0x895dd0` to `0x895dd1` and `0x895dd2` | 25 | `0x000a5139` |
| `0x00075530` | clear word `0x87cace`, and clear word `0x87cac2` when bit `0x40` of byte `0x89c663` is clear | 24 | `0x0002c099` |
| `0x0007aa80` | mask word `0x8922ee` with `0xfffe`, then clear words `0x8922f2`, `0x8922f0`, and `0x8922ec` | 30 | four sites including `0x000801c3` |
| `0x0007aaa0` | mask word `0x8922ee` with `0xfffd`, then clear words `0x892397` and `0x892395` | 24 | nine sites including `0x0003e9b1` |

The reconstruction is [`global_word_initializers.c`](../src/reconstructed/global_word_initializers.c), ordinary C with no assembly. The strict unmasked comparison in [the report](global-word-initializers-byteexact-report.json) matches all 103 reference bytes with zero unmatched candidate bytes. Historical names, buffer meanings, translation-unit membership, and final link order remain unverified.
