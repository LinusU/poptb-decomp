# Indexed and mode operations

Status: **raw byte-exact**, 105/105 bytes across two functions. Names are descriptive; no historical ownership is claimed.

- `GetIndexedObject` at `0x000077e0`, 36 bytes, with 11 direct callers beginning at `0x000075af`. It rejects index zero, looks up the indexed object table at VA `0x00890390`, rejects objects with bit `0x01` at `+0x0c` or a zero byte at `+0x2a`, and otherwise returns the object.
- `SetObjectMode` at `0x00007810`, 69 bytes, with 3 direct callers beginning at `0x0011b302`. Unless the object byte at `+0x2c` is `4`, it sets bit `0x0002` in the word at `+0x9c` once, clears bit `0x0020` in the word at `+0x35`, clears the words at `+0x6c`/`+0x6e`, and then stores either the positive low mode byte or default `0x10` at `+0xa7`.

The reconstruction is [`indexed_mode_operations.c`](../src/reconstructed/indexed_mode_operations.c), ordinary C with no assembly. Initializing the result to zero before the guarded lookup is significant: it reproduces MSVC 4.2's pre-zeroed `eax`, shared failure tail, and use of `ecx` for the table/object pointer. The natural object-mode implementation reproduced the reference exactly on the first probe.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. Harness padding places `indexed_objects` at candidate VA `0x00890390`, making the indexed table memory operand byte-exact. The linked map places the candidate entries at RVAs `0x00001000` and `0x00001030`. The strict unmasked comparison in [the report](indexed-mode-operations-byteexact-report.json) has zero unmatched bytes. Historical names, complete object layouts, translation-unit membership, and final link order remain unverified.
