typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))

void StoreByteA0IfValid(long object,BYTE value)
{
    if(value!=0xff)*(BYTE *)(object+0xa0)=value;
}

void LoadGlobalIntoField30(long object)
{
    *(LONG *)(object+0x30)=LV(0x5d54c8);
}

void StoreField30IntoGlobal(long object)
{
    LV(0x5d54c8)=*(LONG *)(object+0x30);
}
