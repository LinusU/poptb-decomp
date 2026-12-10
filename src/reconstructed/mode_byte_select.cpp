typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define BB(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
long SelectModeByte(unsigned short value)
{
 unsigned char mode=*(volatile BYTE *)&BB(0x6a9900);
 if(value<0x100&&mode==0xc)
  return 7;
 return mode;
}
