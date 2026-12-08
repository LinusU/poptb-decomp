#pragma pack(push, 1)
typedef struct GuardedBytePairBuffer {
    unsigned long width_00;
    unsigned char observed_gap[0x05];
    unsigned char byte_09;
    unsigned char multiplier_0a;
} GuardedBytePairBuffer;
#pragma pack(pop)

void SwapGuardedBytePairs(GuardedBytePairBuffer *object, unsigned char *bytes)
{
    unsigned char *current;
    unsigned long index;
    unsigned char first;

    if (object->byte_09 != 0x10) {
        return;
    }
    index = 0;
    current = bytes;
    if ((unsigned long)object->multiplier_0a * object->width_00 == 0) {
        return;
    }
    do {
        first = current[0];
        current[0] = current[1];
        ++index;
        current[1] = first;
        current += 2;
    } while ((unsigned long)object->multiplier_0a * object->width_00 > index);
}
