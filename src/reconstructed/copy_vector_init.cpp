struct Vector4 {
 long x;
 long y;
 long z;
 long w;
};
struct VectorObject {
 void InvokeBaseVectorOperation(void *value);
 void CopyVectorAndInitialize(const Vector4 *source);
};
void VectorObject::CopyVectorAndInitialize(const Vector4 *source)
{
 *(Vector4 *)((char *)this+0x38)=*source;
 InvokeBaseVectorOperation((char *)this+0x20);
}
