typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) *(unsigned long *)(dta_58f150+((address)-0x58f150))
void InitializeDoubledGlobal(void)
{
 if(DW(0x68b69d)==0) {
  DW(0x68c6b7)=0;
  DW(0x68c6b3)=DW(0x5ca850)*2;
 }
}
