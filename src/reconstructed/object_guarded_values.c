#pragma pack(push, 1)
typedef struct GuardedValuesObject {
    unsigned char observed_prefix[0x08];
    unsigned long flags_08;
    unsigned char observed_middle[0x04];
    unsigned long value_10;
    unsigned short value_14;
} GuardedValuesObject;
#pragma pack(pop)

void SetGuardedObjectValues(void *guard, GuardedValuesObject *object, unsigned long value_10, unsigned long value_14)
{
    if (guard && object) {
        object->flags_08 |= 8;
        object->value_10 = value_10;
        object->value_14 = (unsigned short)value_14;
    }
}
