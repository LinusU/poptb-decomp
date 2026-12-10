typedef unsigned char BYTE;
extern BYTE dta_58f150[];
typedef long (__stdcall *Indirect1)(long);
#define FP1(address) (*(Indirect1 *)(dta_58f150+((address)-0x58f150)))
extern long LookupBoundedHelper(long);
long LookupBoundedObject(unsigned long value)
{
 if(value>=0x5e2440 && value<=0x5e26a0) {
  return LookupBoundedHelper(((long)(value-0x5e2440)>>5)+0x1c);
 }
 return FP1(0xd0c6f0)(value+0x20);
}
