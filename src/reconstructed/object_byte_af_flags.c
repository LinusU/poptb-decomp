#pragma pack(push, 1)
typedef struct ObjectWithByteAfFlags {
    unsigned char observed_prefix[0x14];
    unsigned long flags_14;
    unsigned char observed_gap_18[0x67];
    unsigned char byte_7f;
    unsigned char observed_gap_80[0x2f];
    unsigned char byte_af;
} ObjectWithByteAfFlags;
#pragma pack(pop)

void SetObjectByteAfFlags(ObjectWithByteAfFlags *object, long value)
{
    object->byte_af = (unsigned char)value;
    object->byte_7f &= 0xfe;
    if (value == 0)
        object->flags_14 &= 0xffffdfff;
}
