typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))

long TestIndexedMaskBit(BYTE index)
{
    long result=0;

    if(LV(0x96aa82)&(1<<index))result=4;
    return result;
}
