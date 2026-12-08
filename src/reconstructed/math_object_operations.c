extern "C" void InitializeObjectMode(unsigned char *object,unsigned long value,unsigned long callback)
{
    *(unsigned long *)(object+0x5c)=value;
    if(callback==0){
        *(unsigned long *)(object+0x50)=callback;
        *(unsigned long *)(object+0x50)=0x54c2c0;
    }else{
        *(unsigned long *)(object+0x50)=callback;
    }
    *(unsigned long *)(object+0x4c)=0;
    *(unsigned long *)(object+0x140)=0;
}
extern "C" long __stdcall ClampPackedCoordinate(long value)
{
    if(value<=0x7fff)return value;
    if(value>=0x18000)return value;
    if(value<0x10000)return 0x7fff;
    return 0x8000;
}
extern "C" int AddEndOverflow(unsigned long left,unsigned char *right,unsigned char **end)
{
    int overflow=0;
    unsigned char *result=right+left;
    if((unsigned long)left>(unsigned long)result||(unsigned long)right>(unsigned long)result)overflow=1;
    *(unsigned long *)end=(unsigned long)result;
    return overflow;
}
struct RangeRecordObject {
    unsigned char gap[4];
    unsigned long count;
    unsigned long next;
    unsigned long FindByteBackward(unsigned long byte,unsigned long limit);
    unsigned long FindStringBackward(unsigned long text,unsigned long limit);
    unsigned long *InitializeRecord(unsigned long *out,unsigned long limit);
    unsigned long *InitializeRemainderRecord(unsigned long *out,unsigned long limit);
};
unsigned long *RangeRecordObject::InitializeRecord(unsigned long *out,unsigned long limit)
{
    unsigned long count=this->count;
    if(limit<=count)count=limit;
    out[0]=0x591b38;
    out[2]=next;
    out[1]=count;
    return out;
}
