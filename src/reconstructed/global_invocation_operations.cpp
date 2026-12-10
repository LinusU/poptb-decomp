typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define OBJ(address) *(void **)(dta_58f150+((address)-0x58f150))
typedef long (__stdcall *External2)(long,long);
#define FP2(address) (*(External2 *)(dta_58f150+((address)-0x58f150)))
class DispatchObject {public:virtual long Method0(long,long,long,long);};
long InvokeGlobalMethod0(long first,long second,long third,long fourth)
{
 return ((DispatchObject *)OBJ(0xd05af0))->Method0(first,second,third,fourth);
}
long InvokeExternalPairInverted(long first,long second)
{
 long output=1;
 if(FP2(0xd0c604)(first,second)!=0) output=0;
 return output;
}

long InvokeExternalPairInverted600(long first,long second)
{
 long output=1;
 if(FP2(0xd0c600)(first,second)!=0) output=0;
 return output;
}
typedef long (__stdcall *External1)(long);
#define FP1(address) (*(External1 *)(dta_58f150+((address)-0x58f150)))
long InvokeExternalUnaryInverted5FC(long value)
{
 long output=1;
 if(FP1(0xd0c5fc)(value)!=0) output=0;
 return output;
}
