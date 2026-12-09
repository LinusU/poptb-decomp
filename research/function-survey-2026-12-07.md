# Function survey — 2026-12-07

This pass targeted previously unclaimed small and medium functions in the pinned GOG 1.02 Direct3D image. All exact results below are **raw byte comparisons** over the stated function intervals, not normalized matches and not whole-executable identity.

Reference SHA-256: `815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd`.

Toolchain: pinned MSVC 4.2 (`CL.EXE` 10.20.6166, `LINK.EXE` 4.20.6164), `/O2 /MT`, Wibo 1.2.0. Candidates were linked without the CRT; a tiny harness retained each function. Every candidate function was placed at RVA `0x00001000` and mapped explicitly.

## Raw byte-exact reconstructions

Three hundred ninety-four functions totaling **8,625 reference bytes** are reconstructed in `src/reconstructed/`. Descriptive names remain provisional, and `splits.csv` is unchanged because historical translation-unit boundaries are not established.

| Reference RVA | Function | Bytes | Source | Raw report |
|---|---|---:|---|---|
| `0x00002e20` | `ConstantTruePredicate` | 3 | [source](../src/reconstructed/constant_true_predicate.c) | [report](constant-true-predicate-byteexact-report.json) |
| `0x00005090` | `AdvanceCellPair` | 35 | [source](../src/reconstructed/advance_cell_pair.c) | [report](advance-cell-pair-byteexact-report.json) |
| `0x00008d00` | `SetObjectByteAf` | 20 | [source](../src/reconstructed/object_byte_af.c) | [report](object-byte-af-byteexact-report.json) |
| `0x0000cbd0` | `SetClearWordFlags` | 25 | [source](../src/reconstructed/word_flag_update.c) | [report](word-flag-update-byteexact-report.json) |
| `0x00062730` | `FindInactiveObjectItem` | 29 | [source](../src/reconstructed/inactive_object_item.c) | [report](inactive-object-item-byteexact-report.json) |
| `0x00062750` | `CountActiveObjectItems` | 27 | [source](../src/reconstructed/active_object_item_count.c) | [report](active-object-item-count-byteexact-report.json) |
| `0x00062770` | `ClearObjectFlags` | 20 | [source](../src/reconstructed/clear_object_flags.c) | [report](clear-object-flags-byteexact-report.json) |
| `0x000ba5b0` | `SetObjectByteA0` | 20 | [source](../src/reconstructed/object_byte_a0.c) | [report](object-byte-a0-byteexact-report.json) |
| `0x0017bb20` | `CountLowZeroBits` | 16 | [source](../src/reconstructed/low_zero_bit_count.c) | [report](low-zero-bit-count-byteexact-report.json) |
| `0x00177310` | `DecrementObjectCounter` | 18 | [source](../src/reconstructed/object_counter_decrement.c) | [report](object-counter-decrement-byteexact-report.json) |
| `0x0011ff40` | `ClearObjectFlagAndDecrementByte` | 24 | [source](../src/reconstructed/object_flag_byte_decrement.c) | [report](object-flag-byte-decrement-byteexact-report.json) |
| `0x0014bea0` | `UpdateObjectThreshold` | 25 | [source](../src/reconstructed/object_threshold_update.c) | [report](object-threshold-update-byteexact-report.json) |
| `0x0015b680` | `WideStringLength` | 24 | [source](../src/reconstructed/wide_string_length.c) | [report](wide-string-length-byteexact-report.json) |
| `0x001588c0` | `SetGuardedObjectFlagValue` | 27 | [source](../src/reconstructed/object_guarded_flag_value.c) | [report](object-guarded-flag-value-byteexact-report.json) |
| `0x00102060` | `StoreObjectWordScanCount` | 28 | [source](../src/reconstructed/object_word_scan_count.c) | [report](object-word-scan-count-byteexact-report.json) |
| `0x00166f70` | `CopyThreeWords` | 29 | [source](../src/reconstructed/three_word_copy.c) | [report](three-word-copy-byteexact-report.json) |
| `0x00087e10` | `ResetObjectLink` | 31 | [source](../src/reconstructed/object_link_reset.c) | [report](object-link-reset-byteexact-report.json) |
| `0x00150120` | `ReverseBits` | 33 | [source](../src/reconstructed/bit_reversal.c) | [report](bit-reversal-byteexact-report.json) |
| `0x00158b50` | `SetGuardedObjectValues` | 35 | [source](../src/reconstructed/object_guarded_values.c) | [report](object-guarded-values-byteexact-report.json) |
| `0x00061d40` | `CircularByteDistance` | 35 | [source](../src/reconstructed/circular_byte_distance.c) | [report](circular-byte-distance-byteexact-report.json) |
| `0x000f5f40` | `FindObjectListFlag` | 34 | [source](../src/reconstructed/object_list_flag_scan.c) | [report](object-list-flag-scan-byteexact-report.json) |
| `0x000f5240` | `FindObjectListByte` | 45 | [source](../src/reconstructed/object_list_byte_search.c) | [report](object-list-byte-search-byteexact-report.json) |
| `0x000f9df0` | `GetObjectDword24` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x00122400` | `GetObjectDword62c` | 7 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x00122410` | `GetObjectDword1214` | 7 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x00156120` | `GetObjectDword18` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x00159ea0` | `GetObjectDword10` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x0015a0d0` | `GetObjectDword10Duplicate` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x0015a360` | `GetObjectDword14` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x0015a370` | `GetObjectDword10SecondDuplicate` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x0016f3f0` | `GetObjectDwordC` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x0016fa60` | `GetObjectDword8` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x00173c70` | `GetObjectDword14Duplicate` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x00175620` | `GetObjectDwordCDuplicate` | 4 | [source](../src/reconstructed/tiny_object_getters.c) | [report](tiny-object-getters-byteexact-report.json) |
| `0x00029150` | `Return36` | 6 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x000527c0` | `Return24` | 6 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x0008b000` | `ReturnZero8` | 5 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x000a9c30` | `ReturnOne` | 6 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x000f9460` | `Return160` | 6 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x00156b60` | `ReturnZero4` | 5 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x0015a280` | `ReturnZero8Duplicate` | 5 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x0016f660` | `ReturnZero4Duplicate` | 5 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x00174320` | `ReturnZero16` | 5 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x00174520` | `ReturnZero4SecondDuplicate` | 5 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x00177dd0` | `ReturnZero8SecondDuplicate` | 5 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x00177de0` | `ReturnZero4ThirdDuplicate` | 5 | [source](../src/reconstructed/scalar_constant_stubs.c) | [report](scalar-constant-stubs-byteexact-report.json) |
| `0x0015a0c0` | `GetObjectField18Minus14` | 7 | [source](../src/reconstructed/small_ecx_object_operations.c) | [report](small-ecx-object-operations-byteexact-report.json) |
| `0x0016ef90` | `GetIndexedTableBit1` | 22 | [source](../src/reconstructed/small_ecx_object_operations.c) | [report](small-ecx-object-operations-byteexact-report.json) |
| `0x001735c0` | `ZeroObjectDword11c4` | 11 | [source](../src/reconstructed/small_ecx_object_operations.c) | [report](small-ecx-object-operations-byteexact-report.json) |
| `0x001743d0` | `StoreValueAndReturnZero` | 11 | [source](../src/reconstructed/small_ecx_object_operations.c) | [report](small-ecx-object-operations-byteexact-report.json) |
| `0x00176aa0` | `SetObjectByte782c` | 8 | [source](../src/reconstructed/small_ecx_object_operations.c) | [report](small-ecx-object-operations-byteexact-report.json) |
| `0x000f9360` | `SetFlagWhenObjectFieldsNonzero` | 21 | [source](../src/reconstructed/conditional_object_calculations.c) | [report](conditional-object-calculations-byteexact-report.json) |
| `0x0014d0f0` | `GetAlignedObjectWord` | 24 | [source](../src/reconstructed/conditional_object_calculations.c) | [report](conditional-object-calculations-byteexact-report.json) |
| `0x001279d0` | `CopyIndexedWordPair` | 39 | [source](../src/reconstructed/indexed_word_pair_copy.c) | [report](indexed-word-pair-copies-byteexact-report.json) |
| `0x00116b80` | `CopyIndexedWordPairDuplicate` | 39 | [source](../src/reconstructed/indexed_word_pair_copy_duplicate.c) | [report](indexed-word-pair-copies-byteexact-report.json) |
| `0x00127a30` | `CopyIndexedWordPairSecondDuplicate` | 39 | [source](../src/reconstructed/indexed_word_pair_copy_second_duplicate.c) | [report](indexed-word-pair-copies-byteexact-report.json) |
| `0x000296b0` | `CopyIndexedRecordWords` | 50 | [source](../src/reconstructed/indexed_record_word_pair.c) | [report](indexed-record-word-pair-byteexact-report.json) |
| `0x00178860` | `ConsumeBits` | 60 | [source](../src/reconstructed/bitstream_consume.c) | [report](bitstream-consume-byteexact-report.json) |
| `0x001784f0` | `DoublyLinkedListNode::Insert` | 30 | [source](../src/reconstructed/list_node_insert.c) | [report](list-node-insert-byteexact-report.json) |
| `0x00178510` | `DoublyLinkedListNode::Replace` | 30 | [source](../src/reconstructed/list_link_replace.c) | [report](list-link-replace-byteexact-report.json) |
| `0x00178550` | `DoublyLinkedListNode::ForwardVirtualSlot12` | 25 | [source](../src/reconstructed/list_virtual_forward12.c) | [report](list-virtual-forward12-byteexact-report.json) |
| `0x001785a0` | `DoublyLinkedListNode::ForwardVirtualSlot13` | 13 | [source](../src/reconstructed/list_virtual_forward13.c) | [report](list-virtual-forward13-byteexact-report.json) |
| `0x001785e0` | `DoublyLinkedListNode::ForwardVirtualSlot7` | 17 | [source](../src/reconstructed/list_virtual_forward7.c) | [report](list-virtual-forward7-byteexact-report.json) |
| `0x001785b0` | `DoublyLinkedListNode::ForwardVirtualSlot10` | 32 | [source](../src/reconstructed/list_virtual_forward10.c) | [report](list-virtual-forward10-byteexact-report.json) |
| `0x00178600` | `DoublyLinkedListNode::FindByKey` | 35 | [source](../src/reconstructed/list_key_search.c) | [report](list-key-search-byteexact-report.json) |
| `0x00178530` | `DoublyLinkedListNode::SetPreviousLink` | 10 | [source](../src/reconstructed/list_previous_setter.c) | [report](list-previous-setter-byteexact-report.json) |
| `0x00178540` | `DoublyLinkedListNode::SetNextLink` | 10 | [source](../src/reconstructed/list_next_setter.c) | [report](list-next-setter-byteexact-report.json) |
| `0x00178680` | `DoublyLinkedListNode::VirtualConstantSlot8` | 8 | [source](../src/reconstructed/list_virtual_constant8.c) | [report](list-virtual-constant8-byteexact-report.json) |
| `0x00176960` | `DoublyLinkedListNode::SetKey` | 10 | [source](../src/reconstructed/object_key_setter.c) | [report](object-key-setter-byteexact-report.json) |
| `0x00176950` | `DoublyLinkedListNode::VirtualEmptySlot9` | 1 | [source](../src/reconstructed/list_virtual_empty9.c) | [report](list-virtual-empty9-byteexact-report.json) |
| `0x0000bae0` | `SetObjectFlagBit` | 12 | [source](../src/reconstructed/object_flag_bit_setter.c) | [report](object-flag-bit-setter-byteexact-report.json) |
| `0x0000bac0` | `TestObjectFlagBit` | 17 | [source](../src/reconstructed/object_flag_bit_predicate.c) | [report](object-flag-bit-predicate-byteexact-report.json) |
| `0x00001ac0` | `AddStridedWordVector` | 31 | [source](../src/reconstructed/strided_word_vector_add.c) | [report](strided-word-vector-add-byteexact-report.json) |
| `0x0000cc10` | `TestObjectTwoBits` | 27 | [source](../src/reconstructed/object_two_bit_predicate.c) | [report](object-two-bit-predicate-byteexact-report.json) |
| `0x0000cbf0` | `ClearObjectFlagConditionally` | 23 | [source](../src/reconstructed/object_conditional_flag_clear.c) | [report](object-conditional-flag-clear-byteexact-report.json) |
| `0x0000cb90` | `SetObjectByteAndFlags` | 32 | [source](../src/reconstructed/object_byte_flag_pair.c) | [report](object-byte-flag-pair-byteexact-report.json) |
| `0x0000cc30` | `WriteObjectFields` | 38 | [source](../src/reconstructed/object_multi_field_write.c) | [report](object-multi-field-write-byteexact-report.json) |
| `0x000043f0` | `GetGuardedObjectWord` | 39 | [source](../src/reconstructed/object_guarded_word_result.c) | [report](object-guarded-word-result-byteexact-report.json) |
| `0x00001ae0` | `UpdateObjectWord` | 48 | [source](../src/reconstructed/object_conditional_word_update.c) | [report](object-conditional-word-update-byteexact-report.json) |
| `0x00004c50` | `PackHighBytePair` | 44 | [source](../src/reconstructed/packed_high_byte_pair.c) | [report](packed-high-byte-pair-byteexact-report.json) |
| `0x0000fdd0` | `ResetObjectState` | 12 | [source](../src/reconstructed/object_state_reset.c) | [report](object-state-reset-byteexact-report.json) |
| `0x00059e60` | `InvertRangeIndex` | 10 | [source](../src/reconstructed/inverted_range_index.c) | [report](inverted-range-index-byteexact-report.json) |
| `0x0001a4f0` | `AddObjectField` | 15 | [source](../src/reconstructed/object_field_accumulate.c) | [report](object-field-accumulate-byteexact-report.json) |
| `0x0007c6d0` | `ZeroedObject16::ZeroedObject16` | 16 | [source](../src/reconstructed/object16_initializer.c) | [report](object16-initializer-byteexact-report.json) |
| `0x00087360` | `ZeroedObjectFiveFields::ZeroedObjectFiveFields` | 20 | [source](../src/reconstructed/object_five_field_initializer.c) | [report](object-five-field-initializer-byteexact-report.json) |
| `0x0002d130` | `ObjectWithField38::SetField38` | 10 | [source](../src/reconstructed/object_field38_setter.c) | [report](object-field38-setter-byteexact-report.json) |
| `0x0002d140` | `ObjectWithFieldPair::SetFieldPair` | 17 | [source](../src/reconstructed/object_field_pair_setter.c) | [report](object-field-pair-setter-byteexact-report.json) |
| `0x0002d160` | `ObjectWithHighFieldPair::SetHighFieldPair` | 23 | [source](../src/reconstructed/object_high_field_pair_setter.c) | [report](object-high-field-pair-setter-byteexact-report.json) |
| `0x00060890` | `ObjectWithStateFields::InitializeState` | 15 | [source](../src/reconstructed/object_state_initializer.c) | [report](object-state-initializer-byteexact-report.json) |
| `0x0002d040` | `ObjectWithCopyFields::CopyFields` | 21 | [source](../src/reconstructed/object_field_copy.c) | [report](object-field-copy-byteexact-report.json) |
| `0x00025290` | `ObjectWithWordVector::WriteWordVector` | 38 | [source](../src/reconstructed/object_word_vector_write.c) | [report](object-word-vector-write-byteexact-report.json) |
| `0x00177600` | `ObjectWithLimitField::SetLimit` | 10 | [source](../src/reconstructed/object_limit_setter.c) | [report](object-limit-setter-byteexact-report.json) |
| `0x00177610` | `ObjectWithRegionFields::GetField38` | 4 | [source](../src/reconstructed/object_region_accessors.c) | [report](object-region-accessors-byteexact-report.json) |
| `0x00177620` | `ObjectWithRegionFields::GetField34` | 4 | [source](../src/reconstructed/object_region_accessors.c) | [report](object-region-accessors-byteexact-report.json) |
| `0x00177630` | `ObjectWithRegionFields::GetField3c` | 4 | [source](../src/reconstructed/object_region_accessors.c) | [report](object-region-accessors-byteexact-report.json) |
| `0x00177640` | `ObjectWithRegionFields::GetField40` | 5 | [source](../src/reconstructed/object_region_accessors.c) | [report](object-region-accessors-byteexact-report.json) |
| `0x00177650` | `ObjectWithRegionFields::GetField42` | 4 | [source](../src/reconstructed/object_region_accessors.c) | [report](object-region-accessors-byteexact-report.json) |
| `0x00177660` | `ObjectWithRegionFields::GetField43` | 4 | [source](../src/reconstructed/object_region_accessors.c) | [report](object-region-accessors-byteexact-report.json) |
| `0x00177670` | `ObjectWithRegionFields::SetField04` | 10 | [source](../src/reconstructed/object_region_accessors.c) | [report](object-region-accessors-byteexact-report.json) |
| `0x001776d0` | `BufferedCopyObject::CopyFromBuffer` | 73 | [source](../src/reconstructed/buffered_object_copy.c) | [report](buffered-object-copy-byteexact-report.json) |
| `0x00035c10` | `UpdateListFlagBits` | 41 | [source](../src/reconstructed/list_flag_update.c) | [report](list-flag-update-byteexact-report.json) |
| `0x00001000` | `CircularWordDelta` | 53 | [source](../src/reconstructed/circular_word_delta.c) | [report](circular-word-delta-byteexact-report.json) |
| `0x00168ab0` | `NormalizeDigitString` | 67 | [source](../src/reconstructed/digit_string_normalization.c) | [report](digit-string-normalization-byteexact-report.json) |
| `0x00168d40` | `NormalizeDigitStringDuplicate` | 67 | [source](../src/reconstructed/digit_string_normalization.c) | [report](digit-string-normalization-byteexact-report.json) |
| `0x0009a670` | `ExpandSignedBytesToWords` | 30 | [source](../src/reconstructed/signed_byte_word_expansion.c) | [report](signed-byte-word-expansion-byteexact-report.json) |
| `0x00158800` | `CopyGuardedTenBytes` | 47 | [source](../src/reconstructed/guarded_object_copies.c) | [report](guarded-object-copies-byteexact-report.json) |
| `0x00158d80` | `CopyGuardedEightBytes` | 42 | [source](../src/reconstructed/guarded_object_copies.c) | [report](guarded-object-copies-byteexact-report.json) |
| `0x001627c0` | `AdjustPointer` | 33 | [source](../src/reconstructed/adjust_pointer.c) | [report](adjust-pointer-byteexact-report.json) |
| `0x0012d680` | `ObjectWithValueFields::GetField0c` | 4 | [source](../src/reconstructed/object_value_accessors.c) | [report](object-value-accessors-byteexact-report.json) |
| `0x0012d690` | `ObjectWithValueFields::SetField10` | 10 | [source](../src/reconstructed/object_value_accessors.c) | [report](object-value-accessors-byteexact-report.json) |
| `0x0012d6a0` | `ObjectWithValueFields::GetField10` | 4 | [source](../src/reconstructed/object_value_accessors.c) | [report](object-value-accessors-byteexact-report.json) |
| `0x0012d6b0` | `ObjectWithValueFields::GetField14` | 4 | [source](../src/reconstructed/object_value_accessors.c) | [report](object-value-accessors-byteexact-report.json) |
| `0x0016f220` | `ObjectWithFlagMethods::GetField04` | 4 | [source](../src/reconstructed/object_flag_methods.c) | [report](object-flag-methods-byteexact-report.json) |
| `0x0016f230` | `ObjectWithFlagMethods::SetFlagBits` | 10 | [source](../src/reconstructed/object_flag_methods.c) | [report](object-flag-methods-byteexact-report.json) |
| `0x0016f240` | `ObjectWithFlagMethods::ClearFlagBits` | 12 | [source](../src/reconstructed/object_flag_methods.c) | [report](object-flag-methods-byteexact-report.json) |
| `0x0016f250` | `ObjectWithFlagMethods::NegativeResultTwoArguments` | 8 | [source](../src/reconstructed/object_flag_methods.c) | [report](object-flag-methods-byteexact-report.json) |
| `0x0016f260` | `ObjectWithFlagMethods::NegativeResultOneArgument` | 8 | [source](../src/reconstructed/object_flag_methods.c) | [report](object-flag-methods-byteexact-report.json) |
| `0x0016f270` | `ObjectWithFlagMethods::NegativeResultTwoArgumentsAgain` | 8 | [source](../src/reconstructed/object_flag_methods.c) | [report](object-flag-methods-byteexact-report.json) |
| `0x0016f280` | `ObjectWithFlagMethods::ZeroResult` | 3 | [source](../src/reconstructed/object_flag_methods.c) | [report](object-flag-methods-byteexact-report.json) |
| `0x000e9b40` | `ResetObjectMode` | 44 | [source](../src/reconstructed/object_mode_reset.c) | [report](object-mode-reset-byteexact-report.json) |
| `0x000e9b70` | `CircularWordDistance` | 33 | [source](../src/reconstructed/circular_word_distance.c) | [report](circular-word-distance-byteexact-report.json) |
| `0x000e9ba0` | `CircularWordDirection` | 63 | [source](../src/reconstructed/circular_word_direction.c) | [report](circular-word-direction-byteexact-report.json) |
| `0x00060880` | `ObjectWithCounter08::IncrementCounter08` | 8 | [source](../src/reconstructed/object_counter_increment.c) | [report](object-counter-increment-byteexact-report.json) |
| `0x0002d380` | `ObjectWithField4c::ResetField4c` | 8 | [source](../src/reconstructed/object_field4c_reset.c) | [report](object-field4c-reset-byteexact-report.json) |
| `0x00159cf0` | `ObjectWithField10::GetField10` | 4 | [source](../src/reconstructed/object_field10_getter.c) | [report](object-field10-getter-byteexact-report.json) |
| `0x0014bee0` | `InvertGuardedBytes` | 43 | [source](../src/reconstructed/guarded_byte_invert.c) | [report](guarded-byte-invert-byteexact-report.json) |
| `0x0014bf10` | `SwapGuardedBytePairs` | 59 | [source](../src/reconstructed/guarded_byte_pair_swap.c) | [report](guarded-byte-pair-swap-byteexact-report.json) |
| `0x001775e0` | `SetField34` | 10 | [source](../src/reconstructed/object_field_pair_setters.c) | [report](object-field-pair-setters-byteexact-report.json) |
| `0x001775f0` | `SetField38` | 10 | [source](../src/reconstructed/object_field_pair_setters.c) | [report](object-field-pair-setters-byteexact-report.json) |
| `0x00158990` | `WriteGuardedMode64` | 44 | [source](../src/reconstructed/guarded_mode_writes.c) | [report](guarded-mode-writes-byteexact-report.json) |
| `0x00158b20` | `WriteGuardedMode70` | 44 | [source](../src/reconstructed/guarded_mode_writes.c) | [report](guarded-mode-writes-byteexact-report.json) |
| `0x0016e0f0` | `RectangleObject::CopyRectangle` | 41 | [source](../src/reconstructed/object_rectangle_copy.c) | [report](object-rectangle-copy-byteexact-report.json) |
| `0x0016e120` | `InitializableObject::InitializeState` | 23 | [source](../src/reconstructed/object_state_initialize.c) | [report](object-state-initialize-byteexact-report.json) |
| `0x00171240` | `VirtualStubObject::Method240` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171250` | `VirtualStubObject::Method250` | 1 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171260` | `VirtualStubObject::Method260` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171270` | `VirtualStubObject::Method270` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171280` | `VirtualStubObject::Method280` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171290` | `VirtualStubObject::Method290` | 3 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x001712a0` | `VirtualStubObject::Method2a0` | 6 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x001712b0` | `VirtualStubObject::Method2b0` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x001712c0` | `VirtualStubObject::Method2c0` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x001712d0` | `VirtualStubObject::Method2d0` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x001712e0` | `VirtualStubObject::Method2e0` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x001712f0` | `VirtualStubObject::Method2f0` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171300` | `VirtualStubObject::Method300` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171310` | `VirtualStubObject::Method310` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171320` | `VirtualStubObject::Method320` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171330` | `VirtualStubObject::Method330` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00171340` | `VirtualStubObject::Method340` | 8 | [source](../src/reconstructed/object_virtual_stubs.c) | [report](object-virtual-stubs-byteexact-report.json) |
| `0x00159e20` | `ResettableObject::ResetField10` | 8 | [source](../src/reconstructed/object_field_resets.c) | [report](object-field-resets-byteexact-report.json) |
| `0x00176f60` | `ResettableObject::ResetField30` | 8 | [source](../src/reconstructed/object_field_resets.c) | [report](object-field-resets-byteexact-report.json) |
| `0x00177720` | `ResettableObject::ResetField38` | 8 | [source](../src/reconstructed/object_field_resets.c) | [report](object-field-resets-byteexact-report.json) |
| `0x001470f0` | `GetObjectField5c` | 8 | [source](../src/reconstructed/small_value_accessors.c) | [report](small-value-accessors-byteexact-report.json) |
| `0x0014dcb0` | `WordValueObject::GetWord17e` | 10 | [source](../src/reconstructed/small_value_accessors.c) | [report](small-value-accessors-byteexact-report.json) |
| `0x00170c90` | `GetArgumentHighBits` | 10 | [source](../src/reconstructed/small_value_accessors.c) | [report](small-value-accessors-byteexact-report.json) |
| `0x00177950` | `GetLowBit` | 10 | [source](../src/reconstructed/low_bit_mask.c) | [report](low-bit-mask-byteexact-report.json) |
| `0x00156b50` | `ConstantResultObject::Method156b50` | 8 | [source](../src/reconstructed/constant_result_stubs.c) | [report](constant-result-stubs-byteexact-report.json) |
| `0x00156b70` | `ConstantResultObject::Method156b70` | 8 | [source](../src/reconstructed/constant_result_stubs.c) | [report](constant-result-stubs-byteexact-report.json) |
| `0x00156b80` | `ConstantResultObject::Method156b80` | 8 | [source](../src/reconstructed/constant_result_stubs.c) | [report](constant-result-stubs-byteexact-report.json) |
| `0x00156fc0` | `ConstantResultObject::Method156fc0` | 8 | [source](../src/reconstructed/constant_result_stubs.c) | [report](constant-result-stubs-byteexact-report.json) |
| `0x0016f170` | `NegativeResultObject::Method16f170` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f180` | `NegativeResultObject::Method16f180` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f1c0` | `NegativeResultObject::Method16f1c0` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f1d0` | `NegativeResultObject::Method16f1d0` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f2c0` | `NegativeResultObject::Method16f2c0` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f2d0` | `NegativeResultObject::Method16f2d0` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f2e0` | `NegativeResultObject::Method16f2e0` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f2f0` | `NegativeResultObject::Method16f2f0` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f300` | `NegativeResultObject::Method16f300` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f310` | `NegativeResultObject::Method16f310` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f320` | `NegativeResultObject::Method16f320` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f330` | `NegativeResultObject::Method16f330` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f340` | `NegativeResultObject::Method16f340` | 8 | [source](../src/reconstructed/negative_result_stubs.c) | [report](negative-result-stubs-byteexact-report.json) |
| `0x0016f160` | `ObjectVtableLeaves::Method16f160` | 11 | [source](../src/reconstructed/object_vtable_leaves.c) | [report](object-vtable-leaves-byteexact-report.json) |
| `0x0016f200` | `ObjectVtableLeaves::Method16f200` | 8 | [source](../src/reconstructed/object_vtable_leaves.c) | [report](object-vtable-leaves-byteexact-report.json) |
| `0x0016f210` | `ObjectVtableLeaves::Method16f210` | 8 | [source](../src/reconstructed/object_vtable_leaves.c) | [report](object-vtable-leaves-byteexact-report.json) |
| `0x0016f290` | `ObjectVtableLeaves::Method16f290` | 8 | [source](../src/reconstructed/object_vtable_leaves.c) | [report](object-vtable-leaves-byteexact-report.json) |
| `0x0016f2a0` | `ObjectVtableLeaves::Method16f2a0` | 3 | [source](../src/reconstructed/object_vtable_leaves.c) | [report](object-vtable-leaves-byteexact-report.json) |
| `0x0016f2b0` | `ObjectVtableLeaves::Method16f2b0` | 3 | [source](../src/reconstructed/object_vtable_leaves.c) | [report](object-vtable-leaves-byteexact-report.json) |
| `0x0016f350` | `ObjectVtableLeaves::Method16f350` | 4 | [source](../src/reconstructed/object_vtable_leaves.c) | [report](object-vtable-leaves-byteexact-report.json) |
| `0x001744e0` | `RemainingNegativeObject::Method1744e0` | 8 | [source](../src/reconstructed/remaining_negative_stubs.c) | [report](remaining-negative-stubs-byteexact-report.json) |
| `0x00174510` | `RemainingNegativeObject::Method174510` | 8 | [source](../src/reconstructed/remaining_negative_stubs.c) | [report](remaining-negative-stubs-byteexact-report.json) |
| `0x00176450` | `RemainingNegativeObject::Method176450` | 8 | [source](../src/reconstructed/remaining_negative_stubs.c) | [report](remaining-negative-stubs-byteexact-report.json) |
| `0x0012d450` | `ConditionalAccessObject::Method12d450` | 8 | [source](../src/reconstructed/object_conditional_accessors.c) | [report](object-conditional-accessors-byteexact-report.json) |
| `0x00174dc0` | `ConditionalAccessObject::Method174dc0` | 14 | [source](../src/reconstructed/object_conditional_accessors.c) | [report](object-conditional-accessors-byteexact-report.json) |
| `0x00175420` | `ConditionalAccessObject::Method175420` | 16 | [source](../src/reconstructed/object_conditional_accessors.c) | [report](object-conditional-accessors-byteexact-report.json) |
| `0x0016e710` | `TripleObject::InitializeTriple` | 25 | [source](../src/reconstructed/object_triple_initializers.c) | [report](object-triple-initializers-byteexact-report.json) |
| `0x0016e780` | `TripleObject::ZeroTriple` | 13 | [source](../src/reconstructed/object_triple_initializers.c) | [report](object-triple-initializers-byteexact-report.json) |
| `0x0016e790` | `TripleObject::InitializeTripleAgain` | 25 | [source](../src/reconstructed/object_triple_initializers.c) | [report](object-triple-initializers-byteexact-report.json) |
| `0x0016cd70` | `FlaggedFieldObject::SetField20` | 15 | [source](../src/reconstructed/flagged_field_setters.c) | [report](flagged-field-setters-byteexact-report.json) |
| `0x0016cd90` | `FlaggedFieldObject::SetField24` | 15 | [source](../src/reconstructed/flagged_field_setters.c) | [report](flagged-field-setters-byteexact-report.json) |
| `0x0016cdb0` | `FlaggedFieldObject::SetField88` | 18 | [source](../src/reconstructed/flagged_field_setters.c) | [report](flagged-field-setters-byteexact-report.json) |
| `0x0016cdd0` | `FlaggedFieldObject::SetField8c` | 18 | [source](../src/reconstructed/flagged_field_setters.c) | [report](flagged-field-setters-byteexact-report.json) |
| `0x0016cdf0` | `FlaggedFieldObject::SetField80` | 15 | [source](../src/reconstructed/flagged_field_setters.c) | [report](flagged-field-setters-byteexact-report.json) |
| `0x0016ccc0` | `AdjacentObject::ReturnThis` | 3 | [source](../src/reconstructed/adjacent_object_methods.c) | [report](adjacent-object-methods-byteexact-report.json) |
| `0x0016ccd0` | `AdjacentObject::InitializeQuad` | 30 | [source](../src/reconstructed/adjacent_object_methods.c) | [report](adjacent-object-methods-byteexact-report.json) |
| `0x0016cd50` | `AdjacentObject::SetField84` | 18 | [source](../src/reconstructed/adjacent_object_methods.c) | [report](adjacent-object-methods-byteexact-report.json) |
| `0x0016ce30` | `AdjacentObject::SetField30` | 12 | [source](../src/reconstructed/adjacent_object_methods.c) | [report](adjacent-object-methods-byteexact-report.json) |
| `0x0016ce40` | `AdjacentObject::SetField00` | 14 | [source](../src/reconstructed/adjacent_object_methods.c) | [report](adjacent-object-methods-byteexact-report.json) |
| `0x0016ce50` | `AdjacentObject::SetField04` | 12 | [source](../src/reconstructed/adjacent_object_methods.c) | [report](adjacent-object-methods-byteexact-report.json) |
| `0x000251c0` | `IndexedItemSource::TakeNextItem` | 24 | [source](../src/reconstructed/indexed_object_accessors.c) | [report](indexed-object-accessors-byteexact-report.json) |
| `0x000251e0` | `IndexedItemSource::TakePreviousItem` | 23 | [source](../src/reconstructed/indexed_object_accessors.c) | [report](indexed-object-accessors-byteexact-report.json) |
| `0x0002a070` | `InitializeDwordGrid` | 38 | [source](../src/reconstructed/indexed_object_accessors.c) | [report](indexed-object-accessors-byteexact-report.json) |
| `0x001485d0` | `SetObjectFlag400` | 12 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x001485e0` | `SetObjectFlag1000` | 12 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x001485f0` | `SetObjectFlag4000` | 12 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x000e96f0` | `ResetTwoObjectWords` | 16 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x000e9700` | `ResetThreeObjectWords` | 19 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x000ff560` | `PairObject::InitializeObjectPair` | 16 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x00109440` | `ResetFieldObject::ResetObjectFields` | 27 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x00129400` | `InitializeFieldObject::InitializeObjectFields` | 22 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x001016f0` | `SetObjectByteAb` | 12 | [source](../src/reconstructed/small_field_operations.c) | [report](small-field-operations-byteexact-report.json) |
| `0x000f2430` | `GetObjectByteAf` | 13 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f2490` | `GetObjectByteA2` | 13 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f24c0` | `SetObjectByteA2` | 15 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f25a0` | `GetObjectDword89d` | 11 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f3af0` | `GetSecondObjectByte27` | 10 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f3b00` | `GetObjectByte7fBit1` | 15 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f3db0` | `SetObjectByte5b2` | 15 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f5270` | `GetObjectFlag20` | 14 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f52b0` | `GetObjectFlag10` | 14 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f52c0` | `ClearObjectFlag10` | 12 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f52d0` | `SetObjectFlag10AndByte5b7` | 22 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f52f0` | `SetObjectByte5b8` | 15 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f6720` | `GetObjectField14Bit1` | 11 | [source](../src/reconstructed/object_accessors.c) | [report](object-accessors-byteexact-report.json) |
| `0x000f20d0` | `GetObjectFlag40000` | 16 | [source](../src/reconstructed/state_accessors.c) | [report](state-accessors-byteexact-report.json) |
| `0x000f2260` | `GetObjectFlag20000` | 16 | [source](../src/reconstructed/state_accessors.c) | [report](state-accessors-byteexact-report.json) |
| `0x000f5d10` | `SetSecondObjectWord42` | 13 | [source](../src/reconstructed/state_accessors.c) | [report](state-accessors-byteexact-report.json) |
| `0x000e4e70` | `Object60::SetObjectField60` | 10 | [source](../src/reconstructed/state_accessors.c) | [report](state-accessors-byteexact-report.json) |
| `0x000a3920` | `ResetObjectWordsAndSetFlag` | 25 | [source](../src/reconstructed/state_accessors.c) | [report](state-accessors-byteexact-report.json) |
| `0x000a3940` | `ResetObjectWords` | 21 | [source](../src/reconstructed/state_accessors.c) | [report](state-accessors-byteexact-report.json) |
| `0x00099ab0` | `GetObjectByte7fBit2` | 15 | [source](../src/reconstructed/state_accessors.c) | [report](state-accessors-byteexact-report.json) |
| `0x001513b0` | `SetObjectTriple40` | 26 | [source](../src/reconstructed/pair_operations.c) | [report](pair-operations-byteexact-report.json) |
| `0x0014e170` | `SetObjectPair` | 18 | [source](../src/reconstructed/pair_operations.c) | [report](pair-operations-byteexact-report.json) |
| `0x0012c230` | `GetObjectWidth` | 10 | [source](../src/reconstructed/pair_operations.c) | [report](pair-operations-byteexact-report.json) |
| `0x0012c240` | `GetObjectHeight` | 11 | [source](../src/reconstructed/pair_operations.c) | [report](pair-operations-byteexact-report.json) |
| `0x0012c2b0` | `CopyObjectPairForward` | 16 | [source](../src/reconstructed/pair_operations.c) | [report](pair-operations-byteexact-report.json) |
| `0x0012dd20` | `PairTarget::CopyPairToObjectField8` | 20 | [source](../src/reconstructed/pair_operations.c) | [report](pair-operations-byteexact-report.json) |
| `0x000f2480` | `GetObjectByteAfDuplicate` | 13 | [source](../src/reconstructed/object_accessors.c) | [report](object-byte-af-duplicate-byteexact-report.json) |
| `0x000f3b10` | `SetObjectByte7fBit1` | 9 | [source](../src/reconstructed/compact_object_operations.c) | [report](compact-object-operations-byteexact-report.json) |
| `0x0010c820` | `SetObjectFlag76Bit1` | 9 | [source](../src/reconstructed/compact_object_operations.c) | [report](compact-object-operations-byteexact-report.json) |
| `0x0010c830` | `SetObjectFlag76Bit2` | 9 | [source](../src/reconstructed/compact_object_operations.c) | [report](compact-object-operations-byteexact-report.json) |
| `0x00109b00` | `Object5c::ResetObjectField5c` | 8 | [source](../src/reconstructed/compact_object_operations.c) | [report](compact-object-operations-byteexact-report.json) |
| `0x000f21e0` | `GetObjectWordA1d` | 14 | [source](../src/reconstructed/compact_object_operations.c) | [report](compact-object-operations-byteexact-report.json) |
| `0x000f20b0` | `GetShiftedIndexedByte53f` | 21 | [source](../src/reconstructed/compact_object_operations.c) | [report](compact-object-operations-byteexact-report.json) |
| `0x000f6020` | `GetConditionalObjectWord` | 29 | [source](../src/reconstructed/compact_object_operations.c) | [report](compact-object-operations-byteexact-report.json) |
| `0x0014de20` | `InitializeLinkTriple` | 19 | [source](../src/reconstructed/link_structure_operations.c) | [report](link-decode-operations-byteexact-report.json) |
| `0x0014de40` | `InsertLinkNode` | 23 | [source](../src/reconstructed/link_structure_operations.c) | [report](link-decode-operations-byteexact-report.json) |
| `0x0014de60` | `ChainContainsLink` | 35 | [source](../src/reconstructed/link_structure_operations.c) | [report](link-decode-operations-byteexact-report.json) |
| `0x0014de90` | `ValidateFirstLink` | 25 | [source](../src/reconstructed/link_structure_operations.c) | [report](link-decode-operations-byteexact-report.json) |
| `0x00151640` | `DecodeBigEndian32Forward` | 40 | [source](../src/reconstructed/endian_decoders.c) | [report](link-decode-operations-byteexact-report.json) |
| `0x00151670` | `DecodeBigEndian32Grouped` | 40 | [source](../src/reconstructed/endian_decoders.c) | [report](link-decode-operations-byteexact-report.json) |
| `0x001516a0` | `DecodeBigEndian16` | 21 | [source](../src/reconstructed/endian_decoders.c) | [report](link-decode-operations-byteexact-report.json) |
| `0x0015a260` | `RangeObject::InitializeObjectRange` | 26 | [source](../src/reconstructed/range_object_initializer.c) | [report](link-decode-operations-byteexact-report.json) |
| `0x0007e2c0` | `ZeroedObject4A::ZeroedObject4A` | 9 | [source](../src/reconstructed/object4_initializers.c) | [report](object4-initializers-byteexact-report.json) |
| `0x001762a0` | `ZeroedObject4B::ZeroedObject4B` | 9 | [source](../src/reconstructed/object4_initializers.c) | [report](object4-initializers-byteexact-report.json) |
| `0x000f20e0` | `SetObjectFlag596_40000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f20f0` | `ClearObjectFlag596_40000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2270` | `SetObjectFlag596_20000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2280` | `ClearObjectFlag596_20000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2a60` | `SetObjectFlag596_2000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2a70` | `ClearObjectFlag596_2000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2a80` | `SetObjectFlag596_4000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2a90` | `ClearObjectFlag596_4000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2aa0` | `SetObjectFlag596_8000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2ab0` | `ClearObjectFlag596_8000` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2e20` | `ClearObjectFlag596_400` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2e30` | `SetObjectFlag596_400` | 15 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x000f2e00` | `TestObjectFlag596_400Clear` | 23 | [source](../src/reconstructed/object_flag596_operations.c) | [report](object-flag596-operations-byteexact-report.json) |
| `0x0015fce0` | `ReadCursorDword` | 15 | [source](../src/reconstructed/cursor_readers.c) | [report](cursor-readers-byteexact-report.json) |
| `0x0015fcf0` | `ReadCursorQword` | 21 | [source](../src/reconstructed/cursor_readers.c) | [report](cursor-readers-byteexact-report.json) |
| `0x0015fd10` | `ReadCursorWord` | 16 | [source](../src/reconstructed/cursor_readers.c) | [report](cursor-readers-byteexact-report.json) |
| `0x00161780` | `ReadCursorDwordDuplicate` | 15 | [source](../src/reconstructed/cursor_readers.c) | [report](cursor-readers-byteexact-report.json) |
| `0x00161790` | `ReadCursorQwordDuplicate` | 21 | [source](../src/reconstructed/cursor_readers.c) | [report](cursor-readers-byteexact-report.json) |
| `0x0012c1e0` | `StoreFourFields` | 32 | [source](../src/reconstructed/pair_record_operations.c) | [report](pair-record-operations-byteexact-report.json) |
| `0x0012c200` | `StoreZeroedPairCopy` | 33 | [source](../src/reconstructed/pair_record_operations.c) | [report](pair-record-operations-byteexact-report.json) |
| `0x000de700` | `TypeFiveHasLowBits` | 18 | [source](../src/reconstructed/type_five_accessors.c) | [report](type-five-accessors-byteexact-report.json) |
| `0x000de720` | `TypeFiveSelectValue` | 28 | [source](../src/reconstructed/type_five_accessors.c) | [report](type-five-accessors-byteexact-report.json) |
| `0x000de740` | `TypeFiveGetMode` | 18 | [source](../src/reconstructed/type_five_accessors.c) | [report](type-five-accessors-byteexact-report.json) |
| `0x000de7f0` | `TypeFiveSetMode` | 17 | [source](../src/reconstructed/type_five_accessors.c) | [report](type-five-accessors-byteexact-report.json) |
| `0x0016e7c0` | `ZeroedObject20::ZeroedObject20` | 19 | [source](../src/reconstructed/high_object_operations.c) | [report](high-object-operations-byteexact-report.json) |
| `0x0016e0d0` | `Object16E0D0::SetFlagAndField` | 20 | [source](../src/reconstructed/high_object_operations.c) | [report](high-object-operations-byteexact-report.json) |
| `0x0012e060` | `Object12E060::GetConditionalField` | 19 | [source](../src/reconstructed/high_object_operations.c) | [report](high-object-operations-byteexact-report.json) |
| `0x00173fd0` | `ZeroedObject12::ZeroedObject12` | 13 | [source](../src/reconstructed/high_object_operations.c) | [report](high-object-operations-byteexact-report.json) |
| `0x001756b0` | `NegatedObject8::NegatedObject8` | 16 | [source](../src/reconstructed/high_object_operations.c) | [report](high-object-operations-byteexact-report.json) |
| `0x00099aa0` | `SetObjectByte7fBit2` | 9 | [source](../src/reconstructed/scattered_object_operations.c) | [report](scattered-object-operations-byteexact-report.json) |
| `0x000a8e10` | `TestObjectByte12Bit10Clear` | 15 | [source](../src/reconstructed/scattered_object_operations.c) | [report](scattered-object-operations-byteexact-report.json) |
| `0x000f25e0` | `TestObjectByte2cNot17` | 15 | [source](../src/reconstructed/scattered_object_operations.c) | [report](scattered-object-operations-byteexact-report.json) |
| `0x00118620` | `SetObjectByte31` | 9 | [source](../src/reconstructed/scattered_object_operations.c) | [report](scattered-object-operations-byteexact-report.json) |
| `0x0011fcd0` | `TestObjectByteB2Zero` | 16 | [source](../src/reconstructed/scattered_object_operations.c) | [report](scattered-object-operations-byteexact-report.json) |
| `0x0014be90` | `SetObjectFlag68Bit1` | 9 | [source](../src/reconstructed/scattered_object_operations.c) | [report](scattered-object-operations-byteexact-report.json) |
| `0x0009afb0` | `ChecksumRange` | 48 | [source](../src/reconstructed/range_checksum.c) | [report](range-checksum-byteexact-report.json) |
| `0x000baaf0` | `DetachedWithDifferentByte` | 27 | [source](../src/reconstructed/detached_byte_predicate.c) | [report](detached-byte-predicate-byteexact-report.json) |
| `0x000da0d0` | `SetObjectByteB0` | 26 | [source](../src/reconstructed/object_byte_b0.c) | [report](object-byte-b0-byteexact-report.json) |
| `0x000de7b0` | `TypeFiveFieldMatches` | 59 | [source](../src/reconstructed/type_five_field_matches.c) | [report](type-five-field-match-byteexact-report.json) |
| `0x000e96d0` | `ClampWordNonnegative` | 18 | [source](../src/reconstructed/word_clamp.c) | [report](word-clamp-byteexact-report.json) |
| `0x000f1500` | `UpdateObjectFlags` | 47 | [source](../src/reconstructed/object_flag_update.c) | [report](object-flag-update-byteexact-report.json) |
| `0x000f1590` | `ClearObjectFlags` | 60 | [source](../src/reconstructed/object_flag_clear.c) | [report](object-flag-clear-byteexact-report.json) |
| `0x000f21f0` | `CountObjectListBytes` | 35 | [source](../src/reconstructed/object_list_counter.c) | [report](object-list-counter-byteexact-report.json) |
| `0x000f2220` | `SetObjectBytes` | 59 | [source](../src/reconstructed/object_bytes.c) | [report](object-byte-setter-byteexact-report.json) |
| `0x000f2440` | `SetObjectByteAfFlags` | 30 | [source](../src/reconstructed/object_byte_af_flags.c) | [report](object-byte-af-flags-byteexact-report.json) |
| `0x000f2460` | `ByteFieldEquals` | 24 | [source](../src/reconstructed/byte_field_equals.c) | [report](byte-field-equals-byteexact-report.json) |
| `0x000f24a0` | `ByteFieldEqualsA2` | 24 | [source](../src/reconstructed/byte_field_equals_a2.c) | [report](byte-field-equals-a2-byteexact-report.json) |
| `0x000f2520` | `ResetObjectListBytes` | 56 | [source](../src/reconstructed/object_list_byte_reset.c) | [report](object-list-byte-reset-byteexact-report.json) |
| `0x000f2840` | `ScanObjectItems` | 74 | [source](../src/reconstructed/object_item_scan.c) | [report](object-item-scan-byteexact-report.json) |
| `0x000f4f40` | `ByteTypeIsAvailable` | 27 | [source](../src/reconstructed/byte_list_operations.c) | [report](byte-list-operations-byteexact-report.json) |
| `0x000f4ff0` | `ClearMatchingByte` | 34 | [source](../src/reconstructed/byte_list_operations.c) | [report](byte-list-operations-byteexact-report.json) |
| `0x000f5020` | `FindSpecialByte` | 36 | [source](../src/reconstructed/byte_in_range.c) | [report](byte-list-operations-byteexact-report.json) |
| `0x000e9e50` | `CopyFirstDwordAndSetFlags` | 33 | [source](../src/reconstructed/guarded_object_operations.c) | [report](guarded-object-operations-byteexact-report.json) |
| `0x0014bd40` | `MaskedObjectField8` | 26 | [source](../src/reconstructed/guarded_object_operations.c) | [report](guarded-object-operations-byteexact-report.json) |
| `0x00158bb0` | `GuardedByte2cWrite` | 30 | [source](../src/reconstructed/guarded_object_operations.c) | [report](guarded-object-operations-byteexact-report.json) |
| `0x0012dd40` | `Field8Object::GetField8` | 4 | [source](../src/reconstructed/tiny_object_methods.c) | [report](tiny-object-methods-byteexact-report.json) |
| `0x00176940` | `Counter24Object::Increment` | 4 | [source](../src/reconstructed/tiny_object_methods.c) | [report](tiny-object-methods-byteexact-report.json) |
| `0x0001fbb0` | `Vtable58f0f8Object::Initialize` | 7 | [source](../src/reconstructed/tiny_object_methods.c) | [report](tiny-object-methods-byteexact-report.json) |
| `0x000b0280` | `Vtable58f690Object::Initialize` | 7 | [source](../src/reconstructed/tiny_object_methods.c) | [report](tiny-object-methods-byteexact-report.json) |
| `0x00129ff0` | `FirstDwordZeroObject::Initialize` | 7 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x001484c0` | `FirstDword591cd8Object::Initialize` | 7 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x00158e40` | `FirstDword593068Object::Initialize` | 7 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x00159610` | `FirstDword593070Object::Initialize` | 7 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x0016d450` | `FirstDword593e60Object::Initialize` | 7 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x00171140` | `FirstDword593fd0Object::Initialize` | 7 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x0006c2e0` | `ReturnAddress591698` | 6 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x000f5d20` | `ReturnTwo` | 6 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x001276f0` | `ReturnAddress62a39` | 6 | [source](../src/reconstructed/tiny_initializers_constants.c) | [report](tiny-initializers-constants-byteexact-report.json) |
| `0x00059e50` | `ReturnFirstArgument` | 5 | [source](../src/reconstructed/tiny_value_methods.c) | [report](tiny-value-methods-byteexact-report.json) |
| `0x00158e10` | `FirstDword593068ResultObject::Initialize` | 9 | [source](../src/reconstructed/tiny_value_methods.c) | [report](tiny-value-methods-byteexact-report.json) |
| `0x0016e6e0` | `FirstDword593e78ResultObject::Initialize` | 9 | [source](../src/reconstructed/tiny_value_methods.c) | [report](tiny-value-methods-byteexact-report.json) |
| `0x0014c290` | `InitializeObjectMode` | 41 | [source](../src/reconstructed/math_object_operations.c) | [report](math-object-operations-byteexact-report.json) |
| `0x00177af0` | `ClampPackedCoordinate` | 38 | [source](../src/reconstructed/math_object_operations.c) | [report](math-object-operations-byteexact-report.json) |
| `0x0016a760` | `AddEndOverflow` | 35 | [source](../src/reconstructed/math_object_operations.c) | [report](math-object-operations-byteexact-report.json) |
| `0x0014e110` | `RangeRecordObject::InitializeRecord` | 35 | [source](../src/reconstructed/math_object_operations.c) | [report](math-object-operations-byteexact-report.json) |
| `0x0015c560` | `FindWordInString` | 44 | [source](../src/reconstructed/word_string_operations.c) | [report](word-string-operations-byteexact-report.json) |
| `0x0014e030` | `RangeRecordObject::FindByteBackward` | 61 | [source](../src/reconstructed/range_backward_search.c) | [report](range-backward-search-byteexact-report.json) |
| `0x0014e140` | `RangeRecordObject::InitializeRemainderRecord` | 43 | [source](../src/reconstructed/range_remainder_record.c) | [report](range-remainder-record-byteexact-report.json) |
| `0x00164af0` | `BoundedWordLength` | 52 | [source](../src/reconstructed/bounded_length_operations.c) | [report](bounded-length-operations-byteexact-report.json) |
| `0x00164d60` | `BoundedByteLength` | 45 | [source](../src/reconstructed/bounded_length_operations.c) | [report](bounded-length-operations-byteexact-report.json) |
| `0x0016b750` | `BoundedWordLengthInclusive` | 50 | [source](../src/reconstructed/bounded_length_operations.c) | [report](bounded-length-operations-byteexact-report.json) |
| `0x0015b3e0` | `AppendWordString` | 49 | [source](../src/reconstructed/word_string_copy_operations.c) | [report](word-string-copy-operations-byteexact-report.json) |
| `0x0015b420` | `CopyWordString` | 34 | [source](../src/reconstructed/word_string_copy_operations.c) | [report](word-string-copy-operations-byteexact-report.json) |
| `0x0015c510` | `CompareWordStrings` | 69 | [source](../src/reconstructed/word_string_compare.c) | [report](word-string-compare-byteexact-report.json) |
| `0x0016e650` | `SixFieldObject::InitializeLeading` | 36 | [source](../src/reconstructed/six_field_object.c) | [report](six-field-object-byteexact-report.json) |
| `0x0016e680` | `SixFieldObject::InitializeTrailing` | 36 | [source](../src/reconstructed/six_field_object.c) | [report](six-field-object-byteexact-report.json) |
| `0x0016e6b0` | `SixFieldObject::CopyFrom` | 41 | [source](../src/reconstructed/six_field_object.c) | [report](six-field-object-byteexact-report.json) |
| `0x0015ce40` | `SwapByteRanges` | 45 | [source](../src/reconstructed/byte_range_swap.c) | [report](small-memory-operations-byteexact-report.json) |
| `0x0010bc90` | `WriteRecordFields` | 49 | [source](../src/reconstructed/record_field_write.c) | [report](small-memory-operations-byteexact-report.json) |
| `0x0016e630` | `SixFieldObject::InitializeZero` | 22 | [source](../src/reconstructed/six_field_object.c) | [report](small-utility-operations-byteexact-report.json) |
| `0x00166fa0` | `ThreeDwordsAreZero` | 29 | [source](../src/reconstructed/zero_man_operations.c) | [report](small-utility-operations-byteexact-report.json) |
| `0x0015bf70` | `StoreDecimalTwoDigits` | 46 | [source](../src/reconstructed/decimal_digit_store.c) | [report](small-utility-operations-byteexact-report.json) |
| `0x0012bda0` | `ThreeFieldObject::InitializeCopy` | 27 | [source](../src/reconstructed/three_field_object.c) | [report](small-object-operations-byteexact-report.json) |
| `0x00175760` | `WordPackingObject::DuplicateWord` | 28 | [source](../src/reconstructed/word_packing_object.c) | [report](small-object-operations-byteexact-report.json) |
| `0x001757d0` | `WordPackingObject::ResetFields` | 21 | [source](../src/reconstructed/word_packing_object.c) | [report](small-object-operations-byteexact-report.json) |
| `0x00170bd0` | `IndexedRecordContainer::IndexedRecord` | 18 | [source](../src/reconstructed/indexed_record_address.c) | [report](packed-bit-operations-byteexact-report.json) |
| `0x00175b90` | `PackedDwordObject::MakePackedDword` | 34 | [source](../src/reconstructed/packed_dword_composition.c) | [report](packed-bit-operations-byteexact-report.json) |
| `0x000f5e50` | `SplitBitPosition` | 35 | [source](../src/reconstructed/bit_position_split.c) | [report](packed-bit-operations-byteexact-report.json) |
| `0x0012ecb0` | `WriteBigEndianWordToByteStream` | 36 | [source](../src/reconstructed/byte_stream_word_write.c) | [report](object-byte-write-operations-byteexact-report.json) |
| `0x000f5280` | `WriteObjectPackedBytePair` | 46 | [source](../src/reconstructed/object_packed_byte_pair.c) | [report](object-byte-write-operations-byteexact-report.json) |
| `0x00062d40` | `CountMatchingScanItems` | 44 | [source](../src/reconstructed/item_match_scan.c) | [report](item-scan-operations-byteexact-report.json) |
| `0x000769c0` | `WidthScalingObject::ScaleByWidth` | 43 | [source](../src/reconstructed/width_scaling.c) | [report](item-scan-operations-byteexact-report.json) |
| `0x000fcc90` | `CopyFiveByteRecord` | 22 | [source](../src/reconstructed/memory_leaf_operations.c) | [report](memory-leaf-operations-byteexact-report.json) |
| `0x00147010` | `ZeroFortySixDwords` | 16 | [source](../src/reconstructed/memory_leaf_operations.c) | [report](memory-leaf-operations-byteexact-report.json) |
| `0x001594b0` | `FillNegativeVolume` | 32 | [source](../src/reconstructed/memory_leaf_operations.c) | [report](memory-leaf-operations-byteexact-report.json) |
| `0x00036ff0` | `ZeroObjectByteRange` | 24 | [source](../src/reconstructed/memory_leaf_operations.c) | [report](memory-leaf-operations-byteexact-report.json) |
| `0x000e3430` | `ObjectFlagPredicate` | 28 | [source](../src/reconstructed/memory_leaf_operations.c) | [report](memory-leaf-operations-byteexact-report.json) |
| `0x001588a0` | `GuardedFloatStore` | 27 | [source](../src/reconstructed/memory_leaf_operations.c) | [report](memory-leaf-operations-byteexact-report.json) |
| `0x001726f0` | `LargeDataObject::ClearData` | 18 | [source](../src/reconstructed/large_object_clear.c) | [report](large-object-clear-byteexact-report.json) |
| `0x0000cbb0` | `SetObjectByteAndFlags` | 30 | [source](../src/reconstructed/list_object_operations.c) | [report](list-object-operations-byteexact-report.json) |
| `0x00001a90` | `FindByteInObjectLists` | 42 | [source](../src/reconstructed/list_object_operations.c) | [report](list-object-operations-byteexact-report.json) |
| `0x00018d70` | `CountHighBitListBytes` | 35 | [source](../src/reconstructed/list_object_operations.c) | [report](list-object-operations-byteexact-report.json) |
| `0x0014c630` | `CopyObjectBytes` | 24 | [source](../src/reconstructed/counted_memory_operations.c) | [report](counted-memory-operations-byteexact-report.json) |
| `0x0014deb0` | `ByteStringLength` | 23 | [source](../src/reconstructed/counted_memory_operations.c) | [report](counted-memory-operations-byteexact-report.json) |
| `0x001514a0` | `CountedMemoryCopy` | 33 | [source](../src/reconstructed/counted_memory_operations.c) | [report](counted-memory-operations-byteexact-report.json) |
| `0x001514d0` | `CountedMemoryFill` | 49 | [source](../src/reconstructed/counted_memory_operations.c) | [report](counted-memory-operations-byteexact-report.json) |
| `0x000badd0` | `ExpandEvenBytesToWords` | 65 | [source](../src/reconstructed/even_byte_word_expansion.c) | [report](even-byte-word-expansion-byteexact-report.json) |
| `0x00061500` | `IndexedObject::GetIndexedValue` | 14 | [source](../src/reconstructed/object_string_leaf_operations.c) | [report](object-string-leaf-operations-byteexact-report.json) |
| `0x000958d0` | `WriteObjectByteA8AndFlag` | 19 | [source](../src/reconstructed/object_string_leaf_operations.c) | [report](object-string-leaf-operations-byteexact-report.json) |
| `0x00100040` | `CopyStringBytes` | 42 | [source](../src/reconstructed/object_string_leaf_operations.c) | [report](object-string-leaf-operations-byteexact-report.json) |
| `0x0017b390` | `InitializeHighObjectFields` | 33 | [source](../src/reconstructed/object_string_leaf_operations.c) | [report](object-string-leaf-operations-byteexact-report.json) |
| `0x000a32d0` | `InitializeByteTriples` | 96 | [source](../src/reconstructed/conditional_copy_operations.c) | [report](conditional-copy-operations-byteexact-report.json) |
| `0x0012d430` | `PairObject::CopyPair` | 29 | [source](../src/reconstructed/conditional_copy_operations.c) | [report](conditional-copy-operations-byteexact-report.json) |
| `0x00170b70` | `IndexedCopyObject::CopyIndexedRecord` | 36 | [source](../src/reconstructed/record_copy_operations.c) | [report](record-copy-operations-byteexact-report.json) |
| `0x0012a800` | `CopyFortyByteRecord` | 49 | [source](../src/reconstructed/record_copy_operations.c) | [report](record-copy-operations-byteexact-report.json) |
| `0x001293c0` | `RecordCopyObject::InitializeCopy` | 57 | [source](../src/reconstructed/record_copy_operations.c) | [report](record-copy-operations-byteexact-report.json) |
| `0x0012c2c0` | `SortRectangleCoordinates` | 58 | [source](../src/reconstructed/rectangle_sort_operations.c) | [report](rectangle-sort-operations-byteexact-report.json) |
| `0x00146d00` | `RectangleObject::SortCorners` | 54 | [source](../src/reconstructed/rectangle_sort_operations.c) | [report](rectangle-sort-operations-byteexact-report.json) |
| `0x0014ded0` | `CopyStringStdcall` | 46 | [source](../src/reconstructed/string_intrinsic_operations.c) | [report](string-intrinsic-operations-byteexact-report.json) |
| `0x0014df20` | `ConcatenateStringStdcall` | 62 | [source](../src/reconstructed/string_intrinsic_operations.c) | [report](string-intrinsic-operations-byteexact-report.json) |
| `0x0014e890` | `InitializeStridedWordArrays` | 106 | [source](../src/reconstructed/strided_word_initializer.c) | [report](strided-word-initializer-byteexact-report.json) |
| `0x0012a950` | `ScanOwner::FindNodeByKey` | 46 | [source](../src/reconstructed/object_node_scan.c) | [report](object-node-scan-byteexact-report.json) |
| `0x000a8e20` | `UpdateObjectThreshold` | 79 | [source](../src/reconstructed/object_threshold_update.c) | [report](object-threshold-update-byteexact-report.json) |
| `0x00166f90` | `ClearThreeFields` | 15 | [source](../src/reconstructed/three_field_clear.c) | [report](three-field-clear-byteexact-report.json) |
| `0x001565d0` | `CopyRecordWithString` | 108 | [source](../src/reconstructed/record_string_copy.c) | [report](record-string-copy-byteexact-report.json) |
| `0x000f5050` | `ByteInRange` | 21 | [source](../src/reconstructed/byte_in_range.c) | [report](byte-range-byteexact-report.json) |
| `0x000f7920` | `FindIndexedItem` | 63 | [source](../src/reconstructed/indexed_item_scan.c) | [report](indexed-item-scan-byteexact-report.json) |

Each row has zero unmatched reference and candidate bytes in its report. The individual notes record ABI evidence, field widths, caller counts, formulation details and limitations.

## Preserved near misses

These candidates are **not** implementation matches and are not counted in the 8,625-byte total.

### `0x000e7a10` — ring-distance limit predicate

- Reference: 99 bytes.
- Candidate: 99 bytes, 93 matched, 6 unmatched reference and 6 unmatched candidate bytes; strict comparison exited 2.
- Source: [ring-distance-limits-nearmiss.c](ring-distance-limits-nearmiss.c).
- Report: [ring-distance-limits-nearmiss-report.json](ring-distance-limits-nearmiss-report.json).
- Candidate SHA-256: `5287b39a1f0794fa7d836c9cd402248a2709512f1a8316c346f012bc7fb2ba4e`.

The semantic reconstruction matches the circular x/y distance tests and branch layout, but MSVC canonicalizes both limit comparisons to `cmp ebx,eax; jle`. The reference uses `cmp eax,ebx; jge`. Positive guards, negative guards, `goto` tails and shared-return forms all produced the same canonical operand order. Original translation-unit context or another source-level liveness distinction is needed.

### `0x00050450` — ring-distance squared

- Reference: 87 bytes.
- Candidate: 84 bytes, 34 matched, 53 unmatched reference and 50 unmatched candidate bytes; strict comparison exited 2.
- Source: [ring-distance-squared-nearmiss.c](ring-distance-squared-nearmiss.c).
- Report: [ring-distance-squared-nearmiss-report.json](ring-distance-squared-nearmiss-report.json).
- Candidate SHA-256: `48b123a99d566ba9582a6c4a7cf33ec52212595eef413127208da6fde6d84ec1`.

The arithmetic semantics match, but isolated codegen differs in pointer load order, absolute-value temporary handling, square order and final `lea` operand order. Separate absolute-value locals improved the match but did not make it exact. This is retained as evidence that the formulation is close, not as a certified reconstruction.

## Next evidence targets

Small unclaimed leaves still exist, as `0x00008d00` demonstrated after the first triage pass. The next useful claims are either:

1. additional small leaves validated for control flow, padding, and caller evidence;
2. a medium routine whose natural C form fixes register allocation without synthetic predecessors; or
3. a real adjacent translation-unit cluster, where predecessor context can be reconstructed from verified functions rather than added as filler.

The two near misses above are good probes for the third category because their remaining differences are allocation/canonicalization issues rather than missing semantics.
