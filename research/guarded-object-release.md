# Guarded indirect object release

Status: **raw byte-exact**, 48/48 bytes across two duplicate implementations. Names are descriptive; no historical object or release-function ownership is claimed.

Both functions receive an object pointer in `ecx`, load the nested object pointer at offset zero, invoke the global stdcall function pointer at `0xd0c680` only when that nested pointer is nonzero, then unconditionally null the outer pointer. The unconditional null is visible in the branch displacement: the zero case skips only the push/indirect-call sequence and rejoins at the outer-pointer store.

No direct `call rel32` or embedded entry-pointer references were found for either copy. Both entries are nevertheless strongly delimited as complete functions by surrounding `int3` padding and terminal `ret` instructions, and the two independent copies are byte-for-byte identical. The reconstruction evidence therefore records padding-boundary identity rather than caller identity.

The reconstruction is [`guarded_object_release.c`](../src/reconstructed/guarded_object_release.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](guarded-object-release-byteexact-report.json) maps the same byte-exact candidate body to both duplicate reference ranges and matches all 48 reference bytes with zero unmatched candidate bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.
