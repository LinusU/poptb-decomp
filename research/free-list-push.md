# Free-list push operation

Status: **raw byte-exact**, 67/67 bytes at `0x00001ba0`. Names are descriptive.

`PushFreeListNode` unlinks a doubly linked node, zeroes its previous pointer, and pushes it onto the free-list head at `0x00890328`. The original list head appears to be `0x00890324`. A direct-call scan found **14 callers**, beginning at `0x000ef1b2`.

The reconstruction is [`free_list_push.cpp`](../src/reconstructed/free_list_push.cpp), ordinary C++ with no assembly. Performing the unlink before introducing the `next` field alias reproduces MSVC 4.2's exact load/`lea` scheduling and register allocation. The extern image-data array reproduces direct absolute memory addressing. The strict unmasked comparison in [the report](free-list-push-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](free-list-push-ranges.json). Historical naming, list ownership, translation-unit membership, and final link order remain unverified.
