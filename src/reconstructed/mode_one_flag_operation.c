typedef unsigned char BYTE;extern BYTE dta_58f150[];
#define DW(address) (*(unsigned long *)(dta_58f150+((address)-0x58f150)))
extern void SetOperationMode(long);
void InvokeMode1AndSetFlag(void)
{
 SetOperationMode(1);
 DW(0x895da8)|=0x4000000;
}
