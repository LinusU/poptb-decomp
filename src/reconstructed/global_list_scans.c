typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))
#define VWV(address) (*(volatile WORD *)(dta_58f150+((address)-0x58f150)))
#define VBV(address) (*(volatile BYTE *)(dta_58f150+((address)-0x58f150)))

void Scan5a8ab8RecordBits(void)
{
    BYTE *record=dta_58f150+(0x5a8ab8-0x58f150);

    VWV(0x895d9e)=0;
    if((VBV(0x5a8ae4)&2)==0){
        do{
            VWV(0x895d9e)++;
            record+=0x34;
        }while((*(LONG *)(record+0x2c)&2)==0);
    }
}

void ClearTwoListsWord35Bit0(void)
{
    LONG node;

    node=LV(0x890324);
    while(node!=0){
        *(WORD *)(node+0x35)&=0xfffe;
        node=*(LONG *)(node+4);
    }

    node=LV(0x890330);
    while(node!=0){
        *(WORD *)(node+0x35)&=0xfffe;
        node=*(LONG *)(node+4);
    }
}
