#pragma pack(push, 1)
typedef struct GuardedByteBuffer {
    unsigned char observed_prefix[0x04];
    unsigned long count_04;
    unsigned char byte_08;
    unsigned char byte_09;
} GuardedByteBuffer;
#pragma pack(pop)

void InvertGuardedBytes(GuardedByteBuffer *object, unsigned char *bytes)
{
    unsigned char *current;
    unsigned long index;

    if (object->byte_09 != 1 || object->byte_08 != 0) {
        return;
    }
    index = 0;
    current = bytes;
    if (object->count_04 <= index) {
        return;
    }
    do {
        *current = (unsigned char)~*current;
        ++index;
        ++current;
    } while (object->count_04 > index);
}
