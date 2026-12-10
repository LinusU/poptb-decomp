typedef unsigned char BYTE;
extern BYTE dta_58f150[];
struct Table256{unsigned long data[0x100];};
#define MEMD(address) *(unsigned long *)(dta_58f150+((address)-0x58f150))
void CopyTableStruct(Table256 *source)
{
 *(Table256 *)(dta_58f150+(0x98dfc0-0x58f150))=*source;
 MEMD(0x98df50)=(unsigned long)source;
}
