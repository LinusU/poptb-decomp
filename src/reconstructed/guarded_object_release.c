typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))
typedef void (__stdcall *ReleaseObjectFn)(long object);

void __fastcall ReleaseObjectReference(LONG object)
{
    LONG inner=*(LONG *)object;

    if(inner!=0) {
        ((ReleaseObjectFn)LV(0xd0c680))(inner);
    }
    *(LONG *)object=0;
}
