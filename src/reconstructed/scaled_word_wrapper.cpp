#pragma pack(1)
struct ScalingObject{char data[0x2f];unsigned char mode;};
#pragma pack()
long ComputeScalingValue(ScalingObject *object,char mode,long value);
long ComputeScaledWord(ScalingObject *object,long value)
{
 long result=ComputeScalingValue(object,object->mode,value);
 return result/0x200;
}
