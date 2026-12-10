# Sized free-list push operation

Status: **raw byte-exact**, 90/90 bytes at `0x00001b40`. Names are descriptive.

`PushSizedFreeListNode` unlinks a doubly linked node, zeroes its previous pointer, and pushes it onto one of two size-class free-list heads. Nodes with word size `+0x24` below `0x280` use head `0x00890320`; larger nodes use head `0x0089031c`. The source list head appears to be `0x00890328`. A direct-call scan found one caller at `0x000ec96d`.

The reconstruction is [`free_list_push_sized.cpp`](../src/reconstructed/free_list_push_sized.cpp), ordinary C++ with no assembly. Writing the size test as `size >= 0x280` reproduces the reference's branch direction and large-node fallthrough layout. The extern image-data array reproduces direct absolute memory addressing. The strict unmasked comparison in [the report](free-list-push-sized-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](free-list-push-sized-ranges.json). Historical naming, allocator ownership, translation-unit membership, and final link order remain unverified.
