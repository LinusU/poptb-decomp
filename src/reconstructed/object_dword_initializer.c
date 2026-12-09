typedef long LONG;

void __fastcall InitializeObjectDwords(LONG object)
{
    long zero=0;

    *(LONG *)(object+0xd18)=1;
    *(LONG *)(object+0x121c)=zero;
    *(LONG *)(object+0x644)=zero;
    *(LONG *)(object+0x648)=zero;
    *(LONG *)(object+0x64c)=zero;
    *(LONG *)(object+0xd20)=zero;
    *(LONG *)(object+0xec)=zero;
    *(LONG *)(object+0xd1c)=zero;
    *(LONG *)(object+0x1218)=zero;
    *(LONG *)(object+0x6c0)=zero;
    *(LONG *)(object+0x6cc)=zero;
    *(LONG *)(object+0x6d0)=zero;
    *(LONG *)(object+0x6d4)=zero;
    *(LONG *)(object+0x6d8)=zero;
    *(LONG *)(object+0x6f0)=zero;
    *(LONG *)(object+0x6c4)=0x7f;
    *(LONG *)(object+0x6f4)=zero;
}
