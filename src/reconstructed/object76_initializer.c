typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

void InitializeObject76Fields(LONG object,LONG value68,LONG value70,short value72,LONG value78,LONG value74,BYTE value7b,BYTE value7d)
{
    *(LONG *)(object+0x68)=value68;
    *(WORD *)(object+0x70)=(WORD)value70;
    *(WORD *)(object+0x72)=(WORD)value72;
    *(WORD *)(object+0x78)=(WORD)value78;
    *(WORD *)(object+0x76)=2;
    *(WORD *)(object+0x74)=(WORD)value74;
    *(BYTE *)(object+0x7b)=value7b;
    *(BYTE *)(object+0x7d)=value7d;
    *(LONG *)(object+0x6c)=((long)value72)<<8;
}
