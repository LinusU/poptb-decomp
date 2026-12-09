typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define WV(address) (*(WORD *)(dta_58f150+((address)-0x58f150)))

void StoreIndexedObjectWord(long object)
{
    long index=*(LONG *)(object+0x24);
    long table=*(LONG *)(object+0x20);
    long value=*(LONG *)(table+index*532+0x20c);

    WV(0x89c6dd)=(WORD)value;
}
