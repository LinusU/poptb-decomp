# Offset object release thunks

Status: **raw byte-exact**, 22/22 bytes across two duplicate implementations. Names are descriptive; no historical object ownership is claimed.

Each function receives an object pointer in `ecx`, adds `0x0c`, passes the adjusted pointer to the global stdcall function pointer at `0xd0c6b8`, and returns. Direct `call rel32` evidence supports both entries: `0x0014e290` is called at `0x0012e22a`, and `0x001561c0` is called at `0x0014e47a`.

The reconstruction is [`offset_object_release.c`](../src/reconstructed/offset_object_release.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](offset-object-release-byteexact-report.json) maps the same byte-exact candidate body to both duplicate reference ranges and matches all 22 reference bytes with zero unmatched candidate bytes. Historical names, object semantics, translation-unit membership, and final link order remain unverified.
