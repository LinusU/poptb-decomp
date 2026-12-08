# Strided word initializer

Status: **raw byte-exact**, 106/106 bytes. The name is descriptive; no historical symbol is claimed.

`InitializeStridedWordArrays` uses the observed `cdecl` one-argument ABI. It zeroes three strided word arrays: 286 entries beginning at object offset `+0x8a`, 30 entries beginning at `+0x97e`, and 19 entries beginning at `+0xa72`, each with a four-byte stride. It then writes one to word `+0x48a` and zeroes dwords `+0x169f`, `+0x169b`, `+0x16a7`, and `+0x1693` in that order.

The reconstruction uses ordinary counted loops. Separating the counter declaration from its assignment is significant for MSVC 4.2: it reproduces the reference's initial argument load, counter register allocation, pointer calculation, and loop schedule. The pinned `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](strided-word-initializer-byteexact-report.json) matched all 106 reference bytes. Complete object identity, historical naming, translation-unit boundaries, and final link order remain unverified.
