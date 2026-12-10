typedef unsigned char BYTE;typedef unsigned short WORD;
extern BYTE dta_58f150[];
#define WV(address) *(WORD *)(dta_58f150+((address)-0x58f150))
void TripleWordTarget(void);
void InitializeTripleWords(void)
{
 WV(0x937aa8)=0x93;
 WV(0x937aac)=0x93;
 WV(0x937aaa)=0x93;
 TripleWordTarget();
}
