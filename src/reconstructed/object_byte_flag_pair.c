#pragma pack(push, 1)
typedef struct ObjectWithByteFlags {
    unsigned char observed_prefix[0x35];
    unsigned short flags_35;
    unsigned char observed_middle[0x39];
    unsigned char byte_70;
} ObjectWithByteFlags;
#pragma pack(pop)

void SetObjectByteAndFlags(ObjectWithByteFlags *object, unsigned char value)
{
    unsigned short flags;
    flags = object->flags_35;
    flags |= 0x400;
    object->byte_70 = value;
    object->flags_35 = flags;
    flags &= ~0x800;
    object->flags_35 = flags;
}
