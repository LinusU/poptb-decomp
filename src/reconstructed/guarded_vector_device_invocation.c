typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP3P(address) (*(long (__stdcall **)(long,void *,long))(dta_58f150+((address)-0x58f150)))
struct FloatTriple {float x;float y;float z;};
class GuardedVectorDeviceObject {
 virtual long Method0();
 virtual long LayoutPadding1();
 virtual long LayoutPadding2();
 virtual long LayoutPadding3();
 virtual long LayoutPadding4();
 virtual long LayoutPadding5();
 virtual long LayoutPadding6();
 virtual long LayoutPadding7();
 virtual long LayoutPadding8();
 virtual long LayoutPadding9();
 virtual long LayoutPadding10();
 virtual long LayoutPadding11();
 virtual long LayoutPadding12();
 virtual long LayoutPadding13();
 virtual long LayoutPadding14();
 virtual long LayoutPadding15();
 virtual long LayoutPadding16();
 virtual long LayoutPadding17();
 virtual long LayoutPadding18();
 virtual long LayoutPadding19();
 virtual long LayoutPadding20();
 virtual long LayoutPadding21();
 virtual long LayoutPadding22();
 virtual long LayoutPadding23();
 virtual long LayoutPadding24();
 virtual long LayoutPadding25();
 virtual long LayoutPadding26();
 virtual long LayoutPadding27();
 virtual long LayoutPadding28();
 virtual long LayoutPadding29();
 virtual long Method78(long,FloatTriple *);
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokeGuardedVector(long first,FloatTriple *vector,long third,long fourth);
};
long GuardedVectorDeviceObject::InvokeGuardedVector(long first,FloatTriple *vector,long third,long fourth)
{
 FloatTriple copy;
 if(Method0()==0)return -1;
 if(third==0&&fourth!=0) {
  if(Method78(first,vector)!=0)return -1;
 }
 copy.x=vector->x;
 if(flags&1) {
  copy.y=vector->y;
  copy.z=vector->z;
 } else {
  copy.y=vector->z;
  copy.z=vector->y;
 }
 return FP3P(0xd0c7d8)(handle,&copy,0)?-1:0;
}
