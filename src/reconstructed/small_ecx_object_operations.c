struct ObjectFields14And18 {
    unsigned char gap[0x14];
    unsigned long field14;
    unsigned long field18;
};
struct IndexedTableObject {
    unsigned char gap[0x28];
    unsigned long table;
};
struct ObjectDword11c4 {
    unsigned char gap[0x11c4];
    unsigned long field;
};
struct ObjectByte782c {
    unsigned char gap[0x782c];
    unsigned char value;
};

unsigned long __fastcall GetObjectField18Minus14(struct ObjectFields14And18 *object)
{
    return object->field18-object->field14;
}

void __fastcall ZeroObjectDword11c4(struct ObjectDword11c4 *object)
{
    object->field=0;
}

long __fastcall StoreValueAndReturnZero(long value,long unused,long *output)
{
    (void)unused;
    *output=value;
    return 0;
}

void __fastcall SetObjectByte782c(struct ObjectByte782c *object)
{
    object->value=3;
}
unsigned long __fastcall GetIndexedTableBit1(struct IndexedTableObject *object,long unused,long index)
{
    (void)unused;
    return (*(unsigned long *)(object->table+(index<<4))&2)>>1;
}

