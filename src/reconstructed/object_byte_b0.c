#pragma pack(push, 1)
typedef struct ObjectWithByteB0 {
    unsigned char observed_prefix[0x2f];
    unsigned char byte_2f;
    unsigned char observed_gap[0x80];
    unsigned char byte_b0;
} ObjectWithByteB0;
#pragma pack(pop)

void SetObjectByteB0(ObjectWithByteB0 *object, unsigned char value)
{
    if (object->byte_2f != 0xff && value != 0xff)
        object->byte_b0 = value;
}
