void *memcpy(void *,const void *,unsigned int);
void *memset(void *,int,unsigned int);
unsigned int strlen(const char *);
#pragma intrinsic(memcpy,memset,strlen)

#pragma pack(push,1)
struct ByteCopyObject {
    unsigned char observed_prefix_0[4];
    unsigned char *source;
    unsigned char observed_prefix_8[4];
    unsigned long count;
    unsigned char observed_prefix_10[8];
    unsigned char *destination;
    unsigned long advance;
};
#pragma pack(pop)

void __fastcall CopyObjectBytes(struct ByteCopyObject *object)
{
    memcpy(object->destination,object->source,object->count);
    object->destination+=object->advance;
}

long __stdcall ByteStringLength(char *text)
{
    return strlen(text);
}

void *CountedMemoryCopy(void *unused,void *destination,const void *source,unsigned long count)
{
    return memcpy(destination,source,count);
}

void *CountedMemoryFill(void *unused,void *destination,int value,unsigned long count)
{
    return memset(destination,value,count);
}
