#pragma pack(push, 1)
typedef struct ObjectWithFlagByte {
    unsigned char observed_prefix[0x10];
    unsigned long flags_10;
    unsigned char observed_middle[0x1d];
    unsigned char byte_31;
} ObjectWithFlagByte;
#pragma pack(pop)

void ClearObjectFlagAndDecrementByte(ObjectWithFlagByte *object)
{
    object->flags_10 &= 0xffefffff;
    if (object->byte_31)
        --object->byte_31;
}
