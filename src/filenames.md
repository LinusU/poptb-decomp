# Source by filename lead

The [PS1 string survey](../research/ps1-crosscheck.md) records the prototype addresses and the PC evidence for each name. The three files in `provisional/` group PC implementations by these leads. All other source paths retain descriptive names. The [build layout](../config/gog-1.02-d3d/layout.csv) orders the full set of mapped code contributions by PC RVA.

The table below each lead links to reconstructed callees. A call establishes a relationship, without establishing shared file ownership. Each row gives the first direct call to that callee within the indicated PC search interval. These intervals run to the next export entry and are search limits only. Addresses are PC RVAs.

| Filename lead | PC entry or search lead |
|---|---|
| [IO.cpp](provisional/IO.cpp) | Four-player loop at `0x0003e890`. The prototype names the single-packet handler corresponding to `0x0003e8e0`. That handler remains open. |
| [LEVEL.cpp](provisional/LEVEL.cpp) | `LEVLSPC2.DAT` and `OBJECTIV.DAT` loaders at `0x00086350` and `0x00086450` |
| [WSEARCH.cpp](provisional/WSEARCH.cpp) | `data/MWSEARCH.DAT` loader at `0x0009a5f0` |
| BUILDING.cpp | Building update at `0x00003280` |
| VEHICLES.cpp | Vehicle update at `0x00063780` |
| SCENERY.cpp | Scenery update at `0x000a6480` |
| PEOPLE.cpp | Person update at `0x000d32b0` |
| MOVE.cpp | Movement update at `0x000e6d00` |
| THINGS.cpp | Type dispatcher at `0x000ed700` |
| CMDBUILD.cpp, COMMANDS.cpp | Building commands and order handling still need PC anchors |
| CPSEARCH.cpp, FIGHT2.cpp, UTILS.cpp | No established PC mapping |

## BUILDING.cpp

| Search start | Call | Callee | Source |
|---|---|---|---|
| `0x00003280` | `0x00003486` | `0x000f0f60` | [IncrementWrappingByte](reconstructed/small_byte_operations.c) |

## IO.cpp

| Search start | Call | Callee | Source |
|---|---|---|---|
| `0x0003e8e0` | `0x0003e9b1` | `0x0007aaa0` | [Clear8922FlagsAndTwoWords](reconstructed/global_word_initializers.c) |
| `0x0003e8e0` | `0x0003ec10` | `0x000d4840` | [SetLinkedFlags](reconstructed/linked_flag_set.cpp) |
| `0x0003e8e0` | `0x0003ec25` | `0x00015990` | [EmptyLeaf00015990](reconstructed/simple_leaf_stubs.c) |
| `0x0003e8e0` | `0x0003ed8d` | `0x0002b930` | [EmptyLeaf0002B930](reconstructed/simple_leaf_stubs.c) |
| `0x0003e8e0` | `0x0003eec5` | `0x0001c9b0` | [ConfigureModeFlags](reconstructed/mode_flags_configure.cpp) |
| `0x0003e8e0` | `0x0003efc2` | `0x000e3430` | [ObjectFlagPredicate](reconstructed/memory_leaf_operations.c) |
| `0x0003e8e0` | `0x0003f0d4` | `0x00042480` | [UpdateSelectedWord](reconstructed/mode_updates.cpp) |
| `0x0003e8e0` | `0x0003f21f` | `0x0001a4f0` | [AddObjectField](reconstructed/object_field_accumulate.c) |
| `0x0003e8e0` | `0x0003f2f7` | `0x000e9b40` | [ResetObjectMode](reconstructed/object_mode_reset.c) |
| `0x0003e8e0` | `0x0003f4b8` | `0x000c2c40` | [SetAlternateGroupBit](reconstructed/alternate_group_operations.c) |
| `0x0003e8e0` | `0x0003f513` | `0x00008e30` | [BitSetStride70000408e30](reconstructed/global_memory_operations.c) |
| `0x0003e8e0` | `0x0003f9bf` | `0x000077e0` | [GetIndexedObject](reconstructed/indexed_mode_operations.c) |
| `0x0003e8e0` | `0x0003fbdf` | `0x000de7f0` | [TypeFiveSetMode](reconstructed/type_five_accessors.c) |
| `0x0003e8e0` | `0x0003fc96` | `0x000c2b40` | [BitMask70000c2b40](reconstructed/global_memory_operations.c) |
| `0x0003e8e0` | `0x0003fd4b` | `0x000c2b60` | [UpdateClampedLowNibble](reconstructed/clamped_nibble_update.cpp) |
| `0x0003e8e0` | `0x0003fd55` | `0x000c2a50` | [DecrementHighNibble](reconstructed/high_nibble_decrement.cpp) |
| `0x0003e8e0` | `0x000404ae` | `0x000c2be0` | [ClearGroupBit](reconstructed/group_bit_operations.c) |
| `0x0003e8e0` | `0x000404c7` | `0x000c2c10` | [SetGroupBit](reconstructed/group_bit_operations.c) |
| `0x0003e8e0` | `0x000412f7` | `0x000c2ba0` | [IsGroupBitClear](reconstructed/group_bit_operations.c) |
| `0x0003e8e0` | `0x00041921` | `0x0000bce0` | [TraverseIndexedNodes](reconstructed/indexed_node_traverse.cpp) |
| `0x0003e8e0` | `0x00042235` | `0x000194f0` | [ClearFlags0004194f0](reconstructed/global_memory_operations.c) |

## VEHICLES.cpp

| Search start | Call | Callee | Source |
|---|---|---|---|
| `0x00063780` | `0x0006397d` | `0x0010b6f0` | [InitializeObject76Fields](reconstructed/object76_initializer.c) |
| `0x00063780` | `0x00063b0d` | `0x000077e0` | [GetIndexedObject](reconstructed/indexed_mode_operations.c) |

## LEVEL.cpp

| Search start | Call | Callee | Source |
|---|---|---|---|
| `0x00086350` | `0x000863d4` | `0x00100040` | [CopyStringBytes](reconstructed/object_string_leaf_operations.c) |
| `0x00086350` | `0x0008643c` | `0x001009e0` | [Op1009e0](reconstructed/shutdown_operations.cpp) |
| `0x00086450` | `0x000864d4` | `0x00100040` | [CopyStringBytes](reconstructed/object_string_leaf_operations.c) |
| `0x00086450` | `0x0008653c` | `0x001009e0` | [Op1009e0](reconstructed/shutdown_operations.cpp) |

## PEOPLE.cpp

| Search start | Call | Callee | Source |
|---|---|---|---|
| `0x000d32b0` | `0x000d3450` | `0x00005050` | [SelectEntry5050](reconstructed/bitfield_table_selection.cpp) |
| `0x000d32b0` | `0x000d349c` | `0x00002e30` | [LookupTypeByte](reconstructed/type_byte_lookup.c) |
| `0x000d32b0` | `0x000d34dc` | `0x000e9d80` | [OpE9D80](reconstructed/two_stage_update_operation.cpp) |
| `0x000d32b0` | `0x000d35e0` | `0x00004c50` | [PackHighBytePair](reconstructed/packed_high_byte_pair.c) |
| `0x000d32b0` | `0x000d3664` | `0x000d3dd0` | [MatchWordPairHighBits](reconstructed/word_pair_match.cpp) |
| `0x000d32b0` | `0x000d3791` | `0x000e96f0` | [ResetTwoObjectWords](reconstructed/small_field_operations.c) |
| `0x000d32b0` | `0x000d379a` | `0x000e96d0` | [ClampWordNonnegative](reconstructed/word_clamp.c) |
| `0x000d32b0` | `0x000d37e1` | `0x00002e70` | [UpdateMaskedObjectState](reconstructed/masked_object_state_update.c) |
| `0x000d32b0` | `0x000d37ef` | `0x000d3e00` | [ConfigureModeObject](reconstructed/object_mode_initialize.cpp) |
| `0x000d32b0` | `0x000d3937` | `0x000077e0` | [GetIndexedObject](reconstructed/indexed_mode_operations.c) |

## MOVE.cpp

| Search start | Call | Callee | Source |
|---|---|---|---|
| `0x000e6d00` | `0x000e6daa` | `0x00063750` | [Clamp63750](reconstructed/clear_clamp_operations.cpp) |
