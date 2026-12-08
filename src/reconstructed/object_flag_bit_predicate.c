#pragma pack(push, 1)
typedef struct ObjectWithFlag9c {
    unsigned char observed_prefix[0x9c];
    unsigned short flags_9c;
} ObjectWithFlag9c;
#pragma pack(pop)

unsigned long TestObjectFlagBit(ObjectWithFlag9c *object)
{
    return object->flags_9c & 0x10;
}
