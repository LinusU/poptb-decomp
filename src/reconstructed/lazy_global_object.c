typedef unsigned char BYTE;extern BYTE dta_58f150[];
#define DB(address) (*(BYTE *)(dta_58f150+((address)-0x58f150)))
extern void InitializeGlobalObject(void);
BYTE *GetGlobalObject(void)
{
 if(DB(0x5e05e8)==0) InitializeGlobalObject();
 return (BYTE *)0x5e05e8;
}
