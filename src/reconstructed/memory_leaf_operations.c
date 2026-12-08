#pragma pack(push, 1)
struct FiveByteRecord {
    unsigned long first;
    unsigned char second;
};
#pragma pack(pop)

void CopyFiveByteRecord(unsigned char *object,struct FiveByteRecord value)
{
    *(struct FiveByteRecord *)(object+0x10)=value;
}

void ZeroFortySixDwords(unsigned long *object)
{
    long index;

    for(index=0;index<0x2e;index++)object[index]=0;
}

void __stdcall FillNegativeVolume(unsigned long *object,long dimension)
{
    long index;

    if(dimension*dimension*dimension>0){
        for(index=0;index<dimension*dimension*dimension;index++)object[index]=0xffffffff;
    }
}

void ZeroObjectByteRange(unsigned char *object)
{
    long index;

    for(index=0;index<0x52;index++)object[0x8bf+index]=0;
}

unsigned char ObjectFlagPredicate(unsigned long *object,unsigned char value)
{
    unsigned char result=0;
    unsigned long flags=object[4];

    if((flags&0x80)==0&&((flags&0x800)==0||value!=result))result=1;
    return result;
}

void GuardedFloatStore(long guard,unsigned char *object,double value)
{
    if(guard!=0&&object!=0){
        *(unsigned long *)(object+8)|=1;
        *(float *)(object+0x28)=(float)value;
    }
}
