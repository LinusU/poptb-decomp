# Tiny virtual result stubs

Status: **raw byte-exact**, 28/28 bytes across thirteen entries. Names are descriptive; no historical ownership is claimed.

Ten entries are single-byte empty virtual operations and three entries are six-byte `return 1` virtual operations. Every entry has embedded entry evidence in `.rdata`; the empty operation at `0x0014e2a0` is embedded at both `.rdata` RVA `0x00193174` and `.rdata` RVA `0x00191dac`.

The reconstruction is [`tiny_virtual_result_stubs.c`](../src/reconstructed/tiny_virtual_result_stubs.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](tiny-virtual-result-stubs-byteexact-report.json) has zero unmatched bytes. Historical names, exact class ownership, translation-unit membership, and final link order remain unverified.
