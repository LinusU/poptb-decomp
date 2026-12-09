typedef unsigned char BYTE;
extern BYTE dta_58f150[];
typedef long (__stdcall *Indirect1)(void *);
#define FP1(address) (*(Indirect1 *)(dta_58f150+((address)-0x58f150)))


long ModeRangePredicate(void)
{
 long value=*(volatile long *)(dta_58f150+(0x89bc6a-0x58f150));
 if(value<9)
  goto zero;
 if(value>11)
  goto zero;
 goto one;
zero:
 return 0;
one:
 return 1;
}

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
