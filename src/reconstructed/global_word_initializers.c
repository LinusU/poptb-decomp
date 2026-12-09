typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define WV(address) (*(WORD *)(dta_58f150+((address)-0x58f150)))
#define BV(address) (dta_58f150[(address)-0x58f150])

void Initialize895dceBytes(void)
{
    WV(0x895dce)=0x100;
    BV(0x895dd1)=BV(0x895dd0);
    BV(0x895dd2)=BV(0x895dd0);
}

void ClearConditionalWordPair(void)
{
    long flag=BV(0x89c663)&0x40;

    WV(0x87cace)=0;
    if(flag==0)WV(0x87cac2)=0;
}

void Clear8922FlagsAndThreeWords(void)
{
    WORD zero=0;

    WV(0x8922ee)&=0xfffe;
    WV(0x8922f2)=zero;
    WV(0x8922f0)=zero;
    WV(0x8922ec)=zero;
}

void Clear8922FlagsAndTwoWords(void)
{
    WORD zero=0;

    WV(0x8922ee)&=0xfffd;
    WV(0x892397)=zero;
    WV(0x892395)=zero;
}
