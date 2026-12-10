typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) *(unsigned long *)(dta_58f150+((address)-0x58f150))
#define OBJ(address) *(void **)(dta_58f150+((address)-0x58f150))
typedef long (__cdecl *PairMethod)(unsigned long,long *,long);
#define PAIRTABLE (*(void ***)(dta_58f150+(0x5e0900-0x58f150)))
typedef long (__stdcall *External3)(long,long,long);
#define FP3(address) (*(External3 *)(dta_58f150+((address)-0x58f150)))
class DispatchObject {
public:
 virtual void Method0();virtual void Method1();virtual void Method2();virtual void Method3();
 virtual void Method4();virtual void Method5();virtual void Method6();virtual void Method7();
 virtual void Method8();virtual void Method9();virtual void MethodA();virtual void MethodB();
 virtual long Method30(long,long,long,long,long);
 virtual void MethodD();virtual void MethodE();virtual long Method3C(long,long,long,long,long);
};
#pragma pack(1)
struct ReleaseObject { unsigned long field0; unsigned long field4; unsigned long field8; };
#pragma pack()
long InvokeGlobalPairFirst(long value)
{
 long pair[2];
 ((PairMethod)PAIRTABLE[2])(DW(0x5e0904),pair,value);
 return pair[0];
}
long InvokeGlobalPairSecond(long value)
{
 long pair[2];
 ((PairMethod)PAIRTABLE[2])(DW(0x5e0904),pair,value);
 return pair[1];
}
long InvokeGlobalMethod30(long first,long second,long third,long fourth,long fifth)
{
 return ((DispatchObject *)OBJ(0xd05af0))->Method30(first,second,third,fourth,fifth);
}
long InvokeGlobalMethod3C(long first,long second,long third,long fourth,long fifth)
{
 return ((DispatchObject *)OBJ(0xd05af0))->Method3C(first,second,third,fourth,fifth);
}
void __fastcall ReleaseGuardedObjectField(ReleaseObject *object)
{
 if(object->field4!=0 && object->field8==0) {
  FP3(0xd0c6c8)(object->field0,1,0);
  object->field4=0;
 }
}
