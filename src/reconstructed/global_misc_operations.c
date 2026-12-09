typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(volatile LONG *)(dta_58f150+((address)-0x58f150)))

void CopyGlobalWord94(long object)
{
    long value=LV(0x5aa4fc);
    *(WORD *)(object+0x94)=(WORD)value;
}

void StoreModePresence(long object)
{
    *(LONG *)(object+0x28)=LV(0x5d54d0)!=0;
}

void UpdateGlobalCounter(void)
{
    long value=LV(0x5cae90);

    if(value==0) {
        value=LV(0x5ca850);
        LV(0x5cae90)=value;
        if(value<12)value=12;
    }
    LV(0x5cae90)=value;
    LV(0x68c6af)=value+1;
}
