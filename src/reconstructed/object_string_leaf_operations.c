extern "C" char *strcpy(char *,const char *);
#pragma intrinsic(strcpy)

#pragma pack(push,1)
struct IndexedObject {
    unsigned char observed_prefix[0x2014];
    long values[1];
    long GetIndexedValue(long index);
};
#pragma pack(pop)

long IndexedObject::GetIndexedValue(long index)
{
    return values[index];
}

void WriteObjectByteA8AndFlag(unsigned char *object,unsigned char value)
{
    object[0xa8]=value;
    object[0x76]|=0x10;
}

void CopyStringBytes(char *destination,char *source)
{
    strcpy(destination,source);
}

void __fastcall InitializeHighObjectFields(long value,unsigned char *object)
{
    *(long *)(object+0x600)=value;
    *(long *)(object+0x508)=0;
    *(long *)(object+0x504)=0;
    *(long *)(object+0x500)=0;
    *(long *)(object+0x604)=0;
}
