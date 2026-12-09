typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) (*(unsigned long *)(dta_58f150+((address)-0x58f150)))
struct Record30 { unsigned short flags; BYTE padding[28]; };
#define RECORDS ((struct Record30 *)(dta_58f150+(0x5a219c-0x58f150)))
typedef long (__stdcall *Indirect2)(void *,long);
#define FP2(address) (*(Indirect2 *)(dta_58f150+((address)-0x58f150)))
unsigned long GetGlobalDword(void)
{
 return DW(0x59cd7c);
}
void ClearRecordBit(long index)
{
 RECORDS[index].flags &= 0xfeff;
}
long InvokeIndirectPair(void *object)
{
 return FP2(0xd0c7b0)(object,0);
}
