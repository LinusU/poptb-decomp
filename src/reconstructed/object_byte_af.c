#pragma pack(push, 1)
typedef struct ObjectWithByteAf {
    unsigned char observed_prefix[0xaf];
    unsigned char byte_af;
} ObjectWithByteAf;
#pragma pack(pop)

void SetObjectByteAf(ObjectWithByteAf *object, unsigned char value)
{
    if (value != 0xff)
        object->byte_af = value;
}
