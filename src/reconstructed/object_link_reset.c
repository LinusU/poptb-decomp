#pragma pack(push, 1)
typedef struct ObjectWithLink {
    unsigned char observed_prefix[0x04];
    unsigned long active_04;
    unsigned char observed_middle[0x1c];
    unsigned long *pointer_24;
} ObjectWithLink;
#pragma pack(pop)

long __stdcall ResetObjectLink(ObjectWithLink *object)
{
    if (object->active_04) {
        object->active_04 = 0;
        *object->pointer_24 = 0;
    }
    return 0;
}
