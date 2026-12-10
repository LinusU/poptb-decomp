typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) (*(unsigned long *)(dta_58f150+((address)-0x58f150)))
typedef long (__stdcall *Indirect2)(long,long);
typedef long (__stdcall *Indirect4)(long,long,long,long);
#define FP2(address) (*(Indirect2 *)(dta_58f150+((address)-0x58f150)))
#define FP4(address) (*(Indirect4 *)(dta_58f150+((address)-0x58f150)))
struct ResultObject { long result; };
long InvokeIndirectFalse(long first,long second)
{
 return FP2(0xd0c794)(first,second)==0 ? -1:0;
}
long __stdcall InvokeOffsetPair(long value,long extra)
{
 return FP2(0xd0c724)((long)((BYTE *)value+0x7800),extra);
}
ResultObject *__fastcall InitializeExternalObject(ResultObject *object)
{
 object->result=FP4(0xd0c6d0)(0,1,1,0);
 return object;
}
