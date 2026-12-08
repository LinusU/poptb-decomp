#pragma pack(push, 1)
typedef struct ObjectWithState30 {
    unsigned char observed_prefix[0x30];
    unsigned long state_30;
} ObjectWithState30;
#pragma pack(pop)

void ResetObjectState(ObjectWithState30 *object)
{
    object->state_30 = 0;
}
