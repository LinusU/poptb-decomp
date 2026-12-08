#pragma pack(push, 1)
typedef struct ObjectWithModeState {
    unsigned char observed_prefix[0x0c];
    unsigned long flags_0c;
    unsigned char observed_middle[0x51];
    unsigned short field_61;
    unsigned char observed_gap[0x03];
    unsigned char field_66;
} ObjectWithModeState;
#pragma pack(pop)

void ResetObjectMode(ObjectWithModeState *object)
{
    object->flags_0c &= ~0x800UL;
    object->flags_0c &= ~0x20000000UL;
    object->flags_0c |= 0x1000UL;
    object->field_61 = 0;
    object->field_66 = 0;
}
