typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP4P(address) (*(long (__stdcall **)(long,long,long,long))(dta_58f150+((address)-0x58f150)))
class PairedScalarDeviceObject {
 virtual long Method0();
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokePairedScalar(long first,long second);
};
long PairedScalarDeviceObject::InvokePairedScalar(long first,long second)
{
 return FP4P(0xd0c7e8)(handle,first,0,second)?-1:0;
}
