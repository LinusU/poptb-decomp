struct TableVirtual {
    virtual long V0();virtual long V1();virtual long V2();virtual long V3();virtual long V4();virtual long V5();virtual long V6();virtual long V7();virtual long V8();virtual long V9();virtual long V10();virtual long V11();
    virtual long Method30(long value);
};

struct TableObject {
    unsigned char gap[8];
    unsigned long *table;
};

long __fastcall LookupTableEntry(TableObject *object,long unused,unsigned long *output,unsigned long index,long flag)
{
    if(*object->table<index)return -1;
    if(flag!=0&&((TableVirtual *)object)->Method30(flag)!=0)return -1;
    *output=object->table[index]+(unsigned long)object->table;
    return 0;
}

long __fastcall GetTableCount(TableObject *object)
{
    unsigned long *table=object->table;

    if(table!=0)return *table;
    return -1;
}
