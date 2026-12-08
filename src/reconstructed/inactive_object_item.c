#pragma pack(push, 1)
typedef struct ObjectItemSlot {
    unsigned char flags;
    unsigned char observed_tail[0x51];
} ObjectItemSlot;

typedef struct ObjectWithItemSlots {
    unsigned char observed_prefix[0x74];
    ObjectItemSlot items[10];
} ObjectWithItemSlots;
#pragma pack(pop)

int FindInactiveObjectItem(ObjectWithItemSlots *object)
{
    int index;

    for (index = 0; index < 10; ++index) {
        if (!(object->items[index].flags & 1))
            return index;
    }
    return -1;
}
