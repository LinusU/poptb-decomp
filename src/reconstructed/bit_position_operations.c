struct BitTarget {
    virtual long Method0(long address,long size);
    virtual long Method4(long value);
};

struct BitDevice {
    unsigned char gap[0x11bc];
    unsigned long base;
    unsigned char gap2[4];
    unsigned long bitPosition;
    unsigned char gap3[0x2404-0x11c8];
    unsigned short word2404;
    unsigned short word2406;
    unsigned char bytes2408[4];
    unsigned char gap4[0x4408-0x240c];
    unsigned char bytes4408[4];
    BitTarget *target;
};

void __fastcall SetBitPosition(BitDevice *object,int unused,unsigned long position)
{
    object->bitPosition=position*8;
}

void __fastcall InvokeBitTarget4(BitDevice *object,int unused,long value)
{
    object->target->Method4(value);
    object->word2404=0;
}
