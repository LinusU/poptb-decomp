typedef unsigned char BYTE;
extern BYTE dta_58f150[];
typedef long (__stdcall *External2)(long,void *);
#define FP2(address) (*(External2 *)(dta_58f150+((address)-0x58f150)))
#pragma pack(1)
struct HandleObject { long handle; void *context; };
struct InnerObject;
typedef long (__stdcall *MethodPair)(InnerObject *,long);
typedef long (__stdcall *MethodUnary)(void *,long);
struct PairTable { void *slots[0x20]; MethodPair method80; };
struct InnerObject { PairTable *table; };
struct NotifyRecord { unsigned char pad18[0x18]; long field18; unsigned char pad4c[0x30]; InnerObject *field4c; };
struct UnaryTable { void *slots[0x20]; MethodUnary method80; };
struct ResultObject { UnaryTable *table; };
#pragma pack()
void __fastcall ReleaseExternalHandle(HandleObject *object)
{
 if(object->handle!=-1) {
  FP2(0xd0c924)(object->handle,object->context);
  object->handle=-1;
 }
}
void NotifyInnerObject(NotifyRecord *record)
{
 InnerObject *inner=record->field4c;
 inner->table->method80(inner,0);
 record->field18=0;
}
long InvokeTableResult(ResultObject *object)
{
 long result=object->table->method80(object,0);
 return result&(result?-1:0);
}
