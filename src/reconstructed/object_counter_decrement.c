#pragma pack(push, 1)
typedef struct ObjectWithCounter {
    unsigned char observed_prefix[0x2c];
    long counter_2c;
} ObjectWithCounter;
#pragma pack(pop)

long __fastcall DecrementObjectCounter(ObjectWithCounter *object)
{
    if (object->counter_2c != 9999)
        --object->counter_2c;
    return object->counter_2c;
}
