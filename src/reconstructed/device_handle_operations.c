typedef unsigned char BYTE;

extern BYTE dta_58f150[];
#define FP1(address) (*(long (__stdcall **)(long))(dta_58f150+((address)-0x58f150)))
#define FP2(address) (*(long (__stdcall **)(long,long *))(dta_58f150+((address)-0x58f150)))
#define FP4(address) (*(long (__stdcall **)(long,long,long,long))(dta_58f150+((address)-0x58f150)))

struct DeviceHandleObject {
    unsigned char gap[0xc];
    long handle;
};

void __fastcall QueryDeviceHandle(DeviceHandleObject *object,int unused,long *output)
{
    *output=0;
    if(object->handle) {
        if(FP2(0xd0c820)(object->handle,output))*output=0;
    }
}

void __fastcall ReleaseDeviceHandle(DeviceHandleObject *object,int unused)
{
    if(object->handle) {
        FP1(0xd0c81c)(object->handle);
        object->handle=0;
    }
}

long __fastcall InvokeDeviceSlot7e8(DeviceHandleObject *object,int unused,long first,long second)
{
    return FP4(0xd0c7e8)(object->handle,first,0,second)?-1:0;
}
