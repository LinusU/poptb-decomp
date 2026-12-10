typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define BB(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
void StoreByteOverrides(BYTE first,BYTE second,BYTE third,short fourth)
{
 if(first!=0)BB(0x88f000)=first;
 if(second!=0)BB(0x88f001)=second;
 if(third!=0)BB(0x88f002)=third;
 if(fourth>=0)BB(0x88f003)=(BYTE)fourth;
}
