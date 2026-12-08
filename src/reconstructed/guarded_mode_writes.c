#pragma pack(push, 1)
typedef struct ModeWriteObject {
    unsigned char observed_prefix[0x08];
    unsigned long flags_08;
    unsigned char observed_gap[0x58];
    unsigned long field_64;
    unsigned long field_68;
    unsigned char byte_6c;
    unsigned char observed_gap_6d[0x03];
    unsigned long field_70;
    unsigned long field_74;
    unsigned char byte_78;
} ModeWriteObject;
#pragma pack(pop)

void WriteGuardedMode64(void *guard, ModeWriteObject *object, unsigned long first, unsigned long second, unsigned char mode)
{
    if (guard == 0 || object == 0) {
        return;
    }
    object->field_64 = first;
    object->field_68 = second;
    object->flags_08 |= 0x100;
    object->byte_6c = mode;
}

void WriteGuardedMode70(void *guard, ModeWriteObject *object, unsigned long first, unsigned long second, unsigned char mode)
{
    if (guard == 0 || object == 0) {
        return;
    }
    object->field_70 = first;
    object->field_74 = second;
    object->flags_08 |= 0x80;
    object->byte_78 = mode;
}
