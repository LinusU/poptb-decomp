# Word countdown operation

Status: **raw byte-exact**, 30/30 bytes. The name is descriptive; no historical subsystem or buffer ownership is claimed.

`0x000ec390` performs eight iterations over word slots beginning at `0x955bd9` with a ten-byte stride. In each iteration it loads the word, decrements and stores it when nonzero, advances the cursor, and decrements the iteration count. The final loaded word remains in `eax` at return. A direct call at `0x000eca04` independently supports the entry, and padding follows the terminal `ret`.

The reconstruction is [`word_countdown_operation.c`](../src/reconstructed/word_countdown_operation.c), ordinary C with no assembly. Declaring the result as the function return value is important to the readable reconstruction: MSVC 4.2 then keeps the loaded word in `eax`, matching the reference allocation exactly. The pinned `/O2 /MT` candidate maps the function to candidate RVA `0x00001000`. The strict unmasked comparison in [the report](word-countdown-operation-byteexact-report.json) matches all 30 reference bytes with zero unmatched candidate bytes.

The absolute address and stride are exact instruction evidence only. Buffer meaning, ownership, historical names, translation-unit membership, and final link order remain unverified.
