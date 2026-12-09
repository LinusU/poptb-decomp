typedef unsigned char BYTE;

extern BYTE dta_58f150[];
#define FP2(address) (*(long (__stdcall **)(long,long))(dta_58f150+((address)-0x58f150)))
#define FP3(address) (*(long (__stdcall **)(long,long,long))(dta_58f150+((address)-0x58f150)))
#define FP4(address) (*(long (__stdcall **)(long,long,long,long))(dta_58f150+((address)-0x58f150)))

class DeviceInterface {
    virtual long Method0();
    unsigned long field4;
    unsigned long field8;
    long handle;

public:
    long InvokeSlot804Checked(long value);
    long InvokeSlot800Checked(long value);
    long InvokeSlot7fcChecked(long value);
    long InvokeSlot7d0Checked(long value);
    long InvokeSlot7ccChecked(long value);
    long InvokeSlot7c8Checked(long value);
};

long DeviceInterface::InvokeSlot804Checked(long value)
{
    if(Method0()==0)return -1;
    return FP3(0xd0c804)(handle,value,0)?-1:0;
}

long DeviceInterface::InvokeSlot800Checked(long value)
{
    if(Method0()==0)return -1;
    return FP3(0xd0c800)(handle,value,0)?-1:0;
}

long DeviceInterface::InvokeSlot7fcChecked(long value)
{
    if(Method0()==0)return -1;
    return FP3(0xd0c7fc)(handle,value,0)?-1:0;
}

long DeviceInterface::InvokeSlot7d0Checked(long value)
{
    if(Method0()==0)return -1;
    return FP4(0xd0c7d0)(handle,0,1,value)?-1:0;
}

long DeviceInterface::InvokeSlot7ccChecked(long value)
{
    if(Method0()==0)return -1;
    return FP3(0xd0c7cc)(handle,value,0)?-1:0;
}

long DeviceInterface::InvokeSlot7c8Checked(long value)
{
    if(Method0()==0)return -1;
    return FP2(0xd0c7c8)(handle,value)?-1:0;
}
