unsigned long DecodeBigEndian32Grouped(unsigned char *bytes)
{
    unsigned long value=bytes[0];
    value=(value<<8)+bytes[1];
    value=(value<<8)+bytes[2];
    return (value<<8)+bytes[3];
}
unsigned long DecodeBigEndian32Forward(unsigned char *bytes)
{
    unsigned long value=bytes[0];
    value=(value<<8)+bytes[1];
    value=(value<<8)+bytes[2];
    return (value<<8)+bytes[3];
}
unsigned short DecodeBigEndian16(unsigned char *bytes)
{
    return (unsigned short)(((unsigned short)bytes[0]<<8)+bytes[1]);
}
