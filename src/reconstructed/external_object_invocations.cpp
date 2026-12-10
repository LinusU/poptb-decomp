typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define OBJ(address) *(void **)(dta_58f150+((address)-0x58f150))
class ExternalObject { public: long Method(long); };
typedef long (ExternalObject::*Method1)(long);
#define PM1(address) (*(Method1 *)(dta_58f150+((address)-0x58f150)))
typedef long (__stdcall *External8)(long,long,long,long,long,long,long,long);
#define FP8(address) (*(External8 *)(dta_58f150+((address)-0x58f150)))
void InvokeExternalObjectZero(void)
{
 ExternalObject *object=(ExternalObject *)OBJ(0x599c38);
 (object->*PM1(0xd0c9ac))(0);
}
long __stdcall InvokeExternalOctupleBoolean(long first,long second,long third)
{
 return FP8(0xd0c6d4)(first,second,third,0,0,0,0,0)?0:-1;
}
