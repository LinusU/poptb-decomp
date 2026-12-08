struct PackedDwordObject {
    unsigned long MakePackedDword(unsigned long base,unsigned long first,unsigned long second);
};

unsigned long PackedDwordObject::MakePackedDword(unsigned long base,unsigned long first,unsigned long second)
{
    return ((first&0x7f)<<8)|((second&0x7f)<<16)|base|0x82;
}
