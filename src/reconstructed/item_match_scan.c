#pragma pack(push, 1)
typedef struct ScanItem {
    unsigned char flags;
    unsigned char observed_gap[0x10];
    unsigned char byte_11;
    unsigned char tail[0x40];
} ScanItem;

typedef struct ObjectWithScanItems {
    unsigned char observed_prefix[0x74];
    ScanItem items[10];
} ObjectWithScanItems;
#pragma pack(pop)

long CountMatchingScanItems(ObjectWithScanItems *object,unsigned long value)
{
    long count=0;
    long remaining=10;
    ScanItem *item=object->items;

    while(remaining!=0){
        if((item->flags&1)!=0&&(unsigned long)item->byte_11==value)count++;
        item++;
        remaining--;
    }
    return count;
}
