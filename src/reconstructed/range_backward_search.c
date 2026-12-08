struct RangeRecordObject {
    unsigned char gap[4];
    unsigned long count;
    unsigned char *base;
    long FindByteBackward(unsigned char *value,unsigned long limit);
    unsigned long FindStringBackward(unsigned long text,unsigned long limit);
    unsigned long *InitializeRecord(unsigned long *out,unsigned long limit);
    unsigned long *InitializeRemainderRecord(unsigned long *out,unsigned long limit);
};

long RangeRecordObject::FindByteBackward(unsigned char *value,unsigned long limit)
{
    unsigned char needle=*value;
    if(needle!=0&&count!=0){
        unsigned long index=count;
        unsigned char *first=base;
        index--;
        if(limit>index){
        }else index=limit;
        unsigned char *cursor=first+index;
        while(cursor>=first){
            if(*cursor==needle)return (long)(cursor-first);
            cursor--;
        }
    }
    return -1;
}
