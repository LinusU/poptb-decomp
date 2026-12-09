typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))
#define BV(address) (dta_58f150[(address)-0x58f150])

long SelectFlagValue96ead4(void)
{
    long value=0x3c;

    if((BV(0x96ead4)&1)!=0)value=0x18;
    if((BV(0x96ead4)&4)!=0)value=0x14;
    if((BV(0x96ead4)&2)!=0)value=0xe;
    return value;
}

void UpdateSaturatingCounter96a85c(void)
{
    if((BV(0x89c661)&2)==0&&(BV(0x96a860)&1)!=0&&LV(0x96a85c)>0){
        long value=LV(0x96a85c)-LV(0x96a864);
        if(value<0)value=0;
        LV(0x96a85c)=value;
    }
}
