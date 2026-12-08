extern "C" void *memcpy(void*,const void*,unsigned int);
#pragma intrinsic(memcpy)
#pragma pack(push,1)
struct BufferedCopyObject {
    unsigned char padding[0x34];
    unsigned char *data;
    unsigned long position;
    unsigned long limit;
    int CopyFromBuffer(void *destination,unsigned long amount,unsigned long *copied);
};
#pragma pack(pop)
int BufferedCopyObject::CopyFromBuffer(void *destination,unsigned long amount,unsigned long *copied)
{
    unsigned long count=limit-position;
    if(count>=amount)count=amount;
    *copied=count;
    memcpy(destination,data+position,count);
    position+=*copied;
    return position>=limit;
}
