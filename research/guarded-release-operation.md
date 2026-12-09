# Guarded release operation

Status: **raw byte-exact**, 18/18 bytes. The names are descriptive; no historical ownership is claimed.

`ReleaseIfNonNull` at `0x00151420` is a one-argument cdecl guard. If the argument is nonzero it forwards the same pointer to the downstream routine at `0x0015bdd0`, removes the outgoing argument, and returns; a null argument returns directly. A direct-call scan found five callers, beginning at RVA `0x00146ff1`.

The reconstruction is [`guarded_release_operation.c`](../src/reconstructed/guarded_release_operation.c), ordinary C with no assembly. Harness-only padding places the downstream stub exactly `0xa9b0` bytes after the wrapper, reproducing the reference call displacement; the padding and empty downstream stub are layout scaffolding, not reconstructed logic.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](guarded-release-operation-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](guarded-release-operation-ranges.json). Historical names, downstream semantics, translation-unit membership, and final link order remain unverified.
