typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) (*(unsigned long *)(dta_58f150+((address)-0x58f150)))
#define DB(address) (*(BYTE *)(dta_58f150+((address)-0x58f150)))
extern void CommonModeOperation(void);
void SetMode38(void)
{
 DW(0x5cae8c)=0x26;
 DB(0x5cd2a0)=1;
 CommonModeOperation();
}
void SetMode39(void)
{
 DW(0x5cae8c)=0x27;
 CommonModeOperation();
}
void SetMode40(void)
{
 DW(0x5cae8c)=0x28;
 CommonModeOperation();
}
