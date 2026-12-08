void SetObjectByte7fBit2(unsigned char *object)
{
    object[0x7f]|=2;
}
unsigned char TestObjectByte12Bit10Clear(unsigned char *object)
{
    unsigned char result=1;
    if((object[0x12]&0x10)!=0)result=0;
    return result;
}
int TestObjectByte2cNot17(unsigned char *object)
{
    return object[0x2c]!=0x17;
}
void SetObjectByte31(unsigned char *object)
{
    object[0x31]=1;
}
unsigned char TestObjectByteB2Zero(unsigned char *object)
{
    return object[0xb2]==0;
}
void SetObjectFlag68Bit1(unsigned char *object)
{
    *(unsigned long *)(object+0x68)|=1;
}
