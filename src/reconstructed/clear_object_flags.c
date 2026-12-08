#pragma pack(push, 1)
typedef struct ObjectWithFlags {
    unsigned char observed_prefix[0x3e];
    unsigned long flags_3e;
} ObjectWithFlags;
#pragma pack(pop)

unsigned long ClearObjectFlags(ObjectWithFlags *object)
{
    object->flags_3e &= ~1;
    object->flags_3e &= ~2;
    return object->flags_3e;
}
