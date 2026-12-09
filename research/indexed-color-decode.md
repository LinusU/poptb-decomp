# Indexed color record decode

Status: **raw byte-exact**, 108/108 bytes across two duplicate implementations. Names are descriptive; the table is only evidenced as a four-byte-per-index color/component table, with no historical palette ownership claimed.

Both functions receive an object in `ecx` and a byte index as their first stack argument. They store the index at object byte `+0x04`, scale the zero-extended index by four, copy three table bytes beginning at `0xd05528` into object bytes `+0x02`, `+0x01`, and `+0x00`, store `0xff` at `+0x03`, and return the object pointer.

| Reference RVA | Size | Direct calls |
|---|---:|---:|
| `0x00015f70` | 54 | 199, beginning at `0x00015c16` |
| `0x000525d0` | 54 | 65, beginning at `0x00052585` |

The reconstruction is [`indexed_color_decode.c`](../src/reconstructed/indexed_color_decode.c), ordinary C with no assembly. The separate `third` temporary reproduces the reference's table-byte load before the `0xff` store. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array.

The strict unmasked comparison in [the report](indexed-color-decode-byteexact-report.json) maps the same byte-exact candidate body to both duplicate reference ranges and matches all 108 reference bytes with zero unmatched candidate bytes. Historical names, table meaning, translation-unit membership, and final link order remain unverified.
