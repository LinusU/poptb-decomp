#pragma pack(push, 1)
typedef struct ObjectWithWordScan {
    unsigned char observed_prefix[0x69];
    unsigned char count_69;
    unsigned short words_6a[12];
} ObjectWithWordScan;
#pragma pack(pop)

void StoreObjectWordScanCount(ObjectWithWordScan *object)
{
    int index;

    for (index = 0; index < 12; ++index) {
        if (!object->words_6a[index])
            break;
    }
    object->count_69 = (unsigned char)index;
}
