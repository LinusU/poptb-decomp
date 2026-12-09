typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP6P(address) (*(long (__stdcall **)(long,long,long,void *,long,long))(dta_58f150+((address)-0x58f150)))
struct ObjectVectorRecord {
 float x;
 float y;
 float z;
 long gap[3];
 long field18;
 long field1c;
};
class ObjectVectorDeviceObject {
 virtual long Method0();
public:
 long field4;
 unsigned long flags;
 long handle;
 long InvokeObjectVector(long first,ObjectVectorRecord *record);
};
long ObjectVectorDeviceObject::InvokeObjectVector(long first,ObjectVectorRecord *record)
{
 struct {float x;float y;float z;} copy;
 copy.x=record->x;
 if(flags&1) {
  copy.y=record->y;
  copy.z=record->z;
 } else {
  copy.y=record->z;
  copy.z=record->y;
 }
 return FP6P(0xd0c7e4)(handle,first,0,&copy,record->field18,record->field1c)?-1:0;
}
