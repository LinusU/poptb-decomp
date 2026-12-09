typedef unsigned char BYTE;
extern BYTE dta_58f150[];
typedef long (__stdcall *Indirect1)(void *);
#define FP1(address) (*(Indirect1 *)(dta_58f150+((address)-0x58f150)))

long InvokeIndirectBoolean(void *value)
{
 long result=FP1(0xd0c7a4)(value);
 return (unsigned long)result<1 ? -1 : 0;
}

struct TailVirtual {
 virtual void M0();
 virtual void M1();
};
void TailVirtual1(TailVirtual *object)
{
 object->M1();
}
