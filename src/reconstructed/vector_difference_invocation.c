typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP3P(address) (*(long (__stdcall **)(long,void *,long))(dta_58f150+((address)-0x58f150)))
struct FloatTriple {float x;float y;float z;};
class VectorDeviceObject {
 unsigned char gap[8];
public:
 unsigned long flags;
 long handle;
 long InvokeDifference(FloatTriple *first,FloatTriple *second);
};
long VectorDeviceObject::InvokeDifference(FloatTriple *first,FloatTriple *second)
{
 FloatTriple value;
 value.x=second->x-first->x;
 if(flags&1) {
  value.y=second->y-first->y;
  value.z=second->z-first->z;
 } else {
  value.y=second->z-first->z;
  value.z=second->y-first->y;
 }
 return FP3P(0xd0c7ec)(handle,&value,0)?-1:0;
}
