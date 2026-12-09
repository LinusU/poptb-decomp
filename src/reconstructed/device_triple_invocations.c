typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP6P(address) (*(long (__stdcall **)(long,long,long,void *,long,long))(dta_58f150+((address)-0x58f150)))
#define FP4P(address) (*(long (__stdcall **)(long,long,long,void *))(dta_58f150+((address)-0x58f150)))
struct TripleInput {
 long x;
 long y;
 long z;
 unsigned char gap[0xc];
 long field18;
 long field1c;
};
struct Triple {long x;long y;long z;};
class TripleDeviceObject {
 unsigned char gap[8];
 public:
 unsigned long flags;
 long handle;
 long InvokeSwapped(long first,TripleInput *input);
};
long TripleDeviceObject::InvokeSwapped(long first,TripleInput *input)
{
 Triple value;
 value.x=input->x;
 if(flags&1) {
  value.y=input->y;
  value.z=input->z;
 } else {
  value.y=input->z;
  value.z=input->y;
 }
 return FP6P(0xd0c7e4)(handle,first,0,&value,input->field18,input->field1c)?-1:0;
}
struct CopiedTriple {long size;long x;long y;long z;};
class CopyTripleDeviceObject {
 unsigned char gap[8];
 public:
 unsigned long flags;
 long handle;
 long InvokeCopied(long first,TripleInput *input);
};
long CopyTripleDeviceObject::InvokeCopied(long first,TripleInput *input)
{
 CopiedTriple value;
 value.size=0x10;
 value.x=input->x;
 value.y=input->y;
 value.z=input->z;
 if(first)return FP4P(0xd0c7e0)(handle,first,0,&value)?-1:0;
 return FP4P(0xd0c7e0)(handle,0,1,&value)?-1:0;
}
