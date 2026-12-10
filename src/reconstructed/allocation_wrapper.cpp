typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define NewMode *(long *)(dta_58f150+(0x5e34b4-0x58f150))
void *AllocateWithNewHandler(unsigned long size,long useNewHandler);
void *Allocate(unsigned long size)
{
 return AllocateWithNewHandler(size,NewMode);
}
