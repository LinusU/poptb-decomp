#pragma pack(push, 1)
typedef struct ObjectWithByteA0 {
    unsigned char observed_prefix[0xa0];
    unsigned char byte_a0;
} ObjectWithByteA0;
#pragma pack(pop)

void SetObjectByteA0(ObjectWithByteA0 *object, unsigned char value)
{
    if (value != 0xff)
        object->byte_a0 = value;
}
