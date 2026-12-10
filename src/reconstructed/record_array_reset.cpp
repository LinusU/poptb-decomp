typedef unsigned char BYTE;typedef unsigned short WORD;
extern BYTE dta_58f150[];
#define BB(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
#define WV(address) *(WORD *)(dta_58f150+((address)-0x58f150))
void RecordArrayTarget(void);
void ResetRecordArray(void)
{
 BB(0x937aae)=0x1c;
 BB(0x937aaf)=0x0f;
 WV(0x937aa8)=0x93;
 BB(0x937ab0)=0x20;
 WV(0x937aac)=0x93;
 WV(0x937aaa)=0x93;
 RecordArrayTarget();
 unsigned char *entries=(unsigned char *)(dta_58f150+(0x937c46-0x58f150));
 for(long index=0;index<0xbea;index++)
  entries[index]=0;
 WV(0x96aa7c)=0;
}
