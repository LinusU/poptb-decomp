typedef unsigned char BYTE;

extern BYTE dta_58f150[];
#define FP3(address) (*(long (__stdcall **)(long,long,long))(dta_58f150+((address)-0x58f150)))

struct DeviceWrapperObject {
    unsigned char gap[0xc];
    long handle;
};

long __fastcall InvokeDeviceSlot804(DeviceWrapperObject *object,int unused)
{
    return FP3(0xd0c804)(object->handle,0,1)?-1:0;
}

long __fastcall InvokeDeviceSlot800(DeviceWrapperObject *object,int unused)
{
    return FP3(0xd0c800)(object->handle,0,1)?-1:0;
}

long __fastcall InvokeDeviceSlot7fc(DeviceWrapperObject *object,int unused)
{
    return FP3(0xd0c7fc)(object->handle,0,1)?-1:0;
}
