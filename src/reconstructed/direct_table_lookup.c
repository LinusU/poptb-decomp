struct TableOnly {
    unsigned char gap[8];
    unsigned long *table;
};

long __fastcall LookupTableOnly(TableOnly *object,int unused,unsigned long *output,unsigned long index,long unused2)
{
    unsigned long *table=object->table;
    unsigned long value;

    if(*table<index)return -1;
    value=table[index];
    *output=value+(unsigned long)table;
    return 0;
}
