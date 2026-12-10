typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define BB(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
#define DW(address) *(unsigned long *)(dta_58f150+((address)-0x58f150))
extern void DispatchPeriodicRecord(void);
void CheckPeriodicRecord(void)
{
 if(BB(0x89d17c)&0x20) {
  unsigned long interval=(DW(0x96aa92)-DW(0x89d188))/12;
  if(interval==0)DispatchPeriodicRecord();
 }
}
