typedef unsigned char BYTE;
extern BYTE dta_58f150[];
typedef long (__stdcall *Indirect1)(void *);
#define FP1(address) (*(Indirect1 *)(dta_58f150+((address)-0x58f150)))
#define TABLE ((void **)(dta_58f150+(0x5e26c8-0x58f150)))
long InvokeFramedIndexed(long index)
{
 return FP1(0xd0c680)(TABLE[index]);
}
