typedef unsigned char BYTE;
typedef unsigned long ULONG;

void ClearRecordBits(BYTE bit,long index)
{
    unsigned long offset=56*(unsigned long)index;
    *(ULONG *)(offset+0x0096070e)&=~(1<<bit);
    *(ULONG *)(offset+0x00960716)&=~(1<<bit);
    *(ULONG *)(offset+0x00960712)&=~(1<<bit);
}

typedef struct BitRecord {
    BYTE gap[0x0c];
    ULONG first;
    ULONG middle;
    ULONG last;
    BYTE tail[0x38-0x1a];
} BitRecord;

#define BIT_RECORDS ((BitRecord *)0x00960702)

void SetRecordBit(BYTE bit,long index,BYTE use_last)
{
    ULONG mask=1<<bit;
    if(use_last!=0)BIT_RECORDS[index].last|=mask;
    else BIT_RECORDS[index].middle|=mask;
}
