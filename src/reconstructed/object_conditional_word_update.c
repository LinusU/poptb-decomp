#pragma pack(push, 1)
typedef struct ObjectWithWordUpdate {
    unsigned char observed_prefix[0x0c];
    unsigned long flags_0c;
    unsigned char observed_middle[0x16];
    unsigned short word_26;
    unsigned char observed_later[0x2f];
    unsigned short word_57;
    unsigned char observed_tail[0x04];
    unsigned short word_5d;
} ObjectWithWordUpdate;
#pragma pack(pop)

unsigned short UpdateObjectWord(ObjectWithWordUpdate *object, unsigned short value)
{
    unsigned long flags;
    flags = object->flags_0c;
    if (flags & 0x80)
        object->word_57 = value;
    object->word_5d = value;
    if (flags & 0x8000) {
        value += 0x400;
        value &= 0x7ff;
        object->word_26 = value;
    } else {
        object->word_26 = value;
    }
    return value;
}
