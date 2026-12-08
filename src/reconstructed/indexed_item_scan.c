/*
 * Byte-exact reconstruction of the indexed ten-item scan at PC RVA 0x000f7920.
 * Only the observed item array and the dword immediately before each item are
 * modeled; this is not a claim about the complete containing object layout.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/indexed-item-scan.md.
 */
#pragma pack(push, 1)
typedef struct IndexedItemFlags {
    unsigned char flags;
    unsigned char gap_01[0x10];
    unsigned char byte_11;
    unsigned char tail[0x40];
} IndexedItemFlags;

typedef struct IndexedItemObject {
    unsigned char prefix[0x74];
    IndexedItemFlags items[10];
} IndexedItemObject;
#pragma pack(pop)

int FindIndexedItem(IndexedItemObject *object, long source)
{
    int index;

    for (index = 0; index < 10; ++index) {
        IndexedItemFlags *item = &object->items[index];
        if ((item->flags & 1) && item->byte_11 == 0x11 &&
            *(unsigned long *)((unsigned char *)item - 0x0c) ==
                *(unsigned short *)(source + 0x24))
            return 1;
    }
    return 0;
}
