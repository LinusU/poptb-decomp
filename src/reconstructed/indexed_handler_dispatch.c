typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) (*(unsigned long *)(dta_58f150+((address)-0x58f150)))
typedef void (*Handler)(void);
struct HandlerRecord { Handler handler; BYTE padding[28]; };
#define RECORDS ((struct HandlerRecord *)(dta_58f150+(0x5d9ca4-0x58f150)))
void DispatchIndexedHandler(void)
{
 Handler handler=RECORDS[DW(0x749cd8)].handler;
 if(handler!=0) handler();
}
