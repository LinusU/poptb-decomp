typedef unsigned char BYTE;
extern BYTE dta_58f150[];
typedef long (__stdcall *Indirect1)(void *);
#define FP1(address) (*(Indirect1 *)(dta_58f150+((address)-0x58f150)))
struct IndirectObject { void *field0; };
long __fastcall InvokeObjectIndirect(struct IndirectObject *object)
{
 return FP1(0xd0c7a4)(object->field0);
}
