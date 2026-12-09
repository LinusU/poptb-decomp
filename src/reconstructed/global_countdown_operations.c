void *memset(void *,int,unsigned int);
#pragma intrinsic(memset)

void CountdownSixPositiveBytes(void)
{
    long index;

    for(index=0;index<6;index++){
        signed char value=*(signed char *)(0x89d168+index);
        if(value>0)*(signed char *)(0x89d168+index)=value-1;
    }
}

void ClearStridedFlagRecords(void)
{
    unsigned char *record=(unsigned char *)0x8a03e4;
    long count=0x4000;

    do{
        *(unsigned long *)record&=~4UL;
        record+=0x10;
        record[-2]&=~0xf;
        *(unsigned short *)(record-8)&=0x3ff;
        count--;
    }while(count!=0);
}

void ZeroTenBytesAt89798d(void)
{
    memset((void *)0x89798d,0,10);
}
