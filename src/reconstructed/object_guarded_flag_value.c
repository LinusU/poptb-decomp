#pragma pack(push, 1)
typedef struct GuardedObject {
    unsigned char observed_prefix[0x08];
    unsigned long flags_08;
    unsigned char observed_middle[0x70];
    unsigned long value_7c;
} GuardedObject;
#pragma pack(pop)

void SetGuardedObjectFlagValue(void *guard, GuardedObject *object, unsigned long value)
{
    if (guard && object) {
        object->flags_08 |= 0x40;
        object->value_7c = value;
    }
}
