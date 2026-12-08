#pragma pack(push, 1)
typedef struct PackedBytePairObject {
    unsigned char observed_prefix[0x596];
    unsigned long flags;
    unsigned char observed_gap[0x0a];
    unsigned short packed_pair;
} PackedBytePairObject;
#pragma pack(pop)

void WriteObjectPackedBytePair(PackedBytePairObject *object,long first,long second)
{
    union {
        unsigned char bytes[4];
        struct {
            unsigned short unused;
            unsigned short pair;
        } fields;
    } packed;

    object->flags|=0x20;
    packed.bytes[2]=(unsigned char)first;
    packed.bytes[3]=(unsigned char)second;
    object->packed_pair=packed.fields.pair;
}
