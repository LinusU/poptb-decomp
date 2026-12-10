typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) *(long *)(dta_58f150+((address)-0x58f150))
void InitializePointerArray(void)
{
 DW(0x890378)=0x8e04db;
 DW(0x890384)=0x937a98;
 DW(0x89037c)=0x8e04db;
 DW(0x89038c)=0x937a98;
 DW(0x890388)=0x930ab8;
 DW(0x890380)=0x930ab8;
 long value=0x8e0428;
 long *entry=(long *)0x890390;
 while(entry<(long *)0x8922d0) {
  *entry=value;
  entry++;
  value+=0xb3;
 }
 DW(0x890390)=0;
}
