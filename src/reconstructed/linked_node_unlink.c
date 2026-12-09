typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))

void __fastcall UnlinkLinkedNode(LONG node)
{
    *(LONG *)(node+0x54)=0;
    if(node==LV(0x5d6c00))LV(0x5d6c00)=*(LONG *)(node+4);
    if(*(LONG *)(node+8)!=0)*(LONG *)(*(LONG *)(node+8)+4)=*(LONG *)(node+4);
    if(*(LONG *)(node+4)!=0)*(LONG *)(*(LONG *)(node+4)+8)=*(LONG *)(node+8);
}
