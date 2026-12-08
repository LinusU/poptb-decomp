#pragma pack(push,1)
struct TwoDwords {
    long first;
    long second;
};

struct PairObject {
    unsigned char observed_prefix[0x20];
    long pair[2];
    long *CopyPair(long *output);
};
#pragma pack(pop)

void InitializeByteTriples(unsigned char *object,unsigned char active)
{
    object[0x3fc]=0;
    object[0x3fd]=0;
    object[0x3fe]=0;
    object[0x3f8]=0;
    object[0x3f9]=0;
    object[0x3fa]=0;
    if(active) {
        object[0x3fc]=0xff;
        object[0x3fd]=0xff;
        object[0x3fe]=0xff;
        object[0x3f8]=0x83;
        object[0x3f9]=0x83;
        object[0x3fa]=0x83;
    }
}

long *PairObject::CopyPair(long *output)
{
    if(output)*(struct TwoDwords *)output=*(struct TwoDwords *)pair;
    return pair;
}
