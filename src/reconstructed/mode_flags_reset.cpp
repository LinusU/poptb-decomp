typedef unsigned char BYTE;
typedef unsigned short WORD;
extern BYTE dta_58f150[];
#define VBB(address) *(volatile BYTE *)(dta_58f150+((address)-0x58f150))
#define VWV(address) *(volatile WORD *)(dta_58f150+((address)-0x58f150))

void ResetModeFlags(unsigned char value)
{
 VBB(0x969e99)=0;
 VBB(0x969e98)=0;
 VBB(0x969e97)|=1;
 VWV(0x89c6e3)=0;
 VBB(0x969e97)|=value;
 VBB(0x969e94)=1;
 VBB(0x969e9c)=0;
}
