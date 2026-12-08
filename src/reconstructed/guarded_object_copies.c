void *memcpy(void *,const void *,unsigned int);
#pragma intrinsic(memcpy)

void CopyGuardedTenBytes(long guard,unsigned char *object,unsigned char *source)
{
    unsigned char *input=source;
    unsigned char *destination;
    if(guard==0||object==0)return;
    destination=object+0x5a;
    memcpy(destination,input,10);
    *(unsigned long *)(object+8)|=0x20;
}

void CopyGuardedEightBytes(long guard,unsigned char *object,unsigned char *source)
{
    unsigned char *input=source;
    unsigned char *destination;
    if(guard==0||object==0)return;
    destination=object+0x3c;
    memcpy(destination,input,8);
    *(unsigned long *)(object+8)|=0x200;
}
