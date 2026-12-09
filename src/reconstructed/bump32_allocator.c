typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define VLV(address) (*(volatile LONG *)(dta_58f150+((address)-0x58f150)))

BYTE *Allocate32ByteBlock(void)
{
    long index=VLV(0x59c288);
    long offset=index*32;

    index++;
    VLV(0x59c288)=index;
    return dta_58f150+(0x679348-0x58f150)+offset;
}
