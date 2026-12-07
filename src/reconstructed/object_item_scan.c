/*
 * Byte-exact reconstruction of the ten-item object scan at PC RVA 0x000f2840.
 * Only the observed item array, pointer field and target byte are modeled; this
 * is not a claim about the complete containing object layout.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/object-item-scan.md.
 */
#pragma pack(push, 1)
typedef struct ObjectItem {
    unsigned char flags;
    unsigned char gap_01[0x0e];
    unsigned char byte_0f;
    unsigned char gap_10;
    unsigned char byte_11;
    unsigned char tail[0x40];
} ObjectItem;

typedef struct ObjectItemScan {
    unsigned char prefix[0x74];
    ObjectItem items[10];
    unsigned char gap_3a8[0x89d - 0x3a8];
    void *target_89d;
} ObjectItemScan;
#pragma pack(pop)

int ScanObjectItems(ObjectItemScan *object)
{
    unsigned char *target = (unsigned char *)object->target_89d;
    int index = 0;

    if (target == 0)
        goto no_target;
    if (target[0xaf] != 0)
        goto no_target;

    for (; index < 10; ++index) {
        ObjectItem *item = &object->items[index];
        if ((item->flags & 1) && item->byte_11 == 0x14 &&
            item->byte_0f != 0)
            goto matched_item;
    }
    return 1;

matched_item:
    return 0;
no_target:
    return 0;
}
