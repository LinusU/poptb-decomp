#pragma pack(push, 1)
typedef struct ObjectWithThreshold {
    unsigned char observed_prefix[0x68];
    unsigned long flags_68;
    unsigned char observed_middle[0xb3];
    unsigned char byte_11f;
    unsigned char byte_120;
} ObjectWithThreshold;
#pragma pack(pop)

void UpdateObjectThreshold(ObjectWithThreshold *object)
{
    if (object->byte_11f < 8) {
        object->flags_68 |= 4;
        object->byte_120 = 8;
    }
}
