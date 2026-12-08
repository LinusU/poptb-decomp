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

int CountActiveObjectItems(ObjectWithItemSlots *object)
{
    int count;
    int index;

    count = 0;
    for (index = 0; index < 10; ++index) {
        if (object->items[index].flags & 1)
            ++count;
    }
    return count;
}
