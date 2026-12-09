typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP4P(address) (*(long (__stdcall **)(long,long,long,void *))(dta_58f150+((address)-0x58f150)))
struct FloatTriple {float x;float y;float z;};
struct VectorBlock {
 long size;
 float x;
 float y;
 float z;
};
class VectorBlockDeviceObject {
 virtual long Method0();
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokeVectorBlock(long first,FloatTriple *vector);
};
long VectorBlockDeviceObject::InvokeVectorBlock(long first,FloatTriple *vector)
{
 VectorBlock block;
 block.size=0x10;
 block.x=vector->x;
 block.y=vector->y;
 block.z=vector->z;
 if(first!=0)return FP4P(0xd0c7e0)(handle,first,0,&block)?-1:0;
 return FP4P(0xd0c7e0)(handle,0,1,&block)?-1:0;
}
