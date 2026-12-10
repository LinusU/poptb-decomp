typedef unsigned char BYTE;typedef unsigned short WORD;
extern BYTE dta_58f150[];
#define VSW(address) ((long)(short)*(volatile WORD *)&*(WORD *)(dta_58f150+((address)-0x58f150)))
long ScaleByHalfWidth(long value)
{
 return (VSW(0x89c6d1)*value+(short)(VSW(0x89c6d1)/2))/0x10000;
}
