#pragma pack(push, 1)
typedef struct ObjectWithAccumulator955 {
    unsigned char observed_prefix[0x955];
    unsigned long accumulator_955;
} ObjectWithAccumulator955;
#pragma pack(pop)

void AddObjectField(ObjectWithAccumulator955 *object, unsigned long value)
{
    object->accumulator_955 += value;
}
