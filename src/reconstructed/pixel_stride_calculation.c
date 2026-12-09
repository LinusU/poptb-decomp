class PixelStrideObject {
 unsigned char gap[0x73];
public:
 unsigned char depth;
 unsigned short width;
 long CalculateStride();
};
long PixelStrideObject::CalculateStride()
{
 unsigned char d=depth;
 unsigned long result=(unsigned long)width*d;
 if(d==3)result+=result;
 return result;
}
