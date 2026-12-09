# Stream object field getter

Status: **raw byte-exact**, 4/4 bytes. The class, method, and field names are descriptive; no historical ownership is claimed.

`StreamFieldObject::GetFieldC` at `0x000175620` returns the object dword at `+0x0c`. Entry evidence is an embedded pointer to the function at file offset `0x00192b78`, within the `.rdata` vtable-like region.

The reconstruction is [`stream_field_getter.c`](../src/reconstructed/stream_field_getter.c), ordinary C++ with no assembly. The natural member-function implementation reproduces the exact `mov`/`ret` pair.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](stream-field-getter-byteexact-report.json) has zero unmatched bytes.
