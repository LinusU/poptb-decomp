#pragma pack(push, 1)
typedef struct ObjectWithFlags35 {
    unsigned char observed_prefix[0x35];
    unsigned short flags_35;
} ObjectWithFlags35;
#pragma pack(pop)

void ClearObjectFlagConditionally(ObjectWithFlags35 *object)
{
    unsigned short flags;

    flags = object->flags_35;
    if (!(flags & 0x1000)) {
        flags &= ~0x400;
        object->flags_35 = flags;
    }
}
