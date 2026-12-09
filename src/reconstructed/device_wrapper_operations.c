typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP2P(address) (*(long (__stdcall **)(long,long))(dta_58f150+((address)-0x58f150)))
#define FP3P(address) (*(long (__stdcall **)(long,long,long))(dta_58f150+((address)-0x58f150)))
class DeviceWrapperObject {
 virtual long Method0();
public:
 long field4;
 unsigned long flags;
 long handle;
 void EmptyScalar(long value);
 long GetFlags();
 long InvokeSlot800(long value);
 long InvokeSlot7fc(long value);
 long InvokeSlot804();
 long InvokeSlot7cc(long value);
 long InvokeSlot7c8(long value);
};
void DeviceWrapperObject::EmptyScalar(long value)
{
}
long DeviceWrapperObject::GetFlags()
{
 return flags;
}
long DeviceWrapperObject::InvokeSlot800(long value)
{
 if(Method0()==0)return -1;
 return FP3P(0xd0c800)(handle,value,0)?-1:0;
}
long DeviceWrapperObject::InvokeSlot7fc(long value)
{
 if(Method0()==0)return -1;
 return FP3P(0xd0c7fc)(handle,value,0)?-1:0;
}
long DeviceWrapperObject::InvokeSlot804()
{
 return FP3P(0xd0c804)(handle,0,1)?-1:0;
}
long DeviceWrapperObject::InvokeSlot7cc(long value)
{
 if(Method0()==0)return -1;
 return FP3P(0xd0c7cc)(handle,value,0)?-1:0;
}
long DeviceWrapperObject::InvokeSlot7c8(long value)
{
 if(Method0()==0)return -1;
 return FP2P(0xd0c7c8)(handle,value)?-1:0;
}
