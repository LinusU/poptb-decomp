typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP1P(address) (*(long (__stdcall **)(long *))(dta_58f150+((address)-0x58f150)))
class RefCountedObject {
 virtual void V0();
 virtual void V1();
 virtual void V2(long);
public:
 long refcount;
 void AddReference();
 long ReleaseReference();
};
void RefCountedObject::AddReference()
{
 FP1P(0xd0c6b8)(&refcount);
}
long RefCountedObject::ReleaseReference()
{
 if(FP1P(0xd0c6b4)(&refcount)==0) {
  if(this)V2(1);
  return 0;
 }
 return refcount;
}
