typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))

long IsGroupBitClear(long index,long bit)
{
    BYTE result=0;

    if(bit!=0) {
        if((LV(0x96071a+index*56)&(1<<(bit-1)))==0)result=1;
    }
    return result;
}

void ClearGroupBit(long index,long bit)
{
    LV(0x96071a+index*56)&=~(1<<(bit-1));
}

void SetGroupBit(long index,long bit)
{
    LV(0x96071a+index*56)|=1<<(bit-1);
}
