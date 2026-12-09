# Two-field object initializer

Status: **raw byte-exact**, 16/16 bytes. The class and field names are descriptive; no historical ownership is claimed.

`TwoFieldObject::TwoFieldObject` at `0x00012abf0` has one direct caller at `0x000804c6`. It stores constant dword `0x00591b30` at object offset `+0` and constant dword `0x005e0ac8` at offset `+4`, returning the object in `eax` as MSVC constructors do.

The reconstruction is [`two_field_object_initializer.c`](../src/reconstructed/two_field_object_initializer.c), C++ with no assembly. An ordinary constructor naturally reproduces the reference's `mov eax,ecx` and immediate stores. Constant identity and ownership of the two pointed-to objects remain unverified.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The harness constructs the object so the linker retains the constructor. The strict unmasked comparison in [the report](two-field-object-initializer-byteexact-report.json) has zero unmatched bytes.
