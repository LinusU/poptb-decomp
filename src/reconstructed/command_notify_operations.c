typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))

long NotifyModeCommand(long mode,long flag)
{
    if((mode==1||mode==0x1c||mode==0x39)&&flag)LV(0x5ddc84)=1;
    return 1;
}

long NotifyCommandFlag(long unused,long flag)
{
    if(flag!=0)LV(0x5ddc84)=1;
    return 1;
}
