# Source layout

This directory reserves the reconstruction workspace. Historical file boundaries belong in the target split map only after review. Work that requires a provisional translation unit should use a descriptive name. Keep the candidate historical filename in the evidence record until PC inputs support the association.

Prioritize declarations, packing, calling conventions, section placement and translation-unit order that can be demonstrated. Shared layout declarations are reviewed centrally. Build probes and repository tooling live under `tools/`.

`reconstructed/constant_true_predicate.c` reconstructs the 3-byte leaf at PC RVA `0x00002e20` as an `unsigned char` function returning 1. The linked MSVC 4.2 probe is raw byte-exact over `[0x00002e20,0x00002e23)`; evidence is in `research/constant-true-predicate.md`. Its descriptive name and source-file placement are provisional, so no historical split is claimed.

`reconstructed/advance_cell_pair.c` reconstructs the 35-byte two-word coordinate update at PC RVA `0x00005090`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00005090,0x000050b3)`; evidence is in `research/advance-cell-pair.md`. The `CellPair` layout is supported by the instruction widths and caller pattern, while the historical names and split remain unclaimed.

`reconstructed/object_byte_af.c` reconstructs the 20-byte conditional byte setter at PC RVA `0x00008d00`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00008d00,0x00008d14)`; evidence is in `research/object-byte-af.md`. The `0xff` sentinel, unsigned-byte argument, and `+0xaf` store are recorded without claiming the complete object layout or historical split.

`reconstructed/object_byte_af_flags.c` reconstructs the 30-byte byte/flag setter at PC RVA `0x000f2440`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f2440,0x000f245e)`; evidence is in `research/object-byte-af-flags.md`. The `+0x7f` bit clear, `+0xaf` low-byte store, full-value zero test, and `+0x14` flag clear are recorded without claiming the complete object layout or historical split.

`reconstructed/byte_field_equals.c` and `reconstructed/byte_field_equals_a2.c` reconstruct the 24-byte predicates at PC RVAs `0x000f2460` and `0x000f24a0`. Both linked MSVC 4.2 probes are raw byte-exact over their full ranges; evidence is in `research/byte-field-equals.md` and `research/byte-field-equals-a2.md`. Adjacent getter/setter routines support the unsigned-byte fields at `+0xaf` and `+0xa2`; historical names and the split remain unclaimed.

`reconstructed/word_flag_update.c` reconstructs the 25-byte packed-word update at PC RVA `0x0000cbd0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x0000cbd0,0x0000cbe9)`; evidence is in `research/word-flag-update.md`. Only the observed prefix through the unaligned word at `+0x35` is modeled; the complete object layout and historical split remain unclaimed.

`reconstructed/object_flag_update.c` reconstructs the 47-byte ordered update at PC RVA `0x000f1500`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f1500,0x000f152f)`; evidence is in `research/object-flag-update.md`. The observed dword fields at `+0x0c` and `+0x14` and word output are modeled without claiming the complete object layout or historical split.

`reconstructed/object_flag_clear.c` reconstructs the 60-byte ordered clear at PC RVA `0x000f1590`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f1590,0x000f15cc)`; evidence is in `research/object-flag-clear.md`. The observed fields and two-phase store order are modeled without claiming the complete object layout or historical split.

`reconstructed/word_clamp.c` reconstructs the 18-byte signed-word clamp at PC RVA `0x000e96d0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000e96d0,0x000e96e2)`; evidence is in `research/word-clamp.md`. The signed field at `+0x2` and branch behavior are recorded without claiming the complete object layout or historical split.

`reconstructed/detached_byte_predicate.c` reconstructs the 27-byte nested predicate at PC RVA `0x000baaf0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000baaf0,0x000bab0b)`; evidence is in `research/detached-byte-predicate.md`. The byte fields at `+0x9e` and `+0x2f`, shared return, and declaration-order scheduling are recorded without claiming the complete object layout or historical split.

`reconstructed/inactive_object_item.c` reconstructs the 29-byte inactive object-item scan at PC RVA `0x00062730`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00062730,0x0006274d)`; evidence is in `research/inactive-object-item.md`. The ten packed `0x52`-byte slots, first-clear-index result, and negative-one failure are recorded without claiming complete layouts or a historical split.

`reconstructed/active_object_item_count.c` reconstructs the 27-byte active object-item count at PC RVA `0x00062750`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00062750,0x0006276b)`; evidence is in `research/active-object-item-count.md`. The ten packed `0x52`-byte slots and bit-zero count are recorded without claiming complete layouts or a historical split.

`reconstructed/clear_object_flags.c` reconstructs the 20-byte paired object flag clear at PC RVA `0x00062770`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00062770,0x00062784)`; evidence is in `research/clear-object-flags.md`. The mutation of dword `+0x3e` and inferred final-value return are recorded without claiming a complete layout or historical split.

`reconstructed/object_byte_a0.c` reconstructs the 20-byte guarded object byte write at PC RVA `0x000ba5b0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000ba5b0,0x000ba5c4)`; evidence is in `research/object-byte-a0.md`. The byte field at `+0xa0` and `0xff` no-change sentinel are recorded without claiming a complete layout or historical split.

`reconstructed/low_zero_bit_count.c` reconstructs the 16-byte low-zero bit count at PC RVA `0x0017bb20`. The linked MSVC 4.2 `/O1` probe is raw byte-exact over `[0x0017bb20,0x0017bb30)`; evidence is in `research/low-zero-bit-count.md`. The register argument, arithmetic shift loop, and count result are recorded without claiming a historical split.

`reconstructed/object_counter_decrement.c` reconstructs the 18-byte guarded object counter decrement at PC RVA `0x00177310`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00177310,0x00177322)`; evidence is in `research/object-counter-decrement.md`. The fastcall object argument, counter at `+0x2c`, and 9999 sentinel are recorded without claiming a complete layout or historical split.

`reconstructed/object_flag_byte_decrement.c` reconstructs the 24-byte object flag clear and byte decrement at PC RVA `0x0011ff40`. The linked MSVC 4.2 probe is raw byte-exact over `[0x0011ff40,0x0011ff58)`; evidence is in `research/object-flag-byte-decrement.md`. The bit-20 clear at `+0x10` and guarded decrement at `+0x31` are recorded without claiming a complete layout or historical split.

`reconstructed/object_threshold_update.c` reconstructs the 25-byte thresholded object byte update at PC RVA `0x0014bea0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x0014bea0,0x0014beb9)`; evidence is in `research/object-threshold-update.md`. The unsigned threshold at `+0x11f`, flag bit at `+0x68`, and byte write at `+0x120` are recorded without claiming a complete layout or historical split.

`reconstructed/wide_string_length.c` reconstructs the 24-byte wide string length scan at PC RVA `0x0015b680`. The linked MSVC 4.2 probe is raw byte-exact over `[0x0015b680,0x0015b698)`; evidence is in `research/wide-string-length.md`. The two-byte post-increment scan and length adjustment are recorded without claiming a historical split.

`reconstructed/object_guarded_flag_value.c` reconstructs the 27-byte guarded object flag and value write at PC RVA `0x001588c0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x001588c0,0x001588db)`; evidence is in `research/object-guarded-flag-value.md`. The guard arguments, bit-6 update at `+0x08`, and value write at `+0x7c` are recorded without claiming a complete layout or historical split.

`reconstructed/object_word_scan_count.c` reconstructs the 28-byte object word scan count at PC RVA `0x00102060`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00102060,0x0010207c)`; evidence is in `research/object-word-scan-count.md`. The twelve-word scan at `+0x6a` and byte count at `+0x69` are recorded without claiming a complete layout or historical split.

`reconstructed/three_word_copy.c` reconstructs the 29-byte three-word copy at PC RVA `0x00166f70`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00166f70,0x00166f8d)`; evidence is in `research/three-word-copy.md`. The two-pointer cdecl form and forward three-dword loop are recorded without claiming pointed-to object types or a historical split.

`reconstructed/object_link_reset.c` reconstructs the 31-byte object link reset at PC RVA `0x00087e10`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00087e10,0x00087e2f)`; evidence is in `research/object-link-reset.md`. The stdcall ABI, guard at `+0x04`, and pointed reset through `+0x24` are recorded without claiming a complete layout or historical split.

`reconstructed/bit_reversal.c` reconstructs the 33-byte width-limited bit reversal at PC RVA `0x00150120`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00150120,0x00150141)`; evidence is in `research/bit-reversal.md`. The positive-width do-loop and final shift are recorded without claiming a historical split.

`reconstructed/object_guarded_values.c` reconstructs the 35-byte guarded object flag values write at PC RVA `0x00158b50`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00158b50,0x00158b73)`; evidence is in `research/object-guarded-values.md`. The four-argument guard, bit-3 update, dword write, and low-word write are recorded without claiming a complete layout or historical split.

`reconstructed/circular_byte_distance.c` reconstructs the 35-byte circular byte distance at PC RVA `0x00061d40`. The linked MSVC 4.2 probe is raw byte-exact over `[0x00061d40,0x00061d63)`; evidence is in `research/circular-byte-distance.md`. The absolute difference and `0x100` wrap adjustment are recorded without claiming a historical split.

`reconstructed/object_list_flag_scan.c` reconstructs the 34-byte object list flag scan at PC RVA `0x000f5f40`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f5f40,0x000f5f62)`; evidence is in `research/object-list-flag-scan.md`. The head, link, flag-bit test, and null result are recorded without claiming complete layouts or a historical split.

`reconstructed/list_node_insert.c` reconstructs the 30-byte doubly linked list insertion at PC RVA `0x001784f0`. The linked MSVC 4.2 `/TP` probe is raw byte-exact over `[0x001784f0,0x0017850e)`; evidence is in `research/list-node-insert.md`. A real C++ member function is required for the thiscall stack-argument shape; complete layout and historical split remain unclaimed.

`reconstructed/list_link_replace.c` reconstructs the 30-byte virtual link replacement at PC RVA `0x00178510`. The linked MSVC 4.2 `/TP` probe is raw byte-exact over `[0x00178510,0x0017852e)`; evidence is in `research/list-link-replace.md`. The vtable-slot calls and link update are recorded without claiming exact virtual semantics or a historical split.

`reconstructed/list_virtual_forward12.c` reconstructs the 25-byte virtual slot twelve forwarder at PC RVA `0x00178550`. The linked MSVC 4.2 `/TP` probe is raw byte-exact over `[0x00178550,0x00178569)`; evidence is in `research/list-virtual-forward12.md`. The next-link guard and zero fallback are recorded without claiming exact virtual semantics or a historical split.

`reconstructed/list_virtual_forward13.c` reconstructs the 13-byte virtual slot thirteen tail forwarder at PC RVA `0x001785a0`. The linked MSVC 4.2 `/TP` probe is raw byte-exact over `[0x001785a0,0x001785ad)`; evidence is in `research/list-virtual-forward13.md`. The guarded virtual tail jump is recorded without claiming exact virtual semantics or a historical split.

`reconstructed/list_virtual_forward7.c` reconstructs the 17-byte virtual slot seven forwarder at PC RVA `0x001785e0`. The linked MSVC 4.2 `/TP` probe is raw byte-exact over `[0x001785e0,0x001785f4)`; evidence is in `research/list-virtual-forward7.md`. The guarded one-argument virtual forward is recorded without claiming exact semantics or a historical split.

`reconstructed/list_virtual_forward10.c` reconstructs the 32-byte virtual slot ten predicate forwarder at PC RVA `0x001785b0`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/list-virtual-forward10.md`.

`reconstructed/list_key_search.c` reconstructs the 35-byte linked-list key search at PC RVA `0x00178600`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/list-key-search.md`.

`reconstructed/list_previous_setter.c` reconstructs the 10-byte previous-link setter at PC RVA `0x00178530`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/list-previous-setter.md`.

`reconstructed/list_next_setter.c` reconstructs the 10-byte next-link setter at PC RVA `0x00178540`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/list-next-setter.md`.

`reconstructed/list_virtual_constant8.c` reconstructs the 8-byte virtual slot eight constant result at PC RVA `0x00178680`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/list-virtual-constant8.md`.

`reconstructed/object_key_setter.c` reconstructs the 10-byte object key setter at PC RVA `0x00176960`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-key-setter.md`.

`reconstructed/list_virtual_empty9.c` reconstructs the 1-byte empty virtual method at PC RVA `0x00176950`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/list-virtual-empty9.md`.

`reconstructed/object_flag_bit_setter.c` reconstructs the 12-byte object flag bit setter at PC RVA `0x0000bae0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-flag-bit-setter.md`.

`reconstructed/object_flag_bit_predicate.c` reconstructs the 17-byte object flag bit predicate at PC RVA `0x0000bac0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-flag-bit-predicate.md`.

`reconstructed/strided_word_vector_add.c` reconstructs the 31-byte strided word vector add at PC RVA `0x00001ac0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/strided-word-vector-add.md`.

`reconstructed/object_two_bit_predicate.c` reconstructs the 27-byte object two-bit predicate at PC RVA `0x0000cc10`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-two-bit-predicate.md`.

`reconstructed/object_conditional_flag_clear.c` reconstructs the 23-byte conditional object flag clear at PC RVA `0x0000cbf0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-conditional-flag-clear.md`.

`reconstructed/object_byte_flag_pair.c` reconstructs the 32-byte object byte and paired flag update at PC RVA `0x0000cb90`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-byte-flag-pair.md`.

`reconstructed/object_multi_field_write.c` reconstructs the 38-byte object multi-field write at PC RVA `0x0000cc30`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-multi-field-write.md`.

`reconstructed/object_guarded_word_result.c` reconstructs the 39-byte guarded object word result at PC RVA `0x000043f0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-guarded-word-result.md`.

`reconstructed/object_conditional_word_update.c` reconstructs the 48-byte conditional object word update at PC RVA `0x00001ae0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-conditional-word-update.md`.

`reconstructed/packed_high_byte_pair.c` reconstructs the 44-byte packed high-byte pair at PC RVA `0x00004c50`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/packed-high-byte-pair.md`.

`reconstructed/object_state_reset.c` reconstructs the 12-byte object state reset at PC RVA `0x0000fdd0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-state-reset.md`.

`reconstructed/inverted_range_index.c` reconstructs the 10-byte inverted range index at PC RVA `0x00059e60`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/inverted-range-index.md`.

`reconstructed/object_field_accumulate.c` reconstructs the 15-byte object field accumulation at PC RVA `0x0001a4f0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-field-accumulate.md`.

`reconstructed/object16_initializer.c` reconstructs the 16-byte constructor-like object initializer at PC RVA `0x0007c6d0`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object16-initializer.md`.

`reconstructed/object_five_field_initializer.c` reconstructs the 20-byte constructor-like five-field initializer at PC RVA `0x00087360`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-five-field-initializer.md`.

`reconstructed/object_field38_setter.c` reconstructs the 10-byte object field setter at PC RVA `0x0002d130`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-field38-setter.md`.

`reconstructed/object_field_pair_setter.c` reconstructs the 17-byte object field pair setter at PC RVA `0x0002d140`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-field-pair-setter.md`.

`reconstructed/object_high_field_pair_setter.c` reconstructs the 23-byte high object field pair setter at PC RVA `0x0002d160`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-high-field-pair-setter.md`.

`reconstructed/object_state_initializer.c` reconstructs the 15-byte object state initializer at PC RVA `0x00060890`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-state-initializer.md`.

`reconstructed/object_field_copy.c` reconstructs the 21-byte object field copy method at PC RVA `0x0002d040`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-field-copy.md`.

`reconstructed/object_word_vector_write.c` reconstructs the 38-byte object word-vector writer at PC RVA `0x00025290`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-word-vector-write.md`.

`reconstructed/object_limit_setter.c` reconstructs the 10-byte object limit setter at PC RVA `0x00177600`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-limit-setter.md`.

`reconstructed/object_region_accessors.c` reconstructs the adjacent 35-byte object accessor family at PC RVAs `0x00177610`–`0x00177679`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-region-accessors.md`.

`reconstructed/object_value_accessors.c` reconstructs the adjacent 22-byte object accessor family at PC RVAs `0x0012d680`–`0x0012d6b3`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-value-accessors.md`.

`reconstructed/object_flag_methods.c` reconstructs the adjacent 53-byte object flag method family at PC RVAs `0x0016f220`–`0x0016f282`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-flag-methods.md`.

`reconstructed/object_mode_reset.c` reconstructs the 44-byte object mode reset at PC RVA `0x000e9b40`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-mode-reset.md`.

`reconstructed/circular_word_distance.c` reconstructs the 33-byte circular word distance at PC RVA `0x000e9b70`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/circular-word-distance.md`.

`reconstructed/circular_word_direction.c` reconstructs the 63-byte circular word direction at PC RVA `0x000e9ba0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/circular-word-direction.md`.

`reconstructed/object_counter_increment.c` reconstructs the 8-byte object counter increment at PC RVA `0x00060880`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-counter-increment.md`.

`reconstructed/object_field4c_reset.c` reconstructs the 8-byte object field reset at PC RVA `0x0002d380`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-field4c-reset.md`.

`reconstructed/object_field10_getter.c` reconstructs the 4-byte object field getter at PC RVA `0x00159cf0`. The linked MSVC 4.2 `/TP` probe is raw byte-exact; evidence is in `research/object-field10-getter.md`.

`reconstructed/guarded_byte_invert.c` reconstructs the 43-byte guarded byte inverter at PC RVA `0x0014bee0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/guarded-byte-invert.md`.

`reconstructed/guarded_byte_pair_swap.c` reconstructs the 59-byte guarded byte-pair swap at PC RVA `0x0014bf10`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/guarded-byte-pair-swap.md`.

`reconstructed/object_field_pair_setters.c` reconstructs the adjacent 10-byte object field setters at PC RVAs `0x001775e0` and `0x001775f0`. The linked MSVC 4.2 probe is raw byte-exact and preserves their original spacing; evidence is in `research/object-field-pair-setters.md`.

`reconstructed/guarded_mode_writes.c` reconstructs two guarded 44-byte object mode writes at PC RVAs `0x00158990` and `0x00158b20`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/guarded-mode-writes.md`.

`reconstructed/object_rectangle_copy.c` reconstructs the 41-byte object rectangle copy at PC RVA `0x0016e0f0`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-rectangle-copy.md`.

`reconstructed/object_state_initialize.c` reconstructs the 23-byte object state initializer at PC RVA `0x0016e120`. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-state-initialize.md`.

`reconstructed/object_virtual_stubs.c` reconstructs the 17-method aligned object virtual stub family at PC RVAs `0x00171240` through `0x00171340`. The linked MSVC 4.2 probe is raw byte-exact and preserves spacing; evidence is in `research/object-virtual-stubs.md`.

`reconstructed/object_field_resets.c` reconstructs three 8-byte object field resets. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/object-field-resets.md`.

`reconstructed/small_value_accessors.c` reconstructs three small value accessors totaling 26 bytes. The linked MSVC 4.2 probe is raw byte-exact; evidence is in `research/small-value-accessors.md`.

`reconstructed/low_bit_mask.c` reconstructs the 10-byte low-bit argument mask at PC RVA `0x00177950`. Evidence is in `research/low-bit-mask.md`.

`reconstructed/constant_result_stubs.c` reconstructs four 8-byte constant-result object stubs. Evidence is in `research/constant-result-stubs.md`.

`reconstructed/negative_result_stubs.c` reconstructs thirteen 8-byte negative-result object stubs. Evidence is in `research/negative-result-stubs.md`.

`reconstructed/object_vtable_leaves.c` reconstructs seven small object vtable leaves totaling 45 bytes. Evidence is in `research/object-vtable-leaves.md`.

`reconstructed/remaining_negative_stubs.c` reconstructs three remaining 8-byte negative-result object stubs. Evidence is in `research/remaining-negative-stubs.md`.

`reconstructed/object_conditional_accessors.c` reconstructs three conditional object accessors totaling 38 bytes. Evidence is in `research/object-conditional-accessors.md`.

`reconstructed/object_triple_initializers.c` reconstructs three object triple initializers totaling 63 bytes. Evidence is in `research/object-triple-initializers.md`.

`reconstructed/flagged_field_setters.c` reconstructs five flagged object field setters totaling 81 bytes. Evidence is in `research/flagged-field-setters.md`.

`reconstructed/adjacent_object_methods.c` reconstructs six adjacent object methods totaling 89 bytes. Evidence is in `research/adjacent-object-methods.md`.

`reconstructed/indexed_object_accessors.c` reconstructs two indexed accessors and a dword-grid initializer totaling 85 bytes. Evidence is in `research/indexed-object-accessors.md`.

`reconstructed/list_object_operations.c` reconstructs three list/object operations totaling 107 bytes. Evidence is in `research/list-object-operations.md`.

`reconstructed/small_field_operations.c` reconstructs nine small field operations totaling 148 bytes. Evidence is in `research/small-field-operations.md`.

`reconstructed/object_accessors.c` reconstructs thirteen object accessors totaling 180 bytes. Evidence is in `research/object-accessors.md`.

`reconstructed/state_accessors.c` reconstructs seven state accessors totaling 116 bytes. Evidence is in `research/state-accessors.md`.

`reconstructed/pair_operations.c` reconstructs six pair operations totaling 101 bytes. Evidence is in `research/pair-operations.md`.

`reconstructed/object_accessors.c` also reconstructs the duplicate byte `+0xaf` getter. Evidence is in `research/object-byte-af-duplicate.md`.

`reconstructed/compact_object_operations.c` reconstructs seven compact object operations totaling 109 bytes. Evidence is in `research/compact-object-operations.md`.

`reconstructed/link_structure_operations.c`, `reconstructed/endian_decoders.c`, and `reconstructed/range_object_initializer.c` reconstruct eight link and decode operations totaling 229 bytes. Evidence is in `research/link-decode-operations.md`.

`reconstructed/object4_initializers.c` reconstructs two four-byte object initializers totaling 18 bytes. Evidence is in `research/object4-initializers.md`.

`reconstructed/object_flag596_operations.c` reconstructs thirteen object flag operations totaling 203 bytes. Evidence is in `research/object-flag596-operations.md`.

`reconstructed/cursor_readers.c` reconstructs five cursor readers totaling 88 bytes. Evidence is in `research/cursor-readers.md`.

`reconstructed/pair_record_operations.c` reconstructs two pair record operations totaling 65 bytes. Evidence is in `research/pair-record-operations.md`.

`reconstructed/type_five_accessors.c` reconstructs four type-five accessors totaling 81 bytes. Evidence is in `research/type-five-accessors.md`.

`reconstructed/high_object_operations.c` reconstructs five high object operations totaling 87 bytes. Evidence is in `research/high-object-operations.md`.

`reconstructed/scattered_object_operations.c` reconstructs six scattered object operations totaling 73 bytes. Evidence is in `research/scattered-object-operations.md`.

`reconstructed/byte_list_operations.c` reconstructs two byte-list operations. `reconstructed/byte_in_range.c` also contains the related `FindSpecialByte`; together these three operations total 97 bytes. Evidence is in `research/byte-list-operations.md`.

`reconstructed/guarded_object_operations.c` reconstructs three guarded object operations totaling 89 bytes. Evidence is in `research/guarded-object-operations.md`.

`reconstructed/tiny_object_methods.c` reconstructs four tiny object methods totaling 22 bytes. Evidence is in `research/tiny-object-methods.md`.

`reconstructed/tiny_initializers_constants.c` reconstructs six tiny initializers and three constant-result methods totaling 60 bytes. Evidence is in `research/tiny-initializers-constants.md`.

`reconstructed/tiny_value_methods.c` reconstructs one identity function and two tiny initializer methods totaling 23 bytes. Evidence is in `research/tiny-value-methods.md`.

`reconstructed/math_object_operations.c` reconstructs four math and object initialization operations totaling 149 bytes. Evidence is in `research/math-object-operations.md`.

`reconstructed/word_string_operations.c` reconstructs the word string search totaling 44 bytes. Evidence is in `research/word-string-operations.md`.

`reconstructed/range_backward_search.c` reconstructs the backward byte search totaling 61 bytes. Evidence is in `research/range-backward-search.md`.

`reconstructed/range_remainder_record.c` reconstructs the remainder record initializer totaling 43 bytes. Evidence is in `research/range-remainder-record.md`.

`reconstructed/bounded_length_operations.c` reconstructs three bounded byte/word length operations totaling 147 bytes. Evidence is in `research/bounded-length-operations.md`.

`reconstructed/word_string_copy_operations.c` reconstructs the append/copy word-string operations totaling 83 bytes. Evidence is in `research/word-string-copy-operations.md`.

`reconstructed/word_string_compare.c` reconstructs the 69-byte word-string comparison. Evidence is in `research/word-string-compare.md`.

`reconstructed/six_field_object.c` reconstructs three six-field object operations totaling 113 bytes. Evidence is in `research/six-field-object.md`.

`reconstructed/byte_range_swap.c` reconstructs the 45-byte byte-range swap. `reconstructed/record_field_write.c` reconstructs the 49-byte record field write. Evidence is in `research/small-memory-operations.md`.

`reconstructed/zero_man_operations.c` reconstructs the 29-byte three-dword zero predicate. `reconstructed/decimal_digit_store.c` reconstructs the 46-byte two-digit decimal store. `reconstructed/six_field_object.c` also includes the 22-byte zero initializer. Evidence is in `research/small-utility-operations.md`.

`reconstructed/three_field_object.c` reconstructs the 27-byte three-field object copy initializer. `reconstructed/word_packing_object.c` reconstructs two word-packing object methods totaling 49 bytes. Evidence is in `research/small-object-operations.md`.

`reconstructed/indexed_record_address.c`, `reconstructed/packed_dword_composition.c`, and `reconstructed/bit_position_split.c` reconstruct packed bit operations totaling 87 bytes. Evidence is in `research/packed-bit-operations.md`.

`reconstructed/byte_stream_word_write.c` reconstructs the 36-byte big-endian stream word write. `reconstructed/object_packed_byte_pair.c` reconstructs the 46-byte object packed byte-pair write. Evidence is in `research/object-byte-write-operations.md`.

`reconstructed/item_match_scan.c` reconstructs the 44-byte matching item count scan. `reconstructed/width_scaling.c` reconstructs the 43-byte width-scaling calculation as a C++ member function. Evidence is in `research/item-scan-operations.md`.

`reconstructed/memory_leaf_operations.c` reconstructs six small memory and object operations totaling 149 bytes. Evidence is in `research/memory-leaf-operations.md`.

`reconstructed/large_object_clear.c` reconstructs the 18-byte large object data clear. Evidence is in `research/large-object-clear.md`.

`reconstructed/counted_memory_operations.c` reconstructs four counted memory operations totaling 129 bytes. Evidence is in `research/counted-memory-operations.md`.

`reconstructed/even_byte_word_expansion.c` reconstructs the 65-byte even-byte word expansion. Evidence is in `research/even-byte-word-expansion.md`.

`reconstructed/object_string_leaf_operations.c` reconstructs four object and string leaf operations totaling 108 bytes. Evidence is in `research/object-string-leaf-operations.md`.

`reconstructed/conditional_copy_operations.c` reconstructs two conditional copy operations totaling 125 bytes. Evidence is in `research/conditional-copy-operations.md`.

`reconstructed/record_copy_operations.c` reconstructs three record copy operations totaling 142 bytes. Evidence is in `research/record-copy-operations.md`.

`reconstructed/rectangle_sort_operations.c` reconstructs two rectangle sort operations totaling 112 bytes. Evidence is in `research/rectangle-sort-operations.md`.

`reconstructed/string_intrinsic_operations.c` reconstructs two string intrinsic operations totaling 108 bytes. Evidence is in `research/string-intrinsic-operations.md`.

`reconstructed/strided_word_initializer.c` reconstructs the strided word initializer totaling 106 bytes. Evidence is in `research/strided-word-initializer.md`.

`reconstructed/object_node_scan.c` reconstructs the object node scan totaling 46 bytes. Evidence is in `research/object-node-scan.md`.

`reconstructed/object_threshold_update.c` reconstructs the object threshold update totaling 79 bytes. Evidence is in `research/object-threshold-update.md`.

`reconstructed/three_field_clear.c` reconstructs the three-field object clear totaling 15 bytes. Evidence is in `research/three-field-clear.md`.

`reconstructed/record_string_copy.c` reconstructs the record string copy totaling 108 bytes. Evidence is in `research/record-string-copy.md`.

`reconstructed/buffered_object_copy.c` reconstructs the buffered object copy totaling 73 bytes. Evidence is in `research/buffered-object-copy.md`.

`reconstructed/list_flag_update.c` reconstructs the list flag update totaling 41 bytes. Evidence is in `research/list-flag-update.md`.

`reconstructed/circular_word_delta.c` reconstructs the circular word delta totaling 53 bytes. Evidence is in `research/circular-word-delta.md`.

`reconstructed/digit_string_normalization.c` reconstructs two digit string normalizer copies totaling 134 bytes. Evidence is in `research/digit-string-normalization.md`.

`reconstructed/signed_byte_word_expansion.c` reconstructs the signed-byte word expansion totaling 30 bytes. Evidence is in `research/signed-byte-word-expansion.md`.

`reconstructed/guarded_object_copies.c` reconstructs two guarded object copies totaling 89 bytes. Evidence is in `research/guarded-object-copies.md`.

`reconstructed/adjust_pointer.c` reconstructs the 33-byte pointer adjustment. Evidence is in `research/adjust-pointer.md`.

`reconstructed/object_list_byte_search.c` reconstructs the 45-byte object-list byte search. Evidence is in `research/object-list-byte-search.md`.

`reconstructed/tiny_object_getters.c` reconstructs twelve tiny object dword getters totaling 54 bytes. Evidence is in `research/tiny-object-getters.md`.

`reconstructed/scalar_constant_stubs.c` reconstructs sixteen scalar constant-result stubs totaling 86 bytes. Evidence is in `research/scalar-constant-stubs.md`.

`reconstructed/small_ecx_object_operations.c` reconstructs five small ecx object operations totaling 59 bytes. Evidence is in `research/small-ecx-object-operations.md`.

`reconstructed/conditional_object_calculations.c` reconstructs two conditional object calculations totaling 45 bytes. Evidence is in `research/conditional-object-calculations.md`.

`reconstructed/indexed_word_pair_copy.c`, `reconstructed/indexed_word_pair_copy_duplicate.c`, and `reconstructed/indexed_word_pair_copy_second_duplicate.c` reconstruct three indexed word-pair copies totaling 117 bytes. Evidence is in `research/indexed-word-pair-copies.md`.

`reconstructed/indexed_record_word_pair.c` reconstructs the 50-byte indexed record word-pair copy. Evidence is in `research/indexed-record-word-pair.md`.

`reconstructed/bitstream_consume.c` reconstructs the 60-byte bitstream consume operation. Evidence is in `research/bitstream-consume.md`.

`reconstructed/vtable_pair_initializers.c` reconstructs two vtable-pair object initializers totaling 32 bytes. Evidence is in `research/vtable-pair-initializers.md`.

`reconstructed/fixed_memory_block_operations.c` reconstructs six fixed-memory zero-fill or copy operations totaling 128 bytes. Evidence is in `research/fixed-memory-block-operations.md`.

`reconstructed/global_countdown_operations.c` reconstructs three global countdown, flag-clearing, and zero-fill operations totaling 74 bytes. Evidence is in `research/global-countdown-operations.md`.

`reconstructed/ascending_strided_fills.c` reconstructs two ascending strided fills totaling 49 bytes. Evidence is in `research/ascending-strided-fills.md`.

`reconstructed/word_countdown_operation.c` reconstructs the 30-byte eight-word countdown operation. Evidence is in `research/word-countdown-operation.md`.

`reconstructed/simple_leaf_stubs.c` reconstructs 41 directly called empty or zero-return leaf functions totaling 47 bytes. Evidence is in `research/simple-leaf-stubs.md`.

`reconstructed/direct_global_leaf_operations.c` reconstructs five direct-global leaf operations totaling 88 bytes. Evidence is in `research/direct-global-leaf-operations.md`.

`reconstructed/global_word_initializers.c` reconstructs four global word and byte initializers totaling 103 bytes. Evidence is in `research/global-word-initializers.md`.

`reconstructed/global_sequence_initializers.c` reconstructs three global sequence and countdown operations totaling 83 bytes. Evidence is in `research/global-sequence-initializers.md`.

`reconstructed/bump32_allocator.c` reconstructs the 23-byte thirty-two-byte bump allocator. Evidence is in `research/bump32-allocator.md`.

`reconstructed/global_flag_operations.c` reconstructs two global flag-selection and counter operations totaling 96 bytes. Evidence is in `research/global-flag-operations.md`.

`reconstructed/global_list_scans.c` reconstructs two global record-scan and list-clear operations totaling 89 bytes. Evidence is in `research/global-list-scans.md`.

`reconstructed/linked_node_unlink.c` reconstructs the 50-byte linked node unlink operation. Evidence is in `research/linked-node-unlink.md`.

`reconstructed/global_block_initializers.c` reconstructs two fixed global block initializers totaling 114 bytes. Evidence is in `research/global-block-initializers.md`.

`reconstructed/bit_width_initializers.c` reconstructs two global record/bit-width initializers totaling 94 bytes. Evidence is in `research/bit-width-initializers.md`.

`reconstructed/object76_initializer.c` reconstructs the 74-byte multi-field object initializer at `0x0010b6f0`. Evidence is in `research/object76-initializer.md`.

`reconstructed/masked_high_bit_merge.c` reconstructs the 33-byte masked high-bit object field merge. Evidence is in `research/masked-high-bit-merge.md`.

`reconstructed/object_dword_initializer.c` reconstructs the 113-byte object dword initializer at `0x00120740`. Evidence is in `research/object-dword-initializer.md`.

`reconstructed/indexed_color_decode.c` reconstructs two duplicate 54-byte indexed color decoders totaling 108 bytes. Evidence is in `research/indexed-color-decode.md`.

`reconstructed/virtual_pair_invoke.c` reconstructs two duplicate 27-byte virtual method pair invocations totaling 54 bytes. Evidence is in `research/virtual-pair-invoke.md`.

`reconstructed/guarded_object_release.c` reconstructs two duplicate 24-byte guarded indirect object releases totaling 48 bytes. Evidence is in `research/guarded-object-release.md`.

`reconstructed/three_argument_forwarder.c` reconstructs two duplicate 24-byte three-argument forwarding thunks totaling 48 bytes. Evidence is in `research/three-argument-forwarder.md`.

`reconstructed/offset_object_release.c` reconstructs two duplicate 11-byte offset object release thunks totaling 22 bytes. Evidence is in `research/offset-object-release.md`.

`reconstructed/indexed_record_bit_test.c` reconstructs the 25-byte indexed record bit test at `0x00051370`. Evidence is in `research/indexed-record-bit-test.md`.

`reconstructed/indexed_mask_bit_result.c` reconstructs the 27-byte indexed mask bit result at `0x000c31e0`. Evidence is in `research/indexed-mask-bit-result.md`.

`reconstructed/simple_global_leaf_operations.c` reconstructs a 28-byte object record bit test and a 19-byte scaled mode byte store totaling 47 bytes. Evidence is in `research/simple-global-leaf-operations.md`.

`reconstructed/indexed_object_word_store.c` reconstructs the 35-byte indexed object word store at `0x000c4610`. Evidence is in `research/indexed-object-word-store.md`.

`reconstructed/encoded_string_measure.c` reconstructs the 35-byte encoded string measure at `0x00052490`. Evidence is in `research/encoded-string-measure.md`.

`reconstructed/group_bit_operations.c` reconstructs three indexed bit-group operations totaling 120 bytes. Evidence is in `research/group-bit-operations.md`.

`reconstructed/alternate_group_operations.c` reconstructs two alternate indexed group bit operations and a mode predicate totaling 129 bytes. Evidence is in `research/alternate-group-operations.md`.

`reconstructed/global_misc_operations.c` reconstructs three global/object leaf operations totaling 77 bytes. Evidence is in `research/global-misc-operations.md`.

`reconstructed/small_object_copy_operations.c` reconstructs three small object/global copy operations totaling 48 bytes. Evidence is in `research/small-object-copy-operations.md`.

`reconstructed/command_notify_operations.c` reconstructs two command notification operations totaling 65 bytes. Evidence is in `research/command-notify-operations.md`.

`reconstructed/direct_record_operations.c` reconstructs a command triple store and indexed record address calculation totaling 61 bytes. Evidence is in `research/direct-record-operations.md`.

`reconstructed/stream_leaf_operations.c` reconstructs a stream consume operation and low-bit mask predicate totaling 47 bytes. Evidence is in `research/stream-leaf-operations.md`.

`reconstructed/virtual_adapter_operations.c` reconstructs thirteen virtual adapter dispatches and a field getter totaling 199 bytes. Evidence is in `research/virtual-adapter-operations.md`.

`reconstructed/virtual_wrapper_operations.c` reconstructs three virtual wrapper operations totaling 87 bytes. Evidence is in `research/virtual-wrapper-operations.md`.

`reconstructed/vtable_leaf_operations.c` reconstructs four small vtable leaf operations totaling 25 bytes. Evidence is in `research/vtable-leaf-operations.md`.

`reconstructed/guarded_virtual_forwarders.c` reconstructs ten guarded virtual forwarders totaling 294 bytes. Evidence is in `research/guarded-virtual-forwarders.md`.

`reconstructed/small_guarded_virtual_forwarders.c` reconstructs five smaller guarded virtual forwarders totaling 129 bytes. Evidence is in `research/small-guarded-virtual-forwarders.md`.

`reconstructed/object_virtual_operations.c` reconstructs three object virtual operations totaling 111 bytes. Evidence is in `research/object-virtual-operations.md`.

`reconstructed/virtual_stream_consume.c` reconstructs a 56-byte virtual stream consume operation. Evidence is in `research/virtual-stream-consume.md`.

`reconstructed/table_lookup_operations.c` reconstructs an indexed table lookup and count getter totaling 90 bytes. Evidence is in `research/table-lookup-operations.md`.

`reconstructed/object_validation_marker.c` reconstructs a 59-byte object validation marker. Evidence is in `research/object-validation-marker.md`.

`reconstructed/conditional_object_getters.c` reconstructs three conditional object getters totaling 43 bytes. Evidence is in `research/conditional-object-getters.md`.

`reconstructed/bit_position_operations.c` reconstructs two bit position operations totaling 50 bytes. Evidence is in `research/bit-position-operations.md`.

`reconstructed/object_data_query.c` reconstructs a 51-byte object data query. Evidence is in `research/object-data-query.md`.

`reconstructed/child_flag_operations.c` reconstructs two child replacement methods and a flagged field copy totaling 112 bytes. Evidence is in `research/child-flag-operations.md`.

`reconstructed/stream_reset_operations.c` reconstructs a virtual stream read and inner object reset totaling 92 bytes. Evidence is in `research/stream-reset-operations.md`.

`reconstructed/direct_table_lookup.c` reconstructs a 33-byte direct table lookup. Evidence is in `research/direct-table-lookup.md`.

`reconstructed/biased_word_mixer.c` reconstructs a 72-byte biased word mixing loop. Evidence is in `research/biased-word-mixer.md`.

`reconstructed/image_info_builders.c` reconstructs 99- and 109-byte image information builders. Evidence is in `research/image-info-builder.md`.

`reconstructed/device_wrapper_operations.c` reconstructs three 26-byte device interface wrappers. Evidence is in `research/device-wrapper-operations.md`.

`reconstructed/checked_device_wrapper_operations.c` reconstructs six 50-byte checked device interface wrappers. Evidence is in `research/checked-device-wrappers.md`.

`reconstructed/device_handle_operations.c` reconstructs device-handle query, release, and invocation operations. Evidence is in `research/device-handle-operations.md`.

`reconstructed/empty_device_stubs.c` reconstructs three empty device-interface stubs. Evidence is in `research/empty-device-stubs.md`.

`reconstructed/reference_count_operations.c` reconstructs reference increment and release operations. Evidence is in `research/reference-count-operations.md`.

`reconstructed/duplicate_device_stubs.c` reconstructs duplicate empty and error-result device stubs. Evidence is in `research/duplicate-device-stubs.md`.

`reconstructed/device_interface_leaf_methods.c` reconstructs small device-interface field, empty, zero-result, and error-result methods. Evidence is in `research/device-interface-leaf-methods.md`.

`reconstructed/device_triple_invocations.c` reconstructs device invocations that copy or conditionally swap three-dword input records. Evidence is in `research/device-triple-invocations.md`.

`reconstructed/miscellaneous_leaf_methods.c` reconstructs miscellaneous empty and zero-result leaf methods. Evidence is in `research/miscellaneous-leaf-methods.md`.

`reconstructed/guarded_inner_invocation.c` reconstructs the guarded inner-object invocation and documents its direct tail-jump layout. Evidence is in `research/guarded-inner-invocation.md`.

`reconstructed/vector_difference_invocation.c` reconstructs the conditional-lane vector difference device invocation. Evidence is in `research/vector-difference-invocation.md`.

`reconstructed/indexed_word_device_invocation.c` reconstructs the validated indexed-word device invocation. Evidence is in `research/indexed-word-device-invocation.md`.

`reconstructed/vector_pair_device_invocation.c` reconstructs the conditional-lane vector pair device invocation. Evidence is in `research/vector-pair-device-invocation.md`.

`reconstructed/guarded_vector_device_invocation.c` reconstructs the optionally validated vector device invocation. Evidence is in `research/guarded-vector-device-invocation.md`.

`reconstructed/guarded_scalar_device_invocation.c` reconstructs the guarded scalar device invocation. Evidence is in `research/guarded-scalar-device-invocation.md`.

`reconstructed/paired_scalar_device_invocation.c` reconstructs the paired scalar device invocation. Evidence is in `research/paired-scalar-device-invocation.md`.

`reconstructed/object_vector_device_invocation.c` reconstructs the conditional-lane object vector device invocation. Evidence is in `research/object-vector-device-invocation.md`.

`reconstructed/vector_block_device_invocation.c` reconstructs the mode-dependent vector block device invocation. Evidence is in `research/vector-block-device-invocation.md`.

`reconstructed/range_checksum.c` reconstructs the 48-byte checksum loop at PC RVA `0x0009afb0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x0009afb0,0x0009afe0)`; evidence is in `research/range-checksum.md`. The original dword over-read and overlap-correction tail are preserved rather than replaced with a bounds-safe variant; the historical split remains unclaimed.

`reconstructed/object_byte_b0.c` reconstructs the 26-byte guarded byte setter at PC RVA `0x000da0d0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000da0d0,0x000da0ea)`; evidence is in `research/object-byte-b0.md`. The `+0x2f` object guard, `0xff` value sentinel, and `+0xb0` store are recorded without claiming the complete object layout or historical split.

`reconstructed/type_five_field_matches.c` reconstructs the 59-byte predicate at PC RVA `0x000de7b0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000de7b0,0x000de7eb)`; evidence is in `research/type-five-field-match.md`. The `+0x2b`, `+0xb2`, and signed `+0x2f` fields and three outcomes are recorded without claiming the complete object layout or historical split.

`reconstructed/object_list_counter.c` reconstructs the 35-byte object-list byte counter at PC RVA `0x000f21f0`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f21f0,0x000f2213)`; evidence is in `research/object-list-counter.md`. The unaligned `+0x881` head pointer, `+0x08` node link, `+0x2c` byte predicate, and `for`-loop codegen are recorded without claiming complete layouts or a historical split.

`reconstructed/object_bytes.c` reconstructs the 59-byte setter at PC RVA `0x000f2220`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f2220,0x000f225b)`; evidence is in `research/object-byte-setter.md`. The `+0x5ae` word, `+0x5bb`/`+0x5bc` bytes, and union temporary are recorded without claiming the complete object layout or historical split.

`reconstructed/byte_in_range.c` reconstructs the 21-byte predicate at PC RVA `0x000f5050`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f5050,0x000f5065)`; evidence is in `research/byte-range.md`. The inclusive `[2,0x11]` range and `int` result are recorded without claiming a historical split.

`reconstructed/object_list_byte_reset.c` reconstructs the 56-byte object-list byte reset at PC RVA `0x000f2520`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f2520,0x000f2558)`; evidence is in `research/object-list-byte-reset.md`. The zero-extended `+0xaf` comparison, `+0x7f` bit clear, `+0x14` flag clear, and list walk are recorded without claiming complete layouts or a historical split.

`reconstructed/object_item_scan.c` reconstructs the 74-byte ten-item scan at PC RVA `0x000f2840`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f2840,0x000f288a)`; evidence is in `research/object-item-scan.md`. The packed `0x52`-byte items, `+0x89d` target pointer, `+0xaf` target byte, and two failure blocks are recorded without claiming the complete object layout or historical split.

`reconstructed/indexed_item_scan.c` reconstructs the 63-byte indexed scan at PC RVA `0x000f7920`. The linked MSVC 4.2 probe is raw byte-exact over `[0x000f7920,0x000f795f)`; evidence is in `research/indexed-item-scan.md`. The packed items, `item-0x0c` id dword, `+0x24` source word, and indexed loop are recorded without claiming the complete object layout or historical split.

`reconstructed/masked_object_state_update.c` reconstructs the 67-byte masked object state update at PC RVA `0x00002e70`. The linked MSVC 4.2 `/O2 /MT` probe is raw byte-exact over `[0x00002e70,0x00002eb3)`; evidence is in `research/masked-object-state-update.md`.

`reconstructed/terrain_height.c` contains the semantic reconstruction of `SampleTerrainHeight` at PC RVA `0x0004e940`. It is deliberately not presented as a matching implementation: the pinned compiler probe is still 145/168 normalized instruction positions. Its evidence and reproducible compiler invocation are in `research/sample-terrain-height.md`.

`reconstructed/terrain_object_area.c` contains the two-scan-loop reconstruction of `UpdateTerrainObjectArea` at PC RVA `0x000bdd40`, including the final terrain-flush call. Its isolated probe is 184 instructions versus 186 reference instructions; the linked raw comparison and unresolved spans are in `research/update-terrain-object-area.md`. Neither file counts as final implementation coverage.

`reconstructed/global_memory_operations.c` preserves the byte-exact MSVC 4.2 diagnostic translation unit for 233 newly represented global-memory and small leaf operations totaling 5,315 reference bytes. Evidence is in `research/global-memory-operations.md` and the strict comparison report `research/global-setters-byteexact-report.json`. The spanning byte array is a probe-layout model, not a final source-layout claim; final data decomposition remains open.

The adjacent diagnostic exact sources remain in `research/`; their synthetic data and predecessors are not final source-layout evidence.

`reconstructed/linked_node_field_getter.c` reconstructs a linked node field getter. Evidence is in `research/linked-node-field-getter.md`.
`reconstructed/stream_transfer_operations.c` reconstructs two adjusted stream/object transfer operations and a stream reset operation totaling 146 bytes. Evidence is in `research/stream-transfer-operations.md`.
`reconstructed/indexed_mode_operations.c` reconstructs an indexed object predicate and object mode update totaling 105 bytes. Evidence is in `research/indexed-mode-operations.md`.
`reconstructed/object_relation_mask.c` reconstructs the 50-byte object relation mask test. Evidence is in `research/object-relation-mask.md`.
`reconstructed/type_word_lookup.c` reconstructs the 24-byte signed type word lookup. Evidence is in `research/type-word-lookup.md`.
`reconstructed/type_byte_lookup.c` reconstructs the 64-byte mode-dependent type byte lookup. Evidence is in `research/type-byte-lookup.md`.
`reconstructed/record_bit_operations.c` reconstructs two record bit operations totaling 101 bytes. Evidence is in `research/record-bit-operations.md`.
`reconstructed/scaled_mode_byte.c` reconstructs the 90-byte scaled mode byte calculation. Evidence is in `research/scaled-mode-byte.md`.
`reconstructed/mode_normalization_wrapper.c` reconstructs the 20-byte mode normalization wrapper. Evidence is in `research/mode-normalization-wrapper.md`.
`reconstructed/two_field_object_initializer.c` reconstructs the 16-byte two-field object constructor. Evidence is in `research/two-field-object-initializer.md`.
`reconstructed/mode_flag_translation.c` reconstructs the 50-byte mode flag translation. Evidence is in `research/mode-flag-translation.md`.
`reconstructed/guarded_global_value.c` reconstructs the 18-byte guarded global value getter. Evidence is in `research/guarded-global-value.md`.
`reconstructed/global_mode_dispatch.c` reconstructs the 27-byte global mode dispatch. Evidence is in `research/global-mode-dispatch.md`.
`reconstructed/single_argument_forwarder.c` reconstructs the 14-byte single-argument forwarder. Evidence is in `research/single-argument-forwarder.md`.
`reconstructed/mode_pair_forwarder.c` reconstructs the 16-byte adjacent mode-pair forwarder. Evidence is in `research/mode-pair-forwarder.md`.
`reconstructed/high_call_mode_pair_wrapper.c` reconstructs the 16-byte high-call mode-pair wrapper. Evidence is in `research/high-call-mode-pair-wrapper.md`.
`reconstructed/guarded_validation_wrapper.c` reconstructs the 21-byte guarded validation wrapper. Evidence is in `research/guarded-validation-wrapper.md`.
`reconstructed/alternate_single_argument_wrapper.c` reconstructs the 14-byte alternate single-argument wrapper. Evidence is in `research/alternate-single-argument-wrapper.md`.
`reconstructed/constant_thirteen_forwarders.c` reconstructs the two adjacent 11-byte constant-13 slot forwarders. Evidence is in `research/constant-thirteen-forwarders.md`.
`reconstructed/allocation_offset_wrappers.c` reconstructs the two adjacent 9-byte allocation-offset wrappers. Evidence is in `research/allocation-offset-wrappers.md`.
`reconstructed/drive_letter_helper.c` and `reconstructed/stream_state_constructor.c` reconstruct two self-contained helpers totaling 39 bytes. Evidence is in `research/small-self-contained-helpers.md`.
`reconstructed/explicit_virtual_forwarders.c` reconstructs three explicit-object virtual forwarders totaling 51 bytes. Evidence is in `research/explicit-virtual-forwarders.md`.
`reconstructed/stream_field_getter.c` reconstructs the 4-byte stream object field getter. Evidence is in `research/stream-field-getter.md`.
`reconstructed/nested_object_forwarders.c` reconstructs three nested-object forwarders totaling 42 bytes. Evidence is in `research/nested-object-forwarders.md`.
