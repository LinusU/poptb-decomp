typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) *(unsigned long *)(dta_58f150+((address)-0x58f150))
struct DispatchObject { long Method(); };
long InvokeGuardedObject(void)
{
 if(DW(0xd059b0)!=0) return ((DispatchObject *)DW(0xd059b0))->Method();
 return 0;
}
