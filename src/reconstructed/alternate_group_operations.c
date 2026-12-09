typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))
#define BV(address) (*(BYTE *)(dta_58f150+((address)-0x58f150)))
#define WV(address) (*(WORD *)(dta_58f150+((address)-0x58f150)))

void SetAlternateGroupBit(long bit,long index)
{
    LV(0x96070a+index*56)|=1<<bit;
}

void ClearAlternateGroupBit(long bit,long index)
{
    LV(0x96070a+index*56)&=~(1<<bit);
    BV(0x96071e+index*56+bit)&=0xf0;
    BV(0x96071e+index*56+bit)&=0x0f;
}

BYTE AlternateModePredicate(long index)
{
    if(WV(0x5a80d0+index*62)==2&&(BV(0x89d17d)&1)==0)return 0;
    return 1;
}
