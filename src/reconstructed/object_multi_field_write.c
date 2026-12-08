#pragma pack(push, 1)
typedef struct ObjectWithFields70 {
    unsigned char observed_prefix[0x36];
    unsigned char flags_36;
    unsigned char observed_middle[0x3a];
    unsigned char byte_71;
    unsigned short word_72;
    unsigned short word_74;
    unsigned short word_76;
} ObjectWithFields70;
#pragma pack(pop)

void WriteObjectFields(ObjectWithFields70 *object, unsigned long value_74, unsigned long value_76, unsigned char value_71)
{
    object->word_72 = 0;
    object->word_74 = (unsigned short)value_74;
    object->flags_36 |= 0x10;
    object->word_76 = (unsigned short)value_76;
    object->byte_71 = value_71;
}
