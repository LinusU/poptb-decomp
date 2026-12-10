typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) (*(unsigned long *)(dta_58f150+((address)-0x58f150)))
typedef long (__stdcall *Indirect1)(void *);
#define FP1(address) (*(Indirect1 *)(dta_58f150+((address)-0x58f150)))
typedef void (*Handler)(void);
#pragma pack(1)
struct HandlerRecord24 { Handler handler; BYTE padding[20]; };
struct VtableObject { void *vtable; };
struct DispatchPair {
 BYTE padding[0x24];
 long (*method)(void *,long);
 void *field28;
};
#pragma pack()
#define RECORDS24 ((struct HandlerRecord24 *)(dta_58f150+(0x5da03c-0x58f150)))
void DispatchRecord24(void)
{
 Handler handler=RECORDS24[DW(0x749cec)].handler;
 if(handler!=0) handler();
}
void __fastcall InitializeVtableObject(VtableObject *object)
{
 object->vtable=(void *)0x594388;
 FP1(0xd0c6f8)((BYTE *)object+0x78);
}
long InvokeDispatchPair(long value,DispatchPair *object)
{
 return object->method(object->field28,value);
}
