typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP3P(address) (*(long (__stdcall **)(long,void *,long))(dta_58f150+((address)-0x58f150)))
struct FloatTriple {float x;float y;float z;};
class IndexedVectorDeviceObject {
 unsigned char gap[4];
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokeIndexedDifference(long index,FloatTriple *first,FloatTriple *second);
};
long IndexedVectorDeviceObject::InvokeIndexedDifference(long index,FloatTriple *first,FloatTriple *second)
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
 return (*(long (__stdcall **)(long,long,long,void *))(dta_58f150+(0xd0c7f0-0x58f150)))(handle,index,0,&value)?-1:0;
}
