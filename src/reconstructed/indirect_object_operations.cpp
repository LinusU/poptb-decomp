typedef unsigned char BYTE;
extern BYTE dta_58f150[];
typedef long (__stdcall *Indirect4)(long,long,long,long);
typedef long (__stdcall *Indirect3)(long,long,long);
typedef long (__stdcall *Indirect1)(void *);
#define FP4(address) (*(Indirect4 *)(dta_58f150+((address)-0x58f150)))
#define FP3(address) (*(Indirect3 *)(dta_58f150+((address)-0x58f150)))
#define FP1(address) (*(Indirect1 *)(dta_58f150+((address)-0x58f150)))
struct InnerObject;
typedef long (__stdcall *InnerMethod)(InnerObject *);
struct InnerVtable { void *method0; void *method1; InnerMethod method2; };
struct InnerObject { InnerVtable *vtable; };
#pragma pack(1)
struct OuterObject { BYTE padding[0x4c]; InnerObject *inner; };
struct ReleaseObject { BYTE padding[0x14]; void *field14; };
#pragma pack()
long InvokeIndirectConstant(long value)
{
 return FP4(0xd0c7a0)(value,0,0,1);
}
long InvokeIndirectQuad(long first,long second,long third)
{
 return FP4(0xd0c7a0)(first,second,0,third);
}
long InvokeIndirectBoolean(long first,long second)
{
 return FP3(0xd0c5f8)(first,second,0)==0 ? -1:0;
}
long ReleaseInnerObject(OuterObject *object)
{
 InnerObject *inner=object->inner;
 inner->vtable->method2(inner);
 object->inner=0;
 return 0;
}
void __fastcall ReleaseField14(ReleaseObject *object)
{
 void *value=object->field14;
 if(value!=0) {
  FP1(0xd0c918)(value);
  object->field14=0;
 }
}
