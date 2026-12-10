typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define BB(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
void ResetRingFlag(unsigned char handle)
{
 long slot=handle*3;
 BB(0x89290d+slot*4)=0;
}
