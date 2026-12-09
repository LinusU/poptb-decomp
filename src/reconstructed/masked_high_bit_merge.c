typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))

void __fastcall MergeMaskedHighBits(LONG object,LONG unused,long value)
{
    long masked=*(LONG *)(object+0x24)&LV(0x5eb5bc);
    long encoded;

    value&=0xffff;
    encoded=value*0x4000000;
    *(LONG *)(object+0x24)=masked;
    *(LONG *)(object+0x24)=encoded+masked;
}
