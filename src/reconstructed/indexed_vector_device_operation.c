typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP4P(address) (*(long (__stdcall **)(long,long,long,void *))(dta_58f150+((address)-0x58f150)))
struct FloatTriple {float x;float y;float z;};
class IndexedVectorDeviceObject {
 unsigned char gap[4];
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokeIndexedDifference(long index,FloatTriple *first,FloatTriple *second);
 long InvokeIndexedVector(long index,FloatTriple *first,FloatTriple *vectors,long useVector,long skipDifference,long doDifference);
};
long IndexedVectorDeviceObject::InvokeIndexedVector(long index,FloatTriple *first,FloatTriple *vectors,long useVector,long skipDifference,long doDifference)
{
 if(index<0||field4<index)return -1;
 {
  FloatTriple value;
  FloatTriple block;
  long result;
 if(useVector!=0) {
  if(skipDifference==0&&doDifference!=0) {
   if(InvokeIndexedDifference(index,first,vectors)!=0)return -1;
  }
  value.x=vectors[0].x;
  if(flags&1) {
   value.y=vectors[0].y;
   value.z=vectors[0].z;
  } else {
   value.y=vectors[0].z;
   value.z=vectors[0].y;
  }
  result=FP4P(0xd0c7f4)(handle,index,0,&value);
  if(result!=0)goto failed;
  return 0;
 } else {
  block.x=vectors[1].x;
  block.y=vectors[1].y;
  block.z=vectors[1].z;
  result=FP4P(0xd0c7f8)(handle,index,0,&block);
  if(result==0)return 0;
  goto failed;
 }
failed:
 return -1;
 }
}
