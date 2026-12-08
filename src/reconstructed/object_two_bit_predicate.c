#pragma pack(push, 1)
typedef struct ObjectWithFlags35 {
    unsigned char observed_prefix[0x35];
    unsigned short flags_35;
} ObjectWithFlags35;
#pragma pack(pop)

unsigned long TestObjectTwoBits(ObjectWithFlags35 *object)
{
    unsigned short flags;

    flags = object->flags_35;
    if ((flags & 0x400) && !(flags & 0x800))
        return 1;
    return 0;
}
