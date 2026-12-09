typedef unsigned char BYTE;
typedef unsigned short WORD;

extern BYTE dta_58f150[];
#define WV(address) (*(WORD *)(dta_58f150+((address)-0x58f150)))
#define BV(address) (dta_58f150[(address)-0x58f150])
void *memset(void *,int,unsigned int);
#pragma intrinsic(memset)

long Initialize89cf06ByteSequence(void)
{
    long index;

    BV(0x89cf06)=0;
    for(index=0;index<10;index++)BV(0x89cf07+index)=(BYTE)index;
    return 0;
}

void Zero969bd2AndSetFlag(void)
{
    memset(dta_58f150+(0x969bd2-0x58f150),0,0x6f*4);
    BV(0x969bd7)|=0x10;
}

void Countdown89bc1e(void)
{
    if(WV(0x89bc1e)!=0){
        WV(0x89bc1e)--;
        if((short)WV(0x89bc1e)<=0)WV(0x89bc20)=0;
    }
}
