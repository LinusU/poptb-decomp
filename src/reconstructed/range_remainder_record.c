struct RangeRecordObject {
    unsigned char gap[4];
    unsigned long count;
    unsigned long next;
    long FindByteBackward(unsigned char *value,unsigned long limit);
    unsigned long FindStringBackward(unsigned long text,unsigned long limit);
    unsigned long *InitializeRecord(unsigned long *out,unsigned long limit);
    unsigned long *InitializeRemainderRecord(unsigned long *out,unsigned long limit);
};

unsigned long *RangeRecordObject::InitializeRemainderRecord(unsigned long *out,unsigned long limit)
{
    unsigned long used;
    unsigned long remaining=count;
    used=remaining<limit?remaining:limit;
    remaining-=used;
    out[0]=0x591b38;
    out[2]=next+used;
    out[1]=remaining;
    return out;
}
