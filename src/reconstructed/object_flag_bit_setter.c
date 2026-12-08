#pragma pack(push, 1)
typedef struct ObjectWithFlag9c {
    unsigned char observed_prefix[0x9c];
    unsigned char flags_9c;
} ObjectWithFlag9c;
#pragma pack(pop)

void SetObjectFlagBit(ObjectWithFlag9c *object)
{
    object->flags_9c |= 0x10;
}
