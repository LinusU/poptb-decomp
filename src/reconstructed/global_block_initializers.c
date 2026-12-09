typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))
#define WV(address) (*(WORD *)(dta_58f150+((address)-0x58f150)))
void *memset(void *,int,unsigned int);
#pragma intrinsic(memset)

void Initialize98f650Blocks(void)
{
    memset(dta_58f150+(0x98f650-0x58f150),0,0x40*4+1);
    WV(0x98f748)=1;
    WV(0x98f74a)=1;
    LV(0x98f70a)=-1;
    LV(0x98f70e)=-1;
}

void Initialize897681Blocks(void)
{
    LONG start;
    LONG end;

    memset(dta_58f150+(0x897681-0x58f150),0,0xc0*4);
    memset(dta_58f150+(0x897381-0x58f150),0,0xc0*4);
    start=LV(0x897379);
    end=LV(0x89737d);
    LV(0x897691)=start;
    LV(0x897695)=end;
    LV(0x89768d)=end-start;
}
