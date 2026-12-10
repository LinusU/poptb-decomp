typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) *(unsigned long *)(dta_58f150+((address)-0x58f150))
#define OBJ(address) *(void **)(dta_58f150+((address)-0x58f150))
#pragma pack(1)
struct InnerObject;
struct ResultSlot;
typedef long (__stdcall *UnaryMethod)(InnerObject *);
typedef long (__stdcall *PairMethod)(void *,void *);
typedef long (__stdcall *TripleMethod)(void *,long,long);
struct UnaryTable { void *slots[2]; UnaryMethod method8; };
struct PairTable { void *slots[2]; PairMethod method8; };
struct TripleTable { void *slots[0x17]; TripleMethod method5c; };
struct InnerObject { UnaryTable *table; };
struct FieldObject { unsigned char padec[0xec]; InnerObject *fieldec; };
struct PairInner { PairTable *table; };
class OuterObject { public: PairTable *table; void StoreMethod8Result(void *inner,ResultSlot *slot); };
struct ResultSlot { unsigned long field0; unsigned long field4; void *field8; };
struct TripleInner { TripleTable *table; };
struct RootObject { unsigned char pad648[0x648]; TripleInner *field648; };
#pragma pack()
void __fastcall ReleaseFieldEC(FieldObject *object)
{
 InnerObject *inner=object->fieldec;
 if(inner!=0) {
  inner->table->method8(inner);
  object->fieldec=0;
 }
}
void OuterObject::StoreMethod8Result(void *inner,ResultSlot *slot)
{
 if(slot!=0) {
  long result=table->method8(inner,slot);
  if(result!=0) slot->field8=(void *)result;
 }
}
void ReleaseGlobalObject(void)
{
 if(OBJ(0x59df74)!=0) {
  InnerObject *inner=(InnerObject *)OBJ(0x59df74);
  inner->table->method8(inner);
  OBJ(0x59df74)=0;
 }
}
long InvokeRootMethod5C(long first,long second)
{
 RootObject *root=(RootObject *)OBJ(0xafc2f4);
 TripleInner *inner=root->field648;
 return inner->table->method5c(inner,first,second);
}
