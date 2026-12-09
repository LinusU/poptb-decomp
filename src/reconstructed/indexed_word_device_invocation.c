typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP4P(address) (*(long (__stdcall **)(long,long,long,long))(dta_58f150+((address)-0x58f150)))
#define TABLEWORD(index) (*(unsigned short *)(dta_58f150+(0x5e4c90-0x58f150)+2*(index)))
class IndexedWordDeviceObject {
 virtual long Method0();
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokeIndexedWord(long first,long second);
};
long IndexedWordDeviceObject::InvokeIndexedWord(long first,long second)
{
 if(Method0()!=0) {
  if(first>=0&&field4>=first&&second>=0&&second<=0x7f)
   return FP4P(0xd0c7dc)(handle,first,0,TABLEWORD(second))?-1:0;
 }
 return -1;
}
