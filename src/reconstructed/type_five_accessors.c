int TypeFiveHasLowBits(unsigned char *object)
{
    return (object[0xb2]&0x3f)!=0;
}
int TypeFiveSelectValue(unsigned char *object)
{
    unsigned char mode=object[0xb2];
    if((mode&0x3f)!=0)return (signed char)object[0x2f];
    return mode>>6;
}
int TypeFiveGetMode(unsigned char *object)
{
    return object[0xb2]>>6;
}
void TypeFiveSetMode(unsigned char *object)
{
    object[0xb2]=(unsigned char)(object[0x2f]<<6);
}
