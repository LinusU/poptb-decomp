typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))
typedef void (__stdcall *ReleaseObjectFn)(long object);

void __fastcall ReleaseObjectField12(LONG object)
{
    ((ReleaseObjectFn)LV(0xd0c6b8))(object+0x0c);
}
