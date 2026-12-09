typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP4P(address) (*(long (__stdcall **)(long,void *,void *,long))(dta_58f150+((address)-0x58f150)))
struct FloatTriple {float x;float y;float z;};
class VectorPairDeviceObject {
 virtual long Method0();
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokeVectorPair(FloatTriple *first,FloatTriple *second);
};
long VectorPairDeviceObject::InvokeVectorPair(FloatTriple *first,FloatTriple *second)
{
 FloatTriple firstcopy;
 FloatTriple secondcopy;
 if(Method0()==0)return -1;
 firstcopy.x=first->x;
 secondcopy.x=second->x;
 if(flags&1) {
  firstcopy.y=first->y;
  firstcopy.z=first->z;
  secondcopy.y=second->y;
  secondcopy.z=second->z;
 } else {
  firstcopy.y=first->z;
  firstcopy.z=first->y;
  secondcopy.y=second->z;
  secondcopy.z=second->y;
 }
 return FP4P(0xd0c7d4)(handle,&firstcopy,&secondcopy,0)?-1:0;
}
