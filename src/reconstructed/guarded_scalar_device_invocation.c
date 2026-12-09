typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP4P(address) (*(long (__stdcall **)(long,long,long,long))(dta_58f150+((address)-0x58f150)))
class GuardedScalarDeviceObject {
 virtual long Method0();
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokeGuardedScalar(long value);
};
long GuardedScalarDeviceObject::InvokeGuardedScalar(long value)
{
 if(Method0()==0)return -1;
 return FP4P(0xd0c7d0)(handle,0,1,value)?-1:0;
}
