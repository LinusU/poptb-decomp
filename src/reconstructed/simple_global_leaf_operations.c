typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define BV(address) (*(BYTE *)(dta_58f150+((address)-0x58f150)))

long TestObjectRecordBit(long index)
{
    long result=0;

    if(BV(0x89a409+index*164)&1)result=3;
    return result;
}

void StoreScaledModeByte(long object)
{
    *(LONG *)(object+0x34)=(long)BV(0x895db4)<<9;
}
