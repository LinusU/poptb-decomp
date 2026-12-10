typedef unsigned char BYTE;typedef unsigned short WORD;
extern BYTE dta_58f150[];
#define W(address) *(volatile WORD *)(dta_58f150+((address)-0x58f150))
#define B(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
long TestModeRange(void)
{
 if((short)W(0x89c6dd)>5&&(short)W(0x89c6dd)<0xb&&!(B(0x895dab)&1))
  return 1;
 return 0;
}
